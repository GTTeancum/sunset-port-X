#define _POSIX_C_SOURCE 200809L
#include "boss_checkpoint.h"
#include "console_internal.h"
#include "game/assets.h"
#include "game/support.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

ssriders_machine ssriders_board;
console_settings_t console_settings;
static uint32_t contexts[23];
uint32_t *const game_context[] = {&contexts[0],&contexts[1],&contexts[2],&contexts[3],&contexts[4],&contexts[5],&contexts[6],&contexts[7],&contexts[8],&contexts[9],&contexts[10],&contexts[11],&contexts[12],&contexts[13],&contexts[14],&contexts[15],&contexts[16],&contexts[17],&contexts[18],&contexts[19],&contexts[20],&contexts[21],&contexts[22]};
const size_t game_context_count = 23;
static uint32_t version=0xf49704c7u, version_calls;
uint32_t game_assets_version(void){++version_calls; return version;}
void outside_work_ram(uint32_t address,uint32_t size){fprintf(stderr,"outside work RAM: %x (+%u)\n",address,size);abort();}
static const uint32_t bosses[]={simon_greedwell_parts_difficulty_ADDRESS,hawkeye_hank_hatfield_parts_difficulty_ADDRESS,dark_horse_parts_difficulty_ADDRESS,smith_bros_parts_difficulty_ADDRESS,el_greco_parts_difficulty_ADDRESS,chief_scalpem_parts_difficulty_ADDRESS,paco_loco_parts_difficulty_ADDRESS,sir_richard_rose_parts_difficulty_ADDRESS};

static unsigned flip_applies;
static uint8_t flip_applied_value;
void apply_screen_flip(void) { ++flip_applies; flip_applied_value=flip_screen; }

static char root[48];
static void fixture(char path[120],unsigned stage)
{
    snprintf(path,120,"%sssr-br34575253-%u-f-03020100-1-0-0.dat",root,stage+1);
}
static void fresh(unsigned char v){
    memset(&ssriders_board,0,sizeof ssriders_board);
    memset(contexts,0,sizeof contexts);
    ssriders_board.tile_ram[12]=v;
    ssriders_board.palette[234]=v+1;
    ssriders_board.sprite_ram[19]=v+2;
    ssriders_board.protection_ram[5]=v+3;
    ssriders_board.eeprom.data[13]=v+4;
    ssriders_board.sound_ram[7]=v+5;
    ssriders_board.players[0]=v+6;
    ssriders_board.frame=v*31u;
    ssriders_board.cycles=v*270336u;
    for (unsigned j=0;j<80;j++) RAM8(0x104400u+j)=v+j;
    for (unsigned j=system_inputs_ADDRESS;j<=p4_game_controls_last_ADDRESS;j++)
        RAM8(j)=v+j-system_inputs_ADDRESS;
    lives_per_credit=1+v%5;
    demo_sounds=(v==42);
    power_on_sound_setting=(v==42);
    flip_screen=(v==42);
    sound_queue_write=0x1044c0u+v;
    sound_queue_read=0x1044c0u+v-1;
    RAM8(0x1044c0u)=v+7;
    RAM8(SSRIDERS_STACKS)=v+8;
    top_score=1000*v;
    free_play=v;
    slots_credited=v^0xff;
    continues_closed=v>>1;
    random_state=v*272u;
    difficulty_in_use=v >> 3;
    for(unsigned p=0;p<4;p++){
        struct player_record *c=PLAYER_RECORD(PLAYER_RECORD_ADDRESS(p));
        c->lives=v%7+p; c->score=v*100+p; c->extends=v+p;
        c->continue_timer=v+p; c->next_extend=1000*v+p;
        RAM8(p1_lives_lost_ADDRESS+p)=v%6+p;
        RAM8(p1_character_ADDRESS+p)=p;
        RAM8(p1_credits_ADDRESS+p*2)=v+p;
    }
    contexts[0]=0x104a00u+v;
    contexts[1]=0xa0000u+v;
}
static void expect_fixture(unsigned char geometry, unsigned char live)
{
    assert(ssriders_board.tile_ram[12]==geometry);
    assert(ssriders_board.palette[234]==geometry+1);
    assert(ssriders_board.sprite_ram[19]==geometry+2);
    assert(ssriders_board.protection_ram[5]==geometry+3);
    assert(contexts[1]==0xa0000u+geometry && contexts[0]==0x104a00u+live);
    assert(ssriders_board.eeprom.data[13]==live+4 && ssriders_board.sound_ram[7]==live+5 && ssriders_board.players[0]==live+6);
    assert(ssriders_board.frame==live*31u && ssriders_board.cycles==live*270336u);
    assert(sound_queue_write==0x1044c0u+live && sound_queue_read==0x1044c0u+live-1);
    assert(RAM8(0x1044c0u)==live+7 && RAM8(SSRIDERS_STACKS)==live+8);
    assert(top_score==1000*live && free_play==live && slots_credited==(live^0xff));
    assert(continues_closed==(live>>1) && random_state==live*272u && difficulty_in_use==(live>>3));
    assert(lives_per_credit==1+live%5 && demo_sounds==(live==42) && power_on_sound_setting==(live==42));
    assert(flip_screen==(live==42));
    for (unsigned j=0;j<80;j++) assert(RAM8(0x104400u+j)==live+j);
    for (unsigned j=system_inputs_ADDRESS;j<=p4_game_controls_last_ADDRESS;j++)
        assert(RAM8(j)==live+j-system_inputs_ADDRESS);
    for(unsigned p=0;p<4;p++){
        struct player_record *c=PLAYER_RECORD(PLAYER_RECORD_ADDRESS(p));
        assert(c->lives==live%7+p && c->score==live*100+p && c->extends==live+p);
        assert(c->continue_timer==live+p && c->next_extend==1000*live+p);
        assert(RAM8(p1_lives_lost_ADDRESS+p)==live%6+p);
        assert(RAM8(p1_character_ADDRESS+p)==p && RAM8(p1_credits_ADDRESS+p*2)==live+p);
    }
}

