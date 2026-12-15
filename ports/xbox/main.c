#include <hal/debug.h>
#include <hal/audio.h>
#include <hal/xbox.h>
#include <string.h>
#include "console.h"
#include "pcm_bridge.h"
#include "xbox_pcm.h"
#include <hal/video.h>
#include <windows.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <stdio.h>
#include <xboxkrnl/xboxkrnl.h>
#include <nxdk/mount.h>
#include "game/assets.h"
#define SDL_MAIN_HANDLED
#include <SDL.h>
#include "ssriders/sound_board.h"
#include "host/tasks.h"
#include "game/game.h"
#include "ssriders/program.h"
#include "ssriders/machine.h"
#include "ssriders/video.h"

static __attribute__((aligned(16))) ssriders_frame frame;
static SDL_GameController *pads[4];
static int audio;
static uint64_t freq, deadline, delta_ticks, delta_rem, carry, interval_start, prev_frame;
static uint64_t render_ticks, draw_ticks, audio_ticks, work_ticks;
static unsigned frames, queue_low, queue_high, audio_recoveries;
static struct pcm_bridge bridge;
enum { AUDIO_TARGET = 4096, AUDIO_LIMIT = 8192 };
static int diag_override = -1, toggle_stats;
static const unsigned char stat_font[] = {
#include <hal/font_unscii_16.h>
};

static void draw_stats(const char *str)
{
    uint32_t *fb = (uint32_t *)XVideoGetFB() + 464 * 640 + 32;
    for (unsigned int y = 0; y < 16; ++y) {
        uint32_t *row = fb + y * 640;
        unsigned int n = 0;
        for (; n < 72 && str[n]; ++n) {
            unsigned int glyph = stat_font[(unsigned char)str[n] * 16 + y];
            for (unsigned int x = 0; x < 8; ++x)
                *row++ = glyph & (0x80u >> x) ? 0xFFFFFFu : 0;
        }
        for (; n < 72; ++n)
            for (unsigned int x = 0; x < 8; ++x) *row++ = 0;
    }
    XVideoFlushFB();
}

static uint64_t ticks(void) { return SDL_GetPerformanceCounter(); }
static unsigned ms10(uint64_t n, unsigned count)
{
    return (unsigned)(n * 10000 / (freq * count));
}

static void pace(uint64_t now)
{
    /* Arcade clock: 264 x 1024 cycles at 16 MHz, not the console's field rate.
       Never wait a whole extra video interval if a frame missed vblank. */
    if (!deadline || now > deadline + delta_ticks * 3) { deadline = now; carry = 0; }
    deadline += delta_ticks;
    carry += delta_rem;
    if (carry >= SSRIDERS_CPU_CLOCK) { carry -= SSRIDERS_CPU_CLOCK; ++deadline; }
    while (now < deadline) {
        if (deadline - now > freq / 500) Sleep(1);
        else __asm__ volatile("pause");
        now = ticks();
    }
}


static const char *load_assets(void)
{
    static const char rom[] = "D:\\ssriders.zip";
    static const char supplied_pack[] = "D:\\ssriders.assets";
    char cache[64], temporary[64];
    if (!nxIsDriveMounted('E')) nxMountDrive('E', "\\Device\\Harddisk0\\Partition1");
    snprintf(cache, sizeof(cache), "E:\\ssriders-%08lX.assets", (unsigned long)game_assets_version());
    snprintf(temporary, sizeof(temporary), "E:\\ssriders-%08lX.tmp", (unsigned long)game_assets_version());

    if (game_assets_is_pack(supplied_pack) && !game_load(supplied_pack)) return NULL;
    if (game_assets_is_pack(cache) && !game_load(cache)) return NULL;

    FILE *input = fopen(rom, "rb");
    if (!input) return "Put ssriders.zip beside default.xbe (4 Players ver EAC).";
    fclose(input);
    debugPrint("Sunset Riders Arcade\nPreparing game data from ssriders.zip...\n");
    const char *problem = game_load_rom_set(rom);
    if (problem) return problem;

    /* Always start from the now-validated ROM data, even when the disk is full.
       Only promote a completed pack; a power loss cannot leave a partial cache. */
    const char *write_problem = game_assets_pack_write(temporary);
    if (!write_problem) {
        remove(cache);
        if (rename(temporary, cache) != 0) write_problem = "Could not rename the cache file.";
    }
    if (write_problem) {
        remove(temporary);
        debugPrint("Could not cache to E:. Starting without a cache.\n");
    } else {
        debugPrint("Game data cached on E:. Starting game.\n");
    }
    Sleep(1500);
    debugClearScreen();
    return NULL;
}

