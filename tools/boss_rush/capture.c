#include "console_internal.h"
#include "boss_checkpoint.h"
#include "ssriders/program.h"
#include "ssriders/video.h"
#include "game/game.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
/* Test-only driver: launches Boss Rush via normal controls, then lets a private
   fixture choose the initial wanted poster. Not linked into release targets. */
unsigned g_party,g_stage,g_loop,g_mask,g_age,g_spawn,g_warp;
static bool capture_ok, gate_approach;
static unsigned capture_wide;
static void done(void) {
    uint8_t pads[4]={0};
    if ((console.frame&7u)==4u) {
        if (console.page==PAGE_PRESENTATION || console.page==PAGE_ATTRACT) console_any_button();
        else if (console.page==PAGE_MENU || console.page==PAGE_BOUNTY)
            pads[0]=console.line==0?SSRIDERS_DOWN:SSRIDERS_BUTTON1;
        else if (console.page==PAGE_CHOICE) {
            unsigned ctrl=0;
            for(unsigned rider=0;rider<4;rider++) if(g_mask&(1u<<rider)){
                if(!console.picked[ctrl])
                    pads[ctrl]=(console.cursor[ctrl]<0||(unsigned)console.cursor[ctrl]==rider)?SSRIDERS_BUTTON1:SSRIDERS_RIGHT;
                ++ctrl;
            }
        }
    }
    console_controls(pads,0);
    /* The 4:3 input route goes through Richard's gate through normal play.
       Once through, allow the requested WIDE arena to settle and let the
       unchanged game initialize Richard in that geometry. */
    if (gate_approach && stage_number == 7 && layer_a_progress >= 3270u) {
        console_settings.wide = (int)capture_wide;
        gate_approach = false;
    }
    console_wide_frame();
    game_end_frame();
    if (g_spawn && ++g_age >= 90) {
        capture_ok = g_warp != 0 || boss_checkpoint_write_capture();
        program_stop();
    }
    if (!(ssriders_board.frame%3000)) fprintf(stderr,"f=%llu page=%d scene=%u stage=%u camera=%u seats=%x\n",(unsigned long long)ssriders_board.frame,console.page,game_scene,stage_number,layer_a_progress,players_playing);
    if (ssriders_board.frame>15700) program_stop();
}
static void video(void) { ssriders_video_vblank_start(NULL); }
int main(int argc,char **argv) {
    if (argc != 8) {
        fprintf(stderr, "Usage: %s ROM_ZIP OUTPUT_ARENA STAGE SEATS RANK WIDE capture|replay\n", argv[0]);
        return 2;
    }
    g_stage=atoi(argv[3])-1;
    g_mask=strtoul(argv[4],0,16);
    for (unsigned mask = g_mask; mask; mask >>= 1) g_party += mask & 1u;
    const unsigned rank = (unsigned)atoi(argv[5]);
    const unsigned wide = (unsigned)atoi(argv[6]);
    const bool replay = !strcmp(argv[7], "replay");
    if (g_stage >= 8 || !g_mask || g_mask > 15 || !rank || rank > 8 ||
        wide >= WIDE_AUTO || (!replay && strcmp(argv[7], "capture"))) return 2;
    const char *err = game_load_rom_set(argv[1]);
    if(!err) err=game_reset(false,true);
    if(err){fprintf(stderr,"%s\n",err);return 2;}
    console_settings_open("");
    console_settings.difficulty = (int)rank - 1;
    capture_wide = wide;
    gate_approach = !replay && g_stage == 7 && wide != WIDE_OFF;
    console_settings.wide = gate_approach ? WIDE_OFF : (int)wide;
    console_attach("./");
    console_settings.konami_code=true;
    console.infinite_lives=true;
    if (!replay) boss_checkpoint_capture_to(argv[2]);
    ssriders_video_reset();
    program_vblank_start=video;
    program_vblank_end=ssriders_video_vblank_end;
    program_frame_done=done;
    program_run();
    printf("RESULT stage=%u party=%u loop=%u pattern=%x warp=%u spawned=%u end=%llu\n",g_stage+1,g_party,g_loop,g_mask,g_warp,g_spawn,(unsigned long long)ssriders_board.frame);
    return !g_spawn || !capture_ok || (replay != (g_warp != 0));
}