static void capture_fixture(unsigned stage,unsigned char sentinel)
{
    boss_checkpoint_begin();fresh(sentinel);
    assert(!boss_checkpoint_step(stage,15,48,true));
    boss_checkpoint_spawn(stage,15,bosses[stage]);
    boss_checkpoint_flush();
}

static void reject_mismatched_stock(unsigned char live)
{
    for(unsigned i=0;i<6;i++){
        boss_checkpoint_begin();fresh(live);
        unsigned seats=15;bool crossing=true;
        if(i==0) RAM8(p1_character_ADDRESS)=2;
        if(i==1) seats=7;
        if(i==2) region_variant=2;
        if(i==3) second_loop=8;
        if(i==4) console_settings.difficulty=1;
        if(i==5) crossing=false;
        const unsigned flips_before=flip_applies;
        assert(!boss_checkpoint_step(0,seats,48,crossing));
        assert(ssriders_board.tile_ram[12]==live && contexts[1]==0xa0000u+live && flip_applies==flips_before);
        console_settings.difficulty=0;
    }
}

static int stock_regression(void)
{
    char path[120];
    const unsigned char live=42, stock=20, disk=35;
    for(unsigned stage=0;stage<8;stage++){
        boss_checkpoint_begin();fresh(live);
        fixture(path,stage); assert(access(path,F_OK)!=0);
        const unsigned flips_before=flip_applies;
        bool ok=boss_checkpoint_step(stage,15,48,true);
        /* Middle records exercise invalid deflate, bad checksum, bad bounds
           and header/index key disagreement; healthy extremes still work. */
        assert(ok==(stage==0 || stage>=5));
        assert(!boss_checkpoint_step(stage,15,47,true));
        expect_fixture(ok ? stock : live,live);
        assert(flip_applies==flips_before+ok);
        if(ok)assert(flip_applied_value==1);
        boss_checkpoint_spawn(stage,15,bosses[stage]);
        boss_checkpoint_flush(); assert((access(path,F_OK)!=0)==ok);
    }
    reject_mismatched_stock(live);
    /* Stage 1 now has a locally generated fallback. Give it an unmistakably
       different arena from both the rejected stock and current live board. */
    fixture(path,1);assert(remove(path)==0);
    capture_fixture(1,disk);
    boss_checkpoint_begin();fresh(live);
    assert(boss_checkpoint_step(1,15,48,true));
    expect_fixture(disk,live);
    /* Even an existing learned cache cannot override valid baked data. */
    fixture(path,1);
    char valid[120]; fixture(valid,0);
    FILE *in=fopen(path,"rb"),*out=fopen(valid,"wb");
    assert(in && out);
    unsigned char payload[63796];
    assert(fread(payload,1,sizeof(payload),in)==sizeof(payload) && fclose(in)==0);
    /* Same stage/key and valid checksum, distinguish by geometry. */
    payload[12]=0;payload[13]=0;payload[14]=0;payload[15]=0;
    uint32_t h=2166136261u;
    for(size_t i=0;i<sizeof(payload);i++) if(i<36 || i>=40) h=(h^payload[i])*16777619u;
    for(unsigned i=0;i<4;i++)payload[36+i]=(uint8_t)(h>>(8*i));
    assert(fwrite(payload,1,sizeof(payload),out)==sizeof(payload) && fclose(out)==0);
    boss_checkpoint_begin();fresh(live);
    assert(boss_checkpoint_step(0,15,48,true)); expect_fixture(stock,live);

    version++;boss_checkpoint_open(root);boss_checkpoint_begin();fresh(live);
    assert(!boss_checkpoint_step(0,15,48,true)); expect_fixture(live,live);
    version--;snprintf(path,120,"%sssriders-boss-warp-off.flag",root);
    FILE *flag=fopen(path,"wb");assert(flag && fclose(flag)==0);
    boss_checkpoint_open(root);boss_checkpoint_begin();fresh(live);
    assert(!boss_checkpoint_step(0,15,48,true)); expect_fixture(live,live);
    puts("PASS: baked bank on empty storage; validated/rejected all eight entries; learned fallback and precedence; live leaderboard, input/settings and flip hook; opt-out.");
    return 0;
}