/* Match Perfect Dark X's physical pad chord and cache-safe dashboard launch. */
static void return_to_dashboard(void)
{
    if (audio) pcm_reset();

    if (!LaunchDataPage)
        LaunchDataPage = MmAllocateContiguousMemory(4096);
    if (LaunchDataPage) {
        MmPersistContiguousMemory(LaunchDataPage, 4096, TRUE);
        memset((void *)LaunchDataPage, 0, 4096);
        LaunchDataPage->Header.dwLaunchDataType = LDT_LAUNCH_DASHBOARD;
        LaunchDataPage->Header.dwTitleId = CURRENT_XBE_HEADER->CertificateHeader->TitleID;
        __asm__ volatile("sfence" ::: "memory");
        __asm__ volatile("wbinvd" ::: "memory");
        HalReturnToFirmware(HalQuickRebootRoutine);
    }
    HalReturnToFirmware(HalRebootRoutine);
}

static void read_pads(uint8_t players[CONSOLE_PLAYERS], uint8_t *starts, uint8_t *backs)
{
    static uint8_t start_held, back_held, any_held;
    SDL_PumpEvents();
    /* Poll current state and drain SDL's queue; held-state edges are read below. */
    SDL_Event event;
    while (SDL_PollEvent(&event)) {}
    uint8_t start = 0, back = 0, any = 0;
    int held = 0;
    for (int i = 0; i < 4; ++i) {
        if (pads[i] && !SDL_GameControllerGetAttached(pads[i])) {
            SDL_GameControllerClose(pads[i]);
            pads[i] = NULL;
        }
    }
    for (int j = 0; j < SDL_NumJoysticks(); ++j) {
        SDL_JoystickID id = SDL_JoystickGetDeviceInstanceID(j);
        int empty = -1, found = 0;
        for (int i = 0; i < 4; ++i) {
            if (!pads[i]) { if (empty < 0) empty = i; }
            else if (SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(pads[i])) == id) found = 1;
        }
        if (!found && empty >= 0 && SDL_IsGameController(j)) pads[empty] = SDL_GameControllerOpen(j);
    }
    for (int i = 0; i < 4; ++i) {
        SDL_GameController *p = pads[i];
        unsigned down = 0;
        if (p) {
            SDL_Joystick *joy = SDL_GameControllerGetJoystick(p);
            if (joy && SDL_JoystickGetAxis(joy, 2) > 30 * 256
                    && SDL_JoystickGetAxis(joy, 5) > 30 * 256
                    && SDL_JoystickGetButton(joy, 6) && SDL_JoystickGetButton(joy, 5))
                return_to_dashboard();
#define BTN(b) SDL_GameControllerGetButton(p, SDL_CONTROLLER_BUTTON_##b)
            int x = SDL_GameControllerGetAxis(p, SDL_CONTROLLER_AXIS_LEFTX);
            int y = SDL_GameControllerGetAxis(p, SDL_CONTROLLER_AXIS_LEFTY);
            if (BTN(DPAD_LEFT) || x < -11000) down |= SSRIDERS_LEFT;
            if (BTN(DPAD_RIGHT) || x > 11000) down |= SSRIDERS_RIGHT;
            if (BTN(DPAD_UP) || y < -11000) down |= SSRIDERS_UP;
            if (BTN(DPAD_DOWN) || y > 11000) down |= SSRIDERS_DOWN;
            if (BTN(X)) down |= SSRIDERS_BUTTON1;
            if (BTN(A)) down |= SSRIDERS_BUTTON2 | CONSOLE_XBOX_A;
            if (BTN(B)) down |= CONSOLE_XBOX_B;
            if (BTN(START)) start |= 1u << i;
            if (BTN(BACK) && BTN(Y)) held = 1;
            else if (BTN(BACK)) back |= 1u << i;
            if (down || BTN(START) || BTN(BACK) || BTN(B) || BTN(Y) ||
                BTN(LEFTSHOULDER) || BTN(RIGHTSHOULDER)) any |= 1u << i;
#undef BTN
        }
        players[i] = (uint8_t)down;
    }
    *starts = start & ~start_held;
    *backs = back & ~back_held;
    if (any & ~any_held) console_any_button();
    start_held = start; back_held = back; any_held = any;
    if (held && !toggle_stats) {
        diag_override = !(diag_override >= 0 ? diag_override : console_settings.fps);
        if (!diag_override) {
            uint32_t *fb = (uint32_t *)XVideoGetFB();
            for (int i = 464 * 640; i < 480 * 640; ++i) fb[i] = 0;
        }
    }
    toggle_stats = held;
}


