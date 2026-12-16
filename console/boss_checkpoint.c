/* Xbox Boss Rush arena checkpoints, not save games. See ports/xbox/README.md. */
#include "boss_checkpoint.h"

#ifdef SSRIDERS_BOSS_CHECKPOINTS
#include "console_internal.h"
#include "game/assets.h"
#include "game/support.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#ifdef SSRIDERS_BOSS_BUILTINS
#include "../runtime/src/inflate.h"
#endif

/* Bump the schema if the game's arena RAM, register list or frame boundary changes.
   The payload is intentionally native to this Xbox build family. */
enum { WARP_MAGIC = 0x34575253u, WARP_REGISTERS = 23, PATH_LEN = 96,
       VIDEO_PREFIX = offsetof(ssriders_machine, eeprom) };
struct checkpoint_key {
    uint32_t assets, stage, loop, seats, characters, difficulty, region;
};
struct checkpoint {
    uint32_t magic, size;
    struct checkpoint_key key;
    uint32_t checksum;
    unsigned char board[VIDEO_PREFIX];
    unsigned char protection[SSRIDERS_PROTECTION_RAM_SIZE];
    uint32_t reg[WARP_REGISTERS];
};
static struct checkpoint state;
static struct checkpoint_key attempted_key;
static uint32_t assets_version;
static bool enabled, attempted, candidate, restored, finished, pending;
static char root[48], path[PATH_LEN];

static uint32_t hash(uint32_t h, const void *data, size_t count)
{
    const unsigned char *p = data;
    while (count--) h = (h ^ *p++) * 16777619u;
    return h;
}

static uint32_t checksum(void)
{
    uint32_t h = hash(2166136261u, &state, offsetof(struct checkpoint, checksum));
    return hash(h, (const unsigned char *)&state + offsetof(struct checkpoint, board),
        sizeof(state) - offsetof(struct checkpoint, board));
}

static struct checkpoint_key key(unsigned stage, unsigned seats)
{
    struct checkpoint_key k = {assets_version, stage, second_loop, seats, 0,
        (uint32_t)(console_settings.difficulty + 1), region_variant};
    for (unsigned i = 0; i < CONSOLE_PLAYERS; ++i)
        if (seats & (1u << i))
            k.characters |= (uint32_t)RAM8(p1_character_ADDRESS + i) << (i * 8);
    return k;
}

static bool same_key(const struct checkpoint_key *a, const struct checkpoint_key *b)
{
    return a->assets == b->assets && a->stage == b->stage && a->loop == b->loop &&
        a->seats == b->seats && a->characters == b->characters &&
        a->difficulty == b->difficulty && a->region == b->region;
}

void boss_checkpoint_open(const char *directory)
{
    enabled = false;
    const size_t n = strlen(directory);
    if (!n || n >= sizeof(root) || game_context_count != WARP_REGISTERS) return;
    memcpy(root, directory, n + 1);
    char opt_out[PATH_LEN];
    const int len = snprintf(opt_out, sizeof(opt_out), "%sssriders-boss-warp-off.flag", root);
    if (len < 0 || (size_t)len >= sizeof(opt_out)) return;
    FILE *f = fopen(opt_out, "rb");
    if (f) fclose(f);
    else {
        assets_version = game_assets_version();
        enabled = true;
    }
}

void boss_checkpoint_begin(void)
{
    attempted = candidate = restored = finished = pending = false;
    path[0] = 0;
}

static bool valid_state(const struct checkpoint_key *expected)
{
    return state.magic == WARP_MAGIC && state.size == sizeof(state) &&
        same_key(&state.key, expected) && state.checksum == checksum();
}

#ifdef SSRIDERS_BOSS_BUILTINS
/* Sorted compact index, then raw DEFLATE streams. Inflate only the requested
   entry directly into the existing scratch state, never the complete bank. */
extern const uint8_t ssriders_boss_pack_start[], ssriders_boss_pack_end[];

static uint32_t pack_le32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
        ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static bool load_stock(const struct checkpoint_key *expected)
{
    const uint8_t *const bank = ssriders_boss_pack_start;
    const size_t length = (uintptr_t)ssriders_boss_pack_end - (uintptr_t)bank;
    enum { HEADER = 16, ENTRY = 36 };
    if (length < HEADER || memcmp(bank, "SRBT", 4) ||
        pack_le32(bank + 4) != 1 || pack_le32(bank + 8) != sizeof(state))
        return false;
    size_t first = 0, last = pack_le32(bank + 12);
    if (last > (length - HEADER) / ENTRY)
        return false;
    const size_t data_start = HEADER + last * ENTRY;
    const uint32_t key_words[] = {
        expected->assets, expected->stage, expected->loop, expected->seats,
        expected->characters, expected->difficulty, expected->region
    };
    while (first < last) {
        const size_t mid = first + (last - first) / 2;
        const uint8_t *const entry = bank + HEADER + mid * ENTRY;
        size_t i = 0;
        while (i < sizeof(key_words) / sizeof(key_words[0]) &&
            pack_le32(entry + i * 4) == key_words[i])
            ++i;
        if (i == sizeof(key_words) / sizeof(key_words[0])) {
            const size_t offset = pack_le32(entry + 28);
            const size_t size = pack_le32(entry + 32);
            return offset >= data_start && offset <= length && size &&
                size <= length - offset &&
                inflate_raw(bank + offset, size, (uint8_t *)&state, sizeof(state)) &&
                valid_state(expected);
        }
        if (pack_le32(entry + i * 4) < key_words[i])
            first = mid + 1;
        else
            last = mid;
    }
    return false;
}
#endif

