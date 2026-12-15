/* Read-only Boss Rush entry state. The encoded fields have no host padding,
   pointers, or absolute timers. Native stage dispatch still spawns the boss. */
#include "boss_checkpoint.h"

#if defined(SSRIDERS_BOSS_BANK) || defined(SSRIDERS_BOSS_CAPTURE)
#include "console_internal.h"
#include "boss_wide.h"
#include "game/assets.h"
#include "game/support.h"
#include <string.h>
#ifdef SSRIDERS_BOSS_CAPTURE
#include <stdio.h>
#endif
#ifdef SSRIDERS_BOSS_BANK
#include "inflate.h"
#endif

enum { REGISTERS = 23, KEY_WORDS = 8, BANK_HEADER = 48, BANK_ROW = 40 };
enum { ASSET_KEY, STAGE_KEY, LOOP_KEY, SEATS_KEY, RIDERS_KEY, DIFFICULTY_KEY, REGION_KEY, WIDE_KEY };

#define CHECKPOINT_BYTES(X) \
    X(work_ram) X(palette) X(tile_ram) X(char_rom_bank) X(char_rom_bank_2) \
    X(rom_subbank) X(rmrd) X(k052109_irq_control) X(sprite_ram) X(k053244) \
    X(sprite_bank) X(dim_c) X(k053251) X(dim_v) X(protection_ram)

static struct checkpoint {
    uint8_t magic[4], size[4], key[KEY_WORDS][4], checksum[4];
#define WIRE_FIELD(field) uint8_t field[sizeof(ssriders_board.field)];
    CHECKPOINT_BYTES(WIRE_FIELD)
#undef WIRE_FIELD
    uint8_t sprite_words[SSRIDERS_K053245_RAM_SIZE * 2], reg[REGISTERS][4];
    uint8_t wide[BOSS_WIDE_WORDS][4];
} state;
_Static_assert(sizeof(state) == 64710, "Bump the checkpoint schema when its layout changes");
static uint32_t attempted_key[KEY_WORDS], asset_version;
static bool measured_assets;
static bool attempted, restored;
#ifdef SSRIDERS_BOSS_CAPTURE
static const char *capture_path;
static bool captured, pending;
#endif