static void present(const uint32_t *pixels)
{
    uint32_t *fb = (uint32_t *)XVideoGetFB() + 16 * 640 + 32;
    for (int y = 0; y < SSRIDERS_VIDEO_HEIGHT; ++y) {
        const uint32_t *src = pixels + y * SSRIDERS_VIDEO_WIDTH;
        uint32_t *p = fb + y * 1280;
        for (int x = 0; x < SSRIDERS_VIDEO_WIDTH; x += 4) {
            __m128 v;
            /* Bitwise copies; no float arithmetic or SSE2 on the Pentium III. */
            __asm__("movups %1, %0" : "=x"(v) : "m"(*(const uint32_t (*)[4])(src + x)));
            __m128 a = _mm_unpacklo_ps(v, v), b = _mm_unpackhi_ps(v, v);
            _mm_stream_ps((float *)(p + x * 2), a);
            _mm_stream_ps((float *)(p + x * 2 + 4), b);
            _mm_stream_ps((float *)(p + 640 + x * 2), a);
            _mm_stream_ps((float *)(p + 640 + x * 2 + 4), b);
        }
    }
    XVideoFlushFB();
}
static void video_start(void)
{
    uint64_t a = ticks();
    ssriders_video_vblank_start(&frame);
    render_ticks += ticks() - a;
}

static console_picture picture_for(uint32_t *pixels)
{
    return (console_picture){pixels, SSRIDERS_VIDEO_WIDTH, 0, 0};
}

static void pause_game(const uint8_t players[CONSOLE_PLAYERS])
{
    static uint32_t paused[SSRIDERS_VIDEO_WIDTH * SSRIDERS_VIDEO_HEIGHT];
    uint8_t held[CONSOLE_PLAYERS], current[CONSOLE_PLAYERS], starts, backs;
    int choice = CONSOLE_PAUSE_CONTINUE, resume = 1;
    memcpy(held, players, sizeof(held));
    if (audio && pcm_running) XAudioPause();
    for (;;) {
        memcpy(paused, frame.pixels, sizeof(paused));
        console_picture shown = picture_for(paused);
        console_pause_overlay(&shown, choice);
        present(paused);
        pace(ticks());
        read_pads(current, &starts, &backs);
        unsigned pressed = 0;
        for (int i = 0; i < CONSOLE_PLAYERS; ++i) pressed |= current[i] & ~held[i];
        memcpy(held, current, sizeof(held));
        if (pressed & SSRIDERS_UP)
            choice = (choice + CONSOLE_PAUSE_ITEMS - 1) % CONSOLE_PAUSE_ITEMS;
        if (pressed & SSRIDERS_DOWN)
            choice = (choice + 1) % CONSOLE_PAUSE_ITEMS;
        if (pressed & (SSRIDERS_BUTTON1 | CONSOLE_XBOX_A)) {
            resume = choice == CONSOLE_PAUSE_CONTINUE;
            if (choice == CONSOLE_PAUSE_RESTART) console_restart_game();
            if (choice == CONSOLE_PAUSE_QUIT) console_quit_game();
            break;
        }
        if (starts || backs || (pressed & CONSOLE_XBOX_B)) break;
    }
    console_controls_held(held);
    if (audio && pcm_running && resume) pcm_resume();
    else if (audio && !resume) {
        audio = pcm_reset();
        bridge = (struct pcm_bridge){0};
    }
    deadline = 0;
    prev_frame = interval_start = ticks();
    frames = 0;
    render_ticks = draw_ticks = audio_ticks = work_ticks = 0;
    queue_low = UINT32_MAX;
    queue_high = 0;
}