static bool load(const char *file, const struct checkpoint_key *expected)
{
    FILE *f = fopen(file, "rb");
    if (!f) return false;
    const bool complete = fread(&state, 1, sizeof(state), f) == sizeof(state)
        && fgetc(f) == EOF && !ferror(f);
    fclose(f);
    return complete && valid_state(expected);
}

static void capture(const struct checkpoint_key *expected)
{
    state.magic = WARP_MAGIC;
    state.size = sizeof(state);
    state.key = *expected;
    memcpy(state.board, &ssriders_board, sizeof(state.board));
    memcpy(state.protection, ssriders_board.protection_ram, sizeof(state.protection));
    state.reg[0] = 0; /* Never save the running C call's simulated stack pointer. */
    for (unsigned i = 1; i < WARP_REGISTERS; ++i)
        state.reg[i] = *game_context[i];
}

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

    memcpy(&ssriders_board, state.board, sizeof(state.board));
    memcpy(ssriders_board.protection_ram, state.protection, sizeof(state.protection));

    memcpy(ssriders_work_ram_at(SSRIDERS_STACKS, sizeof(stacks)), stacks, sizeof(stacks));
    memcpy(ssriders_work_ram_at(SSRIDERS_SAVED_REGISTERS, sizeof(regs)), regs, sizeof(regs));
    memcpy(ssriders_work_ram_at(SOUND_RING, sizeof(ring)), ring, sizeof(ring));
    memcpy(ssriders_work_ram_at(COIN_BASE, sizeof(coins)), coins, sizeof(coins));
    memcpy(ssriders_work_ram_at(SCORES, sizeof(scores)), scores, sizeof(scores));
    memcpy(ssriders_work_ram_at(INPUT_FIRST, sizeof(controls)), controls, sizeof(controls));

    for (unsigned i = 1; i < WARP_REGISTERS; ++i)
        *game_context[i] = state.reg[i];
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

bool boss_checkpoint_step(unsigned stage, unsigned seats, unsigned frames, bool crossing)
{
    if (!enabled || finished || restored || !seats || stage >= 8) return false;
    struct checkpoint_key k = key(stage, seats);
    const unsigned settle = stage == 3 ? 1 : 48; /* Smith Bros appear almost immediately. */
    if (frames < settle) return false;
    if (!attempted || !same_key(&attempted_key, &k)) {
        attempted = true;
        attempted_key = k;
        candidate = false;
        const int n = snprintf(path, sizeof(path), "%sssr-br%08lX-%u-%x-%08lx-%u-%u-%u.dat",
            root, (unsigned long)WARP_MAGIC, stage + 1, seats, (unsigned long)k.characters,
            k.difficulty, k.region, k.loop);
        if (n < 0 || (size_t)n >= sizeof(path)) { path[0] = 0; return false; }
        if (crossing && (
#ifdef SSRIDERS_BOSS_BUILTINS
            load_stock(&k) ||
#endif
            load(path, &k))) {
            restore();
            restored = true;
            return true;
        }
    }
    if (path[0]) {
        /* Save the last pre-dispatch frame, only after the native boss initializer confirms it. */
        capture(&k);
        candidate = true;
    }
    return false;
}

void boss_checkpoint_spawn(unsigned stage, unsigned seats, uint32_t table)
{
    static const uint32_t boss_tables[] = {
        simon_greedwell_parts_difficulty_ADDRESS, hawkeye_hank_hatfield_parts_difficulty_ADDRESS,
        dark_horse_parts_difficulty_ADDRESS, smith_bros_parts_difficulty_ADDRESS,
        el_greco_parts_difficulty_ADDRESS, chief_scalpem_parts_difficulty_ADDRESS,
        paco_loco_parts_difficulty_ADDRESS, sir_richard_rose_parts_difficulty_ADDRESS
    };
    if (!enabled || finished || stage >= sizeof(boss_tables) / sizeof(boss_tables[0])
        || table != boss_tables[stage]) return;
    finished = true;
    const struct checkpoint_key live_key = key(stage, seats);
    pending = candidate && same_key(&state.key, &live_key);
}

static void scrub_ram(uint32_t address, size_t size)
{
    const unsigned char *live = ssriders_work_ram_at(address, (uint32_t)size);
    memset(state.board + offsetof(ssriders_machine, work_ram) + (live - ssriders_board.work_ram), 0, size);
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

/* Publish only a completed local cache. Disk errors cannot change gameplay. */
void boss_checkpoint_flush(void)
{
    if (!pending) return;
    pending = false;
    char temp[PATH_LEN + 4];
    const int n = snprintf(temp, sizeof(temp), "%s.tmp", path);
    if (n < 0 || (size_t)n >= sizeof(temp)) return;

    scrub_run();
    state.checksum = checksum();
    FILE *f = fopen(temp, "wb");
    if (!f) return;
    const bool wrote = fwrite(&state, 1, sizeof(state), f) == sizeof(state);
    const bool closed_ok = fclose(f) == 0;
    if (!wrote || !closed_ok || rename(temp, path) != 0)
        remove(temp);
}
#endif