int main(int argc,char **argv)
{
    assert((argc==2 || argc==3) && strlen(argv[1])+1<sizeof(root)); snprintf(root,sizeof root,"%s/",argv[1]);
    const unsigned char learned=20, live=42;
    boss_checkpoint_open(root); assert(version_calls==1);
    if(argc==3 && !strcmp(argv[2],"emit")){
        for(unsigned stage=0;stage<8;stage++)capture_fixture(stage,learned);
        return 0;
    }
    if(argc==3 && !strcmp(argv[2],"stock"))return stock_regression();
    char path[120];
    for(unsigned stage=0;stage<8;stage++){
        fixture(path,stage); unsigned settle=stage==3?1:48;
        boss_checkpoint_begin();fresh(learned);
        assert(!boss_checkpoint_step(stage,15,settle-1,true));
        assert(!boss_checkpoint_step(stage,15,settle,true));
        boss_checkpoint_spawn(stage,15,type_8_parts_difficulty_ADDRESS);
        boss_checkpoint_flush(); assert(access(path,F_OK)!=0);
        boss_checkpoint_spawn(stage,15,bosses[stage]);
        boss_checkpoint_flush(); assert(access(path,F_OK)==0);
        struct stat s; assert(!stat(path,&s) && s.st_size>60000 && s.st_size<70000);

        boss_checkpoint_begin();fresh(live);
        assert(!boss_checkpoint_step(stage,15,settle-1,true));
        assert(boss_checkpoint_step(stage,15,settle,true));
        assert(!boss_checkpoint_step(stage,15,settle+1,true));
        expect_fixture(learned,live);
        assert(flip_applied_value==1 && flip_applies==stage+1);
        boss_checkpoint_spawn(stage,15,bosses[stage]);boss_checkpoint_flush();
    }
    assert(version_calls==1);
    fixture(path,0);
    for(unsigned i=0;i<6;i++){
        boss_checkpoint_begin();fresh(live);
        unsigned seats=15;bool crossing=true;
        if(i==0) RAM8(p1_character_ADDRESS)=2;
        if(i==1) seats=7;
        if(i==2) region_variant=2;
        if(i==3) second_loop=8;
        if(i==4) console_settings.difficulty=1;
        if(i==5) crossing=false;
        assert(!boss_checkpoint_step(0,seats,48,crossing));
        assert(ssriders_board.tile_ram[12]==live);
        console_settings.difficulty=0;
    }
    FILE *f=fopen(path,"r+b"); assert(f); assert(!fseek(f,333,SEEK_SET)); assert(fputc(173,f)!=EOF); assert(!fclose(f));
    boss_checkpoint_begin();fresh(live);
    assert(!boss_checkpoint_step(0,15,48,true));
    assert(ssriders_board.tile_ram[12]==live);
    fixture(path,1); f=fopen(path,"ab"); assert(f); assert(fputc(0,f)!=EOF); assert(!fclose(f));
    boss_checkpoint_begin();fresh(live); assert(!boss_checkpoint_step(1,15,48,true));
    fixture(path,2); f=fopen(path,"wb"); assert(f); assert(fputc(0,f)!=EOF); assert(!fclose(f));
    boss_checkpoint_begin();fresh(live); assert(!boss_checkpoint_step(2,15,48,true));
    version++;boss_checkpoint_open(root);boss_checkpoint_begin();fresh(live);
    assert(!boss_checkpoint_step(3,15,48,true));
    version--; snprintf(path,120,"%sssriders-boss-warp-off.flag",root);
    f=fopen(path,"wb"); assert(f); assert(!fclose(f));
    boss_checkpoint_open(root);boss_checkpoint_begin();fresh(live);
    assert(!boss_checkpoint_step(3,15,48,true));
    puts("PASS: all eight boss keys; qualification/settle checks; cold writes/warm restore; preserved live stats, cabinet, audio RAM and timing; mismatches, corruption, trailing/truncated input and opt-out.");
    return 0;
}