void xbox_lan_network_start(void);

static uint8_t lan_local_eeprom[SSRIDERS_EEPROM_SIZE];
static bool lan_eeprom_lent;
static bool lan_pending_start;
static uint32_t lan_wait_pixels[SSRIDERS_VIDEO_WIDTH * SSRIDERS_VIDEO_HEIGHT];

static void lan_controls(uint8_t players[CONSOLE_PLAYERS], uint8_t starts, uint8_t backs)
{
    const bool start = lan_pending_start || (starts & 1u) != 0;
    bool held_audio = false;
    lan_pending_start = false;
    if (backs & 1u) {
        console_lan_quit();
        return;
    }
    while (!console_lan_frame(players[0], start)) {
        if (!held_audio && audio && pcm_running) {
            XAudioPause();
            held_audio = true;
        }
        memcpy(lan_wait_pixels, frame.pixels, sizeof(lan_wait_pixels));
        console_picture shown = picture_for(lan_wait_pixels);
        console_overlay(&shown);
        present(lan_wait_pixels);
        pace(ticks());
        read_pads(players, &starts, &backs);
        lan_pending_start |= (starts & 1u) != 0;
        if (backs & 1u) {
            console_lan_quit();
            break;
        }
    }
    if (held_audio)
        pcm_resume();
}