static uint32_t read32(const uint8_t *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

static uint32_t hash(uint32_t h, const uint8_t *p, size_t n)
{
    while (n--) h = (h ^ *p++) * 16777619u;
    return h;
}

static uint32_t checksum(void)
{
    const uint8_t *p = (const uint8_t *)&state;
    return hash(hash(2166136261u, p, 40), p + 44, sizeof(state) - 44);
}

static void checkpoint_key(uint32_t key[KEY_WORDS], unsigned stage, unsigned seats)
{
    const uint32_t values[KEY_WORDS] = {asset_version, stage, second_loop, seats, 0,
        (uint32_t)(console_settings.difficulty + 1), region_variant, (uint32_t)console_wide_in_effect()};
    memcpy(key, values, sizeof(values));
    for (unsigned i = 0; i < CONSOLE_PLAYERS; ++i)
        if (seats & (1u << i))
            key[RIDERS_KEY] |= (uint32_t)RAM8(p1_character_ADDRESS + i) << (i * 8);
}

static int compare_key(const uint8_t *row, const uint32_t key[KEY_WORDS])
{
    for (unsigned i = 0; i < KEY_WORDS; ++i) {
        const uint32_t v = read32(row + i * 4);
        if (v != key[i]) return v < key[i] ? -1 : 1;
    }
    return 0;
}

#ifdef SSRIDERS_BOSS_BANK
extern const uint8_t ssriders_boss_bank[];
extern const size_t ssriders_boss_bank_size;

static bool load_stock(const uint32_t key[KEY_WORDS])
{
    const uint8_t *bank = ssriders_boss_bank;
    const size_t length = ssriders_boss_bank_size;
    if (length < BANK_HEADER || memcmp(bank, "SRBP", 4) ||
        read32(bank + 4) != 1u || read32(bank + 8) != sizeof(state))
        return false;
    size_t first = 0, last = read32(bank + 12);
    if (last > (length - BANK_HEADER) / BANK_ROW) return false;
    const size_t data = BANK_HEADER + last * BANK_ROW;
    while (first < last) {
        const size_t mid = first + (last - first) / 2;
        const uint8_t *row = bank + BANK_HEADER + mid * BANK_ROW;
        const int cmp = compare_key(row, key);
        if (cmp == 0) {
            const size_t offset = read32(row + 32), count = read32(row + 36);
            return offset >= data && offset <= length && count && count <= length - offset &&
                inflate_raw(bank + offset, count, (uint8_t *)&state, sizeof(state)) &&
                !memcmp(state.magic, "SRW6", 4) && read32(state.size) == sizeof(state) &&
                compare_key((const uint8_t *)&state.key, key) == 0 && read32(state.checksum) == checksum();
        }
        if (cmp < 0) first = mid + 1;
        else last = mid;
    }
    return false;
}
#endif

/* The asset-layout version alone cannot distinguish modified program data.
   Only hash the loaded program-data spans, once per attach, never mutable RAM. */
static uint32_t asset_identity(void)
{
    const game_assets_span *spans;
    const size_t count = game_assets_loaded_spans(GAME_ASSETS_PROGRAM, &spans);
    uint32_t h = game_assets_version();
    if (!count) return 0;
    for (size_t i = 0; i < count; ++i) {
        const uint8_t *bytes = assets_data_at(spans[i].place);
        if (!bytes) return 0;
        h = hash(h, bytes, spans[i].length);
    }
    return h;
}

void boss_checkpoint_assets_loaded(void)
{
    const uint16_t one = 1;
    asset_version = *(const uint8_t *)&one && game_context_count == REGISTERS ? asset_identity() : 0;
    measured_assets = true;
}
void boss_checkpoint_begin(void)
{
    /* Source RAM uses the runtime's documented little-endian layout. */
    if (!measured_assets) asset_version = 0;
    attempted = restored = false;
#ifdef SSRIDERS_BOSS_CAPTURE
    captured = pending = false;
#endif
}

#ifdef SSRIDERS_BOSS_CAPTURE
static void write32(uint8_t *p, uint32_t v)
{
    for (unsigned i = 0; i < 4; ++i) p[i] = (uint8_t)(v >> (8 * i));
}

static void capture_state(const uint32_t key[KEY_WORDS])
{
    memcpy(state.magic, "SRW6", 4);
    write32(state.size, sizeof(state));
    for (unsigned i = 0; i < KEY_WORDS; ++i) write32(state.key[i], key[i]);
#define CAPTURE_FIELD(field) memcpy(&state.field, &ssriders_board.field, sizeof(state.field));
    CHECKPOINT_BYTES(CAPTURE_FIELD)
#undef CAPTURE_FIELD
    for (unsigned i = 0; i < SSRIDERS_K053245_RAM_SIZE; ++i) {
        const uint16_t v = ssriders_board.k053245_buffer[i];
        state.sprite_words[i * 2] = (uint8_t)v;
        state.sprite_words[i * 2 + 1] = (uint8_t)(v >> 8);
    }
    write32(state.reg[0], 0); /* Never copy the live simulated stack pointer. */
    for (unsigned i = 1; i < REGISTERS; ++i) write32(state.reg[i], *game_context[i]);
    uint32_t wide[BOSS_WIDE_WORDS];
    boss_wide_checkpoint_save(wide);
    for (unsigned i = 0; i < BOSS_WIDE_WORDS; ++i) write32(state.wide[i], wide[i]);
    captured = true;
}
#endif

#ifdef SSRIDERS_BOSS_BANK
/* The machine's RAM arrays precede host pointers and absolute timing.
   Keep the host, EEPROM, controller and Z80 state live. Merge the run's
   score, lives, difficulty and credits before native stage dispatch. */
static void restore(void)
{
    enum { SOUND_RING = 0x1044C0u, COIN_BASE = 0x104020u,
        SCORES = 0x104400u, INPUT_FIRST = system_inputs_ADDRESS,
        INPUT_SIZE = p4_game_controls_last_ADDRESS + 1 - INPUT_FIRST };
    struct player_record player[CONSOLE_PLAYERS];
    unsigned char stacks[SSRIDERS_STACKS_END - SSRIDERS_STACKS];
    unsigned char regs[SSRIDERS_SAVED_REGISTERS_END - SSRIDERS_SAVED_REGISTERS];
    unsigned char ring[128], coins[48], scores[80], controls[INPUT_SIZE];
    unsigned char lost[CONSOLE_PLAYERS], chars[CONSOLE_PLAYERS];
    const uint32_t sound_read = sound_queue_read, sound_write = sound_queue_write, best = top_score;
    const uint16_t rng = random_state, rv = random_value;
    const uint8_t diff = difficulty_in_use, rank = difficulty_rank, closed = continues_closed;
    const uint8_t live_free_play = free_play, live_credited = slots_credited;
    const uint8_t lives = lives_per_credit, demo = demo_sounds, stereo = power_on_sound_setting,
        flip = flip_screen;

    for (unsigned i = 0; i < CONSOLE_PLAYERS; ++i) {
        player[i] = *PLAYER_RECORD(PLAYER_RECORD_ADDRESS(i));
        lost[i] = RAM8(p1_lives_lost_ADDRESS + i);
        chars[i] = RAM8(p1_character_ADDRESS + i);
    }
    memcpy(stacks, ssriders_work_ram_at(SSRIDERS_STACKS, sizeof(stacks)), sizeof(stacks));
    memcpy(regs, ssriders_work_ram_at(SSRIDERS_SAVED_REGISTERS, sizeof(regs)), sizeof(regs));
    memcpy(ring, ssriders_work_ram_at(SOUND_RING, sizeof(ring)), sizeof(ring));
    memcpy(coins, ssriders_work_ram_at(COIN_BASE, sizeof(coins)), sizeof(coins));
    memcpy(scores, ssriders_work_ram_at(SCORES, sizeof(scores)), sizeof(scores));
    memcpy(controls, ssriders_work_ram_at(INPUT_FIRST, sizeof(controls)), sizeof(controls));

#define RESTORE_FIELD(field) memcpy(&ssriders_board.field, &state.field, sizeof(state.field));
    CHECKPOINT_BYTES(RESTORE_FIELD)
#undef RESTORE_FIELD
    for (unsigned i = 0; i < SSRIDERS_K053245_RAM_SIZE; ++i)
        ssriders_board.k053245_buffer[i] = (uint16_t)state.sprite_words[i * 2] |
            ((uint16_t)state.sprite_words[i * 2 + 1] << 8);


    memcpy(ssriders_work_ram_at(SSRIDERS_STACKS, sizeof(stacks)), stacks, sizeof(stacks));
    memcpy(ssriders_work_ram_at(SSRIDERS_SAVED_REGISTERS, sizeof(regs)), regs, sizeof(regs));
    memcpy(ssriders_work_ram_at(SOUND_RING, sizeof(ring)), ring, sizeof(ring));
    memcpy(ssriders_work_ram_at(COIN_BASE, sizeof(coins)), coins, sizeof(coins));
    memcpy(ssriders_work_ram_at(SCORES, sizeof(scores)), scores, sizeof(scores));
    memcpy(ssriders_work_ram_at(INPUT_FIRST, sizeof(controls)), controls, sizeof(controls));

    uint32_t wide[BOSS_WIDE_WORDS];
    for (unsigned i = 0; i < BOSS_WIDE_WORDS; ++i) wide[i] = read32(state.wide[i]);
    boss_wide_checkpoint_load(wide);
    for (unsigned i = 1; i < REGISTERS; ++i)
        *game_context[i] = read32(state.reg[i]);
    sound_queue_read = sound_read;
    sound_queue_write = sound_write;
    top_score = best;
    random_state = rng;
    random_value = rv;
    difficulty_in_use = diff;
    difficulty_rank = rank;
    continues_closed = closed;
    free_play = live_free_play;
    slots_credited = live_credited;
    lives_per_credit = lives;
    demo_sounds = demo;
    power_on_sound_setting = stereo;
    if (flip_screen != flip) {
        flip_screen = flip;
        apply_screen_flip();
    }
    for (unsigned i = 0; i < CONSOLE_PLAYERS; ++i) {
        struct player_record *p = PLAYER_RECORD(PLAYER_RECORD_ADDRESS(i));
        p->lives = player[i].lives;
        p->score = player[i].score;
        p->extends = player[i].extends;
        p->next_extend = player[i].next_extend;
        p->continue_timer = player[i].continue_timer;
        RAM8(p1_lives_lost_ADDRESS + i) = lost[i];
        RAM8(p1_character_ADDRESS + i) = chars[i];
    }
}

#endif

bool boss_checkpoint_step(unsigned stage, unsigned seats, unsigned frames, bool crossing)
{
    if (!asset_version || restored || !seats || stage >= 8 || frames < (stage == 3 ? 1u : 48u))
        return false;
    uint32_t key[KEY_WORDS];
    checkpoint_key(key, stage, seats);
    if (!attempted || memcmp(attempted_key, key, sizeof(key))) {
        attempted = true;
        memcpy(attempted_key, key, sizeof(key));
#ifdef SSRIDERS_BOSS_BANK
        if (crossing && load_stock(key)) {
            restore();
            restored = true;
            return true;
        }
#else
        (void)crossing;
#endif
    }
#ifdef SSRIDERS_BOSS_CAPTURE
    if (capture_path && !pending) capture_state(key);
#endif
    return false;
}

#ifdef SSRIDERS_BOSS_CAPTURE
void boss_checkpoint_capture_to(const char *path)
{
    capture_path = path;
}

void boss_checkpoint_spawn(unsigned stage, unsigned seats, uint32_t table)
{
    static const uint32_t tables[] = {
        simon_greedwell_parts_difficulty_ADDRESS, hawkeye_hank_hatfield_parts_difficulty_ADDRESS,
        dark_horse_parts_difficulty_ADDRESS, smith_bros_parts_difficulty_ADDRESS,
        el_greco_parts_difficulty_ADDRESS, chief_scalpem_parts_difficulty_ADDRESS,
        paco_loco_parts_difficulty_ADDRESS, sir_richard_rose_parts_difficulty_ADDRESS
    };
    if (!capture_path || !captured || stage >= sizeof(tables) / sizeof(tables[0]) ||
        table != tables[stage]) return;
    uint32_t key[KEY_WORDS];
    checkpoint_key(key, stage, seats);
    pending = compare_key((const uint8_t *)&state.key, key) == 0;
}
static void scrub_ram(uint32_t address, size_t size)
{
    const unsigned char *live = ssriders_work_ram_at(address, (uint32_t)size);
    memset(state.work_ram + (live - ssriders_board.work_ram), 0, size);
}

/* Do not save the live-run values that restore() always supplies separately. */
static void scrub_run(void)
{
    scrub_ram(SSRIDERS_STACKS, SSRIDERS_STACKS_END - SSRIDERS_STACKS);
    scrub_ram(SSRIDERS_SAVED_REGISTERS, SSRIDERS_SAVED_REGISTERS_END - SSRIDERS_SAVED_REGISTERS);
    scrub_ram(0x1044C0u, 128);   /* Sound command ring. */
    scrub_ram(0x104020u, 48);    /* Cabinet coin counters and current credits. */
    scrub_ram(0x104400u, 80);    /* Leaderboard, including initials. */
    scrub_ram(system_inputs_ADDRESS, p4_game_controls_last_ADDRESS + 1 - system_inputs_ADDRESS);
    scrub_ram(lives_per_credit_ADDRESS, 1);
    scrub_ram(demo_sounds_ADDRESS, 1);
    scrub_ram(power_on_sound_setting_ADDRESS, 1);
    /* Keep flip_screen: it identifies the orientation of the saved video latches. */
    scrub_ram(sound_queue_write_ADDRESS, 8);
    scrub_ram(top_score_ADDRESS, 4);
    scrub_ram(random_value_ADDRESS, 4);
    scrub_ram(difficulty_in_use_ADDRESS, 1);
    scrub_ram(difficulty_rank_ADDRESS, 1);
    scrub_ram(continues_closed_ADDRESS, 1);
    scrub_ram(free_play_ADDRESS, 1);
    scrub_ram(slots_credited_ADDRESS, 1);
    scrub_ram(p1_lives_lost_ADDRESS, CONSOLE_PLAYERS);
    scrub_ram(p1_character_ADDRESS, CONSOLE_PLAYERS);
    for (unsigned i = 0; i < CONSOLE_PLAYERS; ++i) {
        /* Physical work RAM runs backwards relative to the logical addresses. */
        const uint32_t record = PLAYER_RECORD_ADDRESS(i);
        scrub_ram(record, 1);         /* lives */
        scrub_ram(record + 2, 10);    /* next extend, score, extends, continue timer */
    }
}


bool boss_checkpoint_write_capture(void)
{
    if (!pending) return false;
    scrub_run();
    write32(state.checksum, checksum());
    FILE *f = fopen(capture_path, "wb");
    if (!f) return false;
    const bool complete = fwrite(&state, 1, sizeof(state), f) == sizeof(state);
    const bool closed = fclose(f) == 0;
    return complete && closed;
}
#endif
#endif
