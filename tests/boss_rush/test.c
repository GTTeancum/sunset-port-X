#define _POSIX_C_SOURCE 200809L
#include "boss_checkpoint.h"
#include "boss_wide.h"
#include "console_internal.h"
#include "game/assets.h"
#include "game/support.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

ssriders_machine ssriders_board;
console_settings_t console_settings;
static uint32_t reg[23];
uint32_t *const game_context[] = {
    &reg[0],&reg[1],&reg[2],&reg[3],&reg[4],&reg[5],&reg[6],&reg[7],&reg[8],&reg[9],&reg[10],&reg[11],
    &reg[12],&reg[13],&reg[14],&reg[15],&reg[16],&reg[17],&reg[18],&reg[19],&reg[20],&reg[21],&reg[22]};
const size_t game_context_count = 23;
static int wide = WIDE_OFF, flip_calls, wide_loads;
static uint32_t wide_state[BOSS_WIDE_WORDS];
void boss_wide_checkpoint_save(uint32_t words[BOSS_WIDE_WORDS]) {
    memcpy(words,wide_state,sizeof wide_state);
}
void boss_wide_checkpoint_load(const uint32_t words[BOSS_WIDE_WORDS]) {
    memcpy(wide_state,words,sizeof wide_state);
    ++wide_loads;
}
static uint32_t wide_word(unsigned i,unsigned seed) {
    return 0x81357900u ^ (seed*0x01020408u) ^ (i*0x00100305u);
}
static uint8_t asset[2][4]={{0xf1,0x2f,0x89,0},{0x04,0xa8,0xff,0x01}};
static const game_assets_span spans[]={{.place=0x10,.length=4},{.place=0x20,.length=4}};
static unsigned asset_calls;
size_t game_assets_loaded_spans(game_assets_region region,const game_assets_span **out)
{
    assert(region==GAME_ASSETS_PROGRAM);
    *out=spans;
    return 2;
}
uint32_t game_assets_version(void){++asset_calls;return 0xf49704c7u;}
const uint8_t *assets_data_at(uint32_t addr){return addr==0x10?asset[0]:addr==0x20?asset[1]:NULL;}
void outside_work_ram(uint32_t a,uint32_t n){fprintf(stderr,"Invalid work RAM %08x+%u\n",a,n);abort();}
int console_wide_in_effect(void){return wide;}
void apply_screen_flip(void){assert(flip_screen);++flip_calls;}
enum { donor=0x28, live=0x51 };
static void machine(uint8_t n)
{
    memset(&ssriders_board,0,sizeof(ssriders_board));
    memset(reg,0,sizeof reg);
    ssriders_board.frame=n*1000u;
    ssriders_board.cycles=n*270336u;
    ssriders_board.k053245_buffer[1023]=0x8000u|n;
    ssriders_board.palette[0]=n;
    ssriders_board.tile_ram[3]=n+1u;
    ssriders_board.sprite_ram[10]=n+2u;
    ssriders_board.protection_ram[9]=n+3u;
    ssriders_board.char_rom_bank[3]=n+4u;
    ssriders_board.dim_v=n+5u;
    ssriders_board.sound_ram[2]=n+6u;
    ssriders_board.eeprom.data[62]=n+7u;
    ssriders_board.players[0]=n+8u;
    reg[0]=0x104A00u+n;
    reg[1]=0xDECA0000u|n;
    reg[22]=0x8000DE00u|n;
    flip_screen=n==live;
    for(unsigned i=0;i<BOSS_WIDE_WORDS;i++) wide_state[i]=wide_word(i,n);
    continues_closed=n;
    slots_credited=n;
    free_play=n==live;
    top_score=345u*n;
    difficulty_in_use=n/16u;
    difficulty_rank=n/7u;
    lives_per_credit=n/9u;
    demo_sounds=n&1u;
    power_on_sound_setting=n&1u;
    sound_queue_read=0x1044C0u+n;
    sound_queue_write=0x1044C0u+n+1u;
    RAM8(0x1044C0u)=n;
    RAM8(SSRIDERS_STACKS)=n;
    RAM8(SSRIDERS_SAVED_REGISTERS)=n;
    for(unsigned i=0;i<80;i++) RAM8(0x104400u+i)=n+i;
    for(unsigned i=system_inputs_ADDRESS;i<=p4_game_controls_last_ADDRESS;i++) RAM8(i)=n+i-system_inputs_ADDRESS;
    for(unsigned i=0;i<4;i++){
        struct player_record *p=PLAYER_RECORD(PLAYER_RECORD_ADDRESS(i));
        p->score=n*100u+i;p->lives=n/10u+i;p->next_extend=n*200u+i;
        p->extends=n/20u+i;p->continue_timer=n+i;
        RAM8(p1_lives_lost_ADDRESS+i)=n+i;
        RAM8(p1_character_ADDRESS+i)=i;
        RAM8(p1_credits_ADDRESS+i*2)=n+i;
    }
}
#ifdef SSRIDERS_BOSS_CAPTURE
int main(int argc,char **argv)
{
    assert(argc==2);
    const uint32_t tables[]={
        simon_greedwell_parts_difficulty_ADDRESS,hawkeye_hank_hatfield_parts_difficulty_ADDRESS,
        dark_horse_parts_difficulty_ADDRESS,smith_bros_parts_difficulty_ADDRESS,
        el_greco_parts_difficulty_ADDRESS,chief_scalpem_parts_difficulty_ADDRESS,
        paco_loco_parts_difficulty_ADDRESS,sir_richard_rose_parts_difficulty_ADDRESS};
    boss_checkpoint_assets_loaded();
    for(unsigned i=0;i<8;i++){
        char path[512];snprintf(path,sizeof path,"%s/%u.arena",argv[1],i);
        wide=(int)(i%4);
        machine(donor+i);
        boss_checkpoint_capture_to(path);boss_checkpoint_begin();
        assert(!boss_checkpoint_step(i,15,0,true));
        assert(!boss_checkpoint_write_capture());
        assert(!boss_checkpoint_step(i,15,48,true));
        boss_checkpoint_spawn(i,15,type_8_parts_difficulty_ADDRESS);
        assert(!boss_checkpoint_write_capture());
        boss_checkpoint_spawn(i,15,tables[i]);
        assert(boss_checkpoint_write_capture());
    }
    for(int w=1;w<4;w++){
        char path[512]; snprintf(path,sizeof path,"%s/w%d.arena",argv[1],w);
        machine(donor+(unsigned)w+0x20);wide=w;
        boss_checkpoint_capture_to(path);boss_checkpoint_begin();
        assert(!boss_checkpoint_step(0,15,48,true));
        boss_checkpoint_spawn(0,15,tables[0]);assert(boss_checkpoint_write_capture());
    }
    assert(asset_calls==1);
    puts("PASS: eleven synthetic SRW6 captures from actual capture build; only native expected tables confirm.");
    return 0;
}
#else
static void expect(unsigned n)
{
    assert(ssriders_board.frame==live*1000u && ssriders_board.cycles==live*270336u);
    assert(ssriders_board.k053245_buffer[1023]==(0x8000u|n));
    assert(ssriders_board.palette[0]==n && ssriders_board.tile_ram[3]==n+1u);
    assert(ssriders_board.sprite_ram[10]==n+2u && ssriders_board.protection_ram[9]==n+3u);
    assert(ssriders_board.char_rom_bank[3]==n+4u && ssriders_board.dim_v==n+5u);
    assert(ssriders_board.sound_ram[2]==live+6u && ssriders_board.eeprom.data[62]==live+7u);
    assert(ssriders_board.players[0]==live+8u);
    for(unsigned i=0;i<BOSS_WIDE_WORDS;i++) assert(wide_state[i]==wide_word(i,n));
    assert(reg[0]==0x104A00u+live && reg[1]==(0xDECA0000u|n) && reg[22]==(0x8000DE00u|n));
    assert(continues_closed==live && slots_credited==live && free_play);
    assert(top_score==345u*live && difficulty_in_use==live/16u && difficulty_rank==live/7u);
    assert(lives_per_credit==live/9u && demo_sounds==(live&1u) && power_on_sound_setting==(live&1u));
    assert(flip_screen && sound_queue_read==0x1044C0u+live && sound_queue_write==0x1044C0u+live+1u);
    assert(RAM8(0x1044C0u)==live && RAM8(SSRIDERS_STACKS)==live && RAM8(SSRIDERS_SAVED_REGISTERS)==live);
    for(unsigned i=0;i<80;i++) assert(RAM8(0x104400u+i)==live+i);
    for(unsigned i=system_inputs_ADDRESS;i<=p4_game_controls_last_ADDRESS;i++) assert(RAM8(i)==live+i-system_inputs_ADDRESS);
    for(unsigned i=0;i<4;i++){
        struct player_record *p=PLAYER_RECORD(PLAYER_RECORD_ADDRESS(i));
        assert(p->score==live*100u+i && p->lives==live/10u+i && p->next_extend==live*200u+i);
        assert(p->extends==live/20u+i && p->continue_timer==live+i);
        assert(RAM8(p1_lives_lost_ADDRESS+i)==live+i && RAM8(p1_credits_ADDRESS+i*2)==live+i);
        assert(RAM8(p1_character_ADDRESS+i)==i);
    }
}
int main(void)
{
    boss_checkpoint_assets_loaded();
#ifndef INVALID_GLOBAL_HEADER
    for(unsigned i=0;i<8;i++){
        machine(live);boss_checkpoint_begin();wide=(int)(i%4);
        const int pre=flip_calls, prew=wide_loads;
        const bool ok=i==0 || i>=5;
        assert(!boss_checkpoint_step(i,15,0,true));
        assert(boss_checkpoint_step(i,15,48,true)==ok);
        assert(flip_calls==pre+(ok?1:0) && wide_loads==prew+(ok?1:0));
        expect(ok?donor+i:live);
        assert(!boss_checkpoint_step(i,15,49,true));
    }
    assert(asset_calls==1);
    for(int w=0;w<4;w++){
        machine(live);boss_checkpoint_begin();wide=w;
        assert(boss_checkpoint_step(0,15,48,true));
        expect(w ? donor+(unsigned)w+0x20 : donor);
    }
    /* Stage 5 only has WIDE_16_9; reject another width, then accept when
       the effective width changes on the very next frame, same stage. */
    machine(live);boss_checkpoint_begin();wide=WIDE_OFF;
    const int before=wide_loads;
    assert(!boss_checkpoint_step(5,15,48,true)); expect(live);
    assert(wide_loads==before);
    wide=WIDE_16_9; assert(boss_checkpoint_step(5,15,49,true)); expect(donor+5);
    assert(wide_loads==before+1);
    wide=WIDE_OFF;
    for(unsigned i=0;i<6;i++){
        machine(live);boss_checkpoint_begin();
        if(i==0) RAM8(p1_character_ADDRESS+1)=2;
        if(i==1) second_loop=8;
        if(i==2) region_variant=1;
        if(i==3) console_settings.difficulty=1;
        assert(!boss_checkpoint_step(i==4?8:0, i==5?7:15,48,true));
        assert(ssriders_board.tile_ram[3]==live+1u);
        console_settings.difficulty=0;
    }
    /* Same layout/version but changed actual bytes in the second program span. */
    asset[1][3]^=1;boss_checkpoint_assets_loaded();
    machine(live);boss_checkpoint_begin();
    assert(asset_calls==2 && !boss_checkpoint_step(0,15,48,true));expect(live);
    puts("PASS: live machine and settings preserved, exact-WIDE restore and mismatch fallback, asset identity, invalid deflate/checksum/inner key and offset reject.");
#else
    machine(live);boss_checkpoint_begin();
    assert(!boss_checkpoint_step(0,15,48,true));expect(live);
    puts("PASS: malformed global index header rejected before state mutation.");
#endif
    return 0;
}
#endif