static void end_frame(void)
{
    uint8_t players[CONSOLE_PLAYERS], starts, backs;
    read_pads(players, &starts, &backs);
    bool pause = false;
    if (console_lan_playing()) {
        lan_controls(players, starts, backs);
    } else {
        for (int i = 0; i < CONSOLE_PLAYERS; ++i) {
            unsigned mask = 1u << i;
            if ((starts & mask) && console_start_pauses(i)) {
                starts &= ~mask;
                pause = 1;
            }
            if (backs & mask) console_coin(i);
        }
        console_controls(players, starts);
    }
    console_wide_frame();
    uint64_t a = ticks();
    game_end_frame();
    if (lan_eeprom_lent && !console_lan_playing()) {
        memcpy(ssriders_board.eeprom.data, lan_local_eeprom, sizeof(lan_local_eeprom));
        lan_eeprom_lent = false;
        lan_pending_start = false;
    }
    if (console_lan_reset_wanted()) {
        /* Persist only the settings from before the host's settings are applied. */
        if (console_settings.changed)
            console_settings_save();
        program_stop();
        return;
    }
    if (audio) {
        size_t n = 0;
        const int16_t *out = ssriders_sound_mix(&n);
        unsigned queued = pcm_queued();
        static int fast_held;
        int fast = console_fast_forward();
        if (fast != fast_held || (pcm_running && (!queued || queued > AUDIO_LIMIT))) {
            if (!fast && !fast_held) ++audio_recoveries;
            audio = pcm_reset();
            bridge = (struct pcm_bridge){0};
            queued = 0;
        }
        fast_held = fast;
        if (pcm_running) {
            if (queued < queue_low) queue_low = queued;
            if (queued > queue_high) queue_high = queued;
        }
        if (audio && n && !fast) {
            static int16_t converted[PCM_SLOT_FRAMES * 2];
            unsigned count = pcm_bridge_convert(&bridge, out, n / 2,
                converted, PCM_SLOT_FRAMES, pcm_bridge_step(pcm_running ? queued : AUDIO_TARGET),
                console_settings.volume);
            if (count && !pcm_submit(converted, count)) {
                ++audio_recoveries;
                audio = pcm_reset();
                bridge = (struct pcm_bridge){0};
            }
        }
    }
    uint64_t now = ticks();
    audio_ticks += now - a;
    if (console_settings.changed) {
        console_settings.changed = false;
        if (diag_override < 0 && !console_settings.fps) {
            uint32_t *fb = (uint32_t *)XVideoGetFB();
            for (int i = 464 * 640; i < 480 * 640; ++i) fb[i] = 0;
        }
        if (!console_lan_playing())
            console_settings_save();
    }
    if (console_quit_requested()) {
        program_stop();
        return;
    }
    if (console_fast_forward()) {
        static unsigned skip;
        deadline = prev_frame = 0;
        if (++skip % 8u != 0) return;
    }
    console_picture shown = picture_for(frame.pixels);
    a = ticks();
    console_overlay(&shown);
    render_ticks += ticks() - a;
    a = ticks();
    present(frame.pixels);
    now = ticks();
    draw_ticks += now - a;
    if (pause && console_can_pause()) {
        pause_game(players);
        return;
    }
    if (console_fast_forward()) return;
    if (prev_frame) work_ticks += now - prev_frame;
    ++frames;
    if (now - interval_start >= freq * 2 && frames > 1) {
        uint64_t elapsed = now - interval_start;
        unsigned fps = (unsigned)((frames * freq * 10 + elapsed / 2) / elapsed);
        unsigned work = ms10(work_ticks, frames);
        if (diag_override >= 0 ? diag_override : console_settings.fps) {
            unsigned q = queue_low == UINT32_MAX ? 0 : queue_low;
            char stat[88];
            snprintf(stat, sizeof(stat), "FPS %u.%u  WORK %u.%u  REN %u  BLIT %u  AUD %u  Q%u/%u R%u",
                       fps / 10, fps % 10, work / 10, work % 10,
                       ms10(render_ticks, frames), ms10(draw_ticks, frames),
                       ms10(audio_ticks, frames), q, queue_high, audio_recoveries);
            draw_stats(stat);
        }
        interval_start = now;
        frames = 0;
        render_ticks = draw_ticks = audio_ticks = work_ticks = 0;
        queue_low = UINT32_MAX;
        queue_high = 0;
    }
    pace(ticks());
    prev_frame = ticks();
}
int main(void)
{
    XVideoSetMode(640, 480, 32, REFRESH_DEFAULT);
    const char *problem = load_assets();
    if (problem) {
        debugPrint("Sunset Riders Arcade\nGame data error: %s\n", problem);
        debugPrint("Use the original 4-player EAC ssriders.zip.\n");
    } else if ((problem = game_reset(false, true)) != NULL) {
        debugPrint("Core initialization failed: %s\n", problem);
    } else {
        SDL_SetMainReady();
        SDL_Init(SDL_INIT_GAMECONTROLLER);
        xbox_lan_network_start();
        audio = pcm_startup();
        freq = SDL_GetPerformanceFrequency();
        uint64_t period = freq * SSRIDERS_FRAME_CYCLES;
        delta_ticks = period / SSRIDERS_CPU_CLOCK;
        delta_rem = period % SSRIDERS_CPU_CLOCK;
        interval_start = prev_frame = ticks();
        queue_low = UINT32_MAX;
        queue_high = 0;
        console_settings_open("E:\\ssriders-mwe.ini");
        console_settings.full_screen = true;
        console_settings.wide = WIDE_OFF;
        console_settings.pixels = PIXELS_SHARP;
        ssriders_video_reset();
        console_attach("D:\\");
        program_vblank_end = ssriders_video_vblank_end;
        program_vblank_start = video_start;
        program_frame_done = end_frame;
        program_run();
        while (console_lan_reset_wanted()) {
            memcpy(lan_local_eeprom, ssriders_board.eeprom.data, sizeof(lan_local_eeprom));
            lan_eeprom_lent = true;
            lan_pending_start = false;
            if ((problem = game_reset(false, true)) != NULL) {
                debugPrint("System Link reset failed: %s\n", problem);
                break;
            }
            ssriders_video_reset();
            console_lan_begin();
            if (audio)
                audio = pcm_reset();
            bridge = (struct pcm_bridge){0};
            deadline = carry = 0;
            prev_frame = interval_start = ticks();
            frames = render_ticks = draw_ticks = audio_ticks = work_ticks = 0;
            queue_low = UINT32_MAX;
            queue_high = 0;
            program_run();
        }
        if (console_quit_requested()) {
            return_to_dashboard();
        }
        debugPrint("Game stopped.\n");
    }
    for (;;) Sleep(1000);
}
