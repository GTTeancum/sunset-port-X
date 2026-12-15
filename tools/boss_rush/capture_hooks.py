#!/usr/bin/env python3
"""Install capture-only hooks in a temporary copy, never in the shipping game."""
import argparse
from pathlib import Path

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("bounty", type=Path)
parser.add_argument("output", type=Path)
args = parser.parse_args()
source = args.bounty.read_text()


def replace(old, new):
    global source
    if source.count(old) != 1:
        raise SystemExit(f"Capture hook no longer matches {args.bounty}: {old.splitlines()[0]}")
    source = source.replace(old, new, 1)


replace(
    "static void boss_rush_frame(void)\n{\n",
    """extern unsigned g_stage, g_party, g_loop, g_spawn, g_warp, g_mask;
static void boss_rush_frame(void)
{
    /* Start at the selected wanted poster, then take its native route. */
    if (crossing && game_scene == SCENE_POSTER && scene_step == 0) {
        put_stage(g_stage);
        rush_stage = g_stage;
        second_loop = g_loop;
    }
""",
)
replace(
    "        restore_crossing_stats(); /* Keep real stats, not temporary crossing lives. */",
    """    {
        ++g_warp;
        restore_crossing_stats(); /* Keep real stats, not temporary crossing lives. */
    }""",
)
replace(
    "\t\tif ((in & SEAT_BIT(seat)) && !(player >= 0 && console.change[player]))\n"
    "\t\t\tssriders_board.players[seat] = (uint8_t)~pressed;",
    """        if ((in & SEAT_BIT(seat)) && !(player >= 0 && console.change[player])) {
            unsigned desired = pressed;
            if (g_stage == 7 && !g_spawn && layer_a_progress >= 2940u) {
                /* Drive the actual Gatling gate with cabinet input. */
                const unsigned t = (unsigned)ssriders_board.frame;
                unsigned first = 0;
                while (!(in & (1u << first))) ++first;
                const int x = (int16_t)OBJECT(SPRITE_RAM + 0x1c80u + 0x300u * seat)->x;
                const int dx = (seat == first ? 147 : 215) - x;
                desired = (dx > 3 ? SSRIDERS_RIGHT : dx < -3 ? SSRIDERS_LEFT : 0) |
                    SSRIDERS_UP | (t % 8u < 3u ? SSRIDERS_BUTTON1 : 0) |
                    (seat == first && t % 41u < 4u && x > 159 ? SSRIDERS_BUTTON2 : 0);
            }
            ssriders_board.players[seat] = (uint8_t)~desired;
        }""",
)
replace(
    "        boss_checkpoint_spawn(stage_number, seats_in(), table);",
    """        boss_checkpoint_spawn(stage_number, seats_in(), table);
    static const uint32_t tables[] = {
        simon_greedwell_parts_difficulty_ADDRESS, hawkeye_hank_hatfield_parts_difficulty_ADDRESS,
        dark_horse_parts_difficulty_ADDRESS, smith_bros_parts_difficulty_ADDRESS,
        el_greco_parts_difficulty_ADDRESS, chief_scalpem_parts_difficulty_ADDRESS,
        paco_loco_parts_difficulty_ADDRESS, sir_richard_rose_parts_difficulty_ADDRESS
    };
    if (!g_spawn && console.page == PAGE_GAME && console.hunt == HUNT_BOSS_RUSH &&
        stage_number == g_stage && table == tables[g_stage]) {
        if (seats_in() != g_mask) {
            fprintf(stderr, "wrong mask=%x, expected %x\\n", seats_in(), g_mask);
            return;
        }
        g_spawn = (unsigned)ssriders_board.frame;
        fprintf(stderr, "SPAWN stage=%u mask=%x frame=%u loop=%u region=%u health=%u\\n",
            stage_number + 1, seats_in(), g_spawn, second_loop, region_variant, OBJECT(object)->health);
    }""",
)
args.output.write_text(source)
