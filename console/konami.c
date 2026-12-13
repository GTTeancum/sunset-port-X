/**
 *    Name:        konami.c
 *    Description: the KONAMI CODE games (console/PLAN.md, guideline 9): a stage or a bonus round of choice, lives that
 *                 do not run out, riders no hit lands on, one shot kills, every seat the same rider
 *    Version:     0.1.1
 *    Created:     10-12-2026
 *    Modified:    12-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A game at a stage starts as the scenarios start one (tools/make_scenarios.py): the program clears the stage's
 *    number as a game starts and loads that stage some frames later, its poster first, so the number is put back every
 *    frame until the stage is on. A bonus round is the end of the second or the fifth stage (game_scene 5): the game
 *    starts at that stage behind a black screen and, as soon as the stage is on, the console ends it; the round runs
 *    and the next stage follows.
 *    This four player program gives each seat its rider (there is no screen to pick one), so SAME RIDER puts the
 *    chosen one's animations and scripts in every seat's record: each seat keeps its work RAM, its controls and the
 *    colour of its legs.
 */
#include "console_internal.h"

#include "game/data.h"

#include <string.h>

#define COIN_SOUND      0x01u    /* what the program plays for a coin (detect_new_coins) */
#define CODE_LENGTH     10
#define SCENE_STAGE_END 5u
#define STATE_GONE_OFF  4u       /* the state of a dynamite that has gone off, from this one on */
#define BLOCK           0x80u    /* an object's next block */
#define BONUS_SETTLE    30       /* frames of the stage before its bonus round is forced */
#define COVER_MOST      1200     /* frames the black screen holds at most */
#define COVER_NAME_Y    104
#define COVER_COLOUR    0xF7E700u
#define RIDER(seat)     (SPRITE_RAM + 0x1C80u + (uint32_t)(seat) * 0x300u)    /* a seat's object */
#define RECORD_LOOK     0x16u    /* in a seat's record (player_records): its animations and scripts, two longs */
#define LOOK_BYTES      8

static const struct
{
	const char *label, *name;
	uint8_t stage;    /* stage_number */
	bool bonus;
} stages[KONAMI_STAGES] =
{
	{ "1", "SIMON GREEDWELL", 0u, false },
	{ "2", "HAWKEYE HANK HATFIELD", 1u, false },
	{ "BONUS 1", "SHOOT ENEMIES", 1u, true },
	{ "3", "DARK HORSE", 2u, false },
	{ "4", "THE SMITH BROS", 3u, false },
	{ "5", "EL GRECO", 4u, false },
	{ "BONUS 2", "SHOOT ENEMIES", 4u, true },
	{ "6", "CHIEF SCALPEM", 5u, false },
	{ "7", "PACO LOCO", 6u, false },
	{ "8", "SIR RICHARD ROSE", 7u, false },
};

const char *konami_stage_label(int index)
{
	return stages[index].label;
}

const char *konami_stage_name(int index)
{
	return stages[index].name;
}

/* ---- the code ---- */

bool konami_code_entered(uint32_t actions)
{
	/* (each press as its action + 1: 0 is no press yet) */
	static const uint8_t code[CODE_LENGTH] = { ACTION_UP + 1, ACTION_UP + 1, ACTION_DOWN + 1, ACTION_DOWN + 1,
		ACTION_LEFT + 1, ACTION_RIGHT + 1, ACTION_LEFT + 1, ACTION_RIGHT + 1, ACTION_BACK + 1, ACTION_ACCEPT + 1 };
	static uint8_t last[CODE_LENGTH];
	uint8_t press = 0xFFu;    /* (two at once: no step of the code) */

	if (actions & ACTION_BIT(ACTION_ACCEPT))
		actions &= ~ACTION_BIT(ACTION_START);
	if (!actions)
		return false;
	for (int action = ACTION_UP; action <= ACTION_START; action++)
		if (actions == ACTION_BIT(action))
			press = (uint8_t)(action + 1);
	memmove(last, last + 1, CODE_LENGTH - 1);
	last[CODE_LENGTH - 1] = press;
	if (memcmp(last, code, CODE_LENGTH) != 0)
		return false;
	memset(last, 0, sizeof(last));
	return true;
}

void konami_unlock(void)
{
	if (!console_settings.konami_code)
	{
		console_settings.konami_code = true;
		console_settings.changed = true;    /* (ssriders.ini: the menu's line stays) */
	}
	enqueue_sound_byte(COIN_SOUND);
}

/* ---- the riders ---- */

/* The program's bytes at 'address' as the game reads them: its asset's loaded copy, or the ROM set's image */
static uint8_t *program_bytes(uint32_t address)
{
	if (ssriders_board.program_at)
		return (uint8_t *)ssriders_board.program_at(address);
	return &game_program[address];
}

/* Every seat drawn as 'rider' (0 Steve to 3 Cormano), or each as its own with -1 */
static void put_riders(int rider)
{
	static uint8_t own[CONSOLE_PLAYERS][LOOK_BYTES];
	static bool changed;

	if (rider < 0 && !changed)
		return;
	if (!changed)
		for (int seat = 0; seat < CONSOLE_PLAYERS; seat++)
			memcpy(own[seat], program_bytes(player_records[seat] + RECORD_LOOK), LOOK_BYTES);
	for (int seat = 0; seat < CONSOLE_PLAYERS; seat++)
		memcpy(program_bytes(player_records[seat] + RECORD_LOOK), own[rider < 0 ? seat : rider], LOOK_BYTES);
	changed = rider >= 0;
}

/* ---- the game ---- */

void konami_game_begins(void)
{
	put_riders(console.konami ? console.same_rider - 1 : -1);
	console.stage_pending = console.konami;
	console.settle = 0;
	console.covered = 0;
}

void konami_game_over(void)
{
	console.stage_pending = false;
	put_riders(-1);
}

static void take_to_stage(void)
{
	const uint8_t stage = stages[console.konami_stage].stage;

	if (game_scene < SCENE_STAGE)
	{
		stage_number = stage;
		/* (the bonus rounds before it, as the program counts them) */
		bounty_index = (uint8_t)((stage > 1u) + (stage > 4u));
		return;
	}
	if (stages[console.konami_stage].bonus && game_scene == SCENE_STAGE)
	{
		if (++console.settle < BONUS_SETTLE)
			return;
		game_scene = SCENE_STAGE_END;    /* (as the bounty's tally leaves for it: finish_bounty_tally) */
		scene_step = 0u;
		scene_substep = 0u;
		scene_subsubstep = 0u;
		scene_minor_step = 0u;
	}
	console.stage_pending = false;
}

/* LIVES INFINITE: a rider in the game is kept at the OPTIONS' lives, two at least, so none is the last */
static void keep_lives(void)
{
	const uint8_t kept = (uint8_t)(console_settings.lives > 2 ? console_settings.lives : 2);
	const uint8_t in = players_playing | players_in_game | players_entering;

	for (int seat = 0; seat < CONSOLE_PLAYERS; seat++)
		if ((in & (1u << seat)) && PLAYER_RECORD(PLAYER_RECORD_ADDRESS(seat))->lives < kept)
			PLAYER_RECORD(PLAYER_RECORD_ADDRESS(seat))->lives = kept;
}

void konami_game_frame(void)
{
	if (!console.konami)
		return;
	if (konami_covering())
		console.covered++;
	if (console.stage_pending)
		take_to_stage();
	if (console.infinite_lives)
		keep_lives();
}

static bool invincible(void)
{
	return console.page == PAGE_GAME && console.konami && console.invincible;
}

/* INVINCIBLE: the program's collision pass lets no hit land on a rider whose combat byte has no bit 7
   (apply_object_hits_to_players), and a hit its first objects set on him anyway (bit 0) is taken back */
void resolve_all_sprite_overlaps(void)
{
	const bool shielded = invincible();
	uint8_t hittable[CONSOLE_PLAYERS] = { 0 };

	if (shielded)
		for (int seat = 0; seat < CONSOLE_PLAYERS; seat++)
		{
			hittable[seat] = OBJECT(RIDER(seat))->combat & 0x80u;
			OBJECT(RIDER(seat))->combat &= 0x7Fu;
		}
	original_resolve_all_sprite_overlaps();
	if (shielded)
		for (int seat = 0; seat < CONSOLE_PLAYERS; seat++)
			OBJECT(RIDER(seat))->combat = (uint8_t)((OBJECT(RIDER(seat))->combat & 0x7Eu) | hittable[seat]);
}

/* INVINCIBLE too: a rider whose dynamite goes off in his hand is stopped where he is (status bit 15) for the blast to
   take him, and with no hit landing on him nothing moved him again (stages 3 and 8). One whose combat byte has no
   bit 7 lets go of it and plays on, the program's own way: so for that frame */
void update_player_state(uint32_t *p_scroll_position, uint32_t *p_player_flags, uint32_t *p_count, uint32_t *p_sprite_attributes, uint32_t *p_extra_data, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_player, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_sound_data, uint32_t *p_carry)
{
	const uint32_t rider = *p_player;
	const uint8_t combat = OBJECT(rider)->combat;
	const bool let_go = invincible() && (combat & 0x80u) && OBJECT(rider)->angle_offset
		&& OBJECT(OBJECT(rider + BLOCK)->source)->state >= STATE_GONE_OFF;

	if (let_go)
		OBJECT(rider)->combat = combat & 0x7Fu;
	original_update_player_state(p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3,
		p_player, p_source_data, p_source_data_2, p_sound_data, p_carry);
	if (let_go && OBJECT(rider)->combat == (combat & 0x7Fu))    /* (unless the game has given it another) */
		OBJECT(rider)->combat = combat;
}

/* ---- 1 SHOT KILL ---- */

/* The game takes health off an object in two routines only, 2 or more a hit (a boss's part by the players in the
   game), and retires it when it had no more than that: a hit waiting on one that can be hurt (65,535 cannot) finds
   it with 2, so that hit is its last. The others die at their first hit as they are */
static void last_shot(uint32_t entity)
{
	if (console.page == PAGE_GAME && console.konami && console.one_shot && (OBJECT(entity)->combat & 1u)
		&& OBJECT(entity)->health > 2u && OBJECT(entity)->health != 0xFFFFu)
		OBJECT(entity)->health = 2u;
}

void process_entity_hit(uint32_t entity)
{
	last_shot(entity);
	original_process_entity_hit(entity);
}

void update_wave_entity(uint32_t entity, uint32_t *p_timer_count, uint32_t *p_spawn_ready, uint32_t *p_spawn_index,
	uint32_t *p_sub_entity_flags)
{
	last_shot(entity);
	original_update_wave_entity(entity, p_timer_count, p_spawn_ready, p_spawn_index, p_sub_entity_flags);
}

/* ---- the black screen before a bonus round ---- */

bool konami_covering(void)
{
	return (console.page == PAGE_STARTING || console.page == PAGE_GAME) && console.konami && console.stage_pending
		&& stages[console.konami_stage].bonus && console.covered < COVER_MOST;
}

void konami_overlay(console_picture *picture)
{
	if (!konami_covering())
		return;
	draw_fill(picture, -picture->left, 0, picture->left + SSRIDERS_VIDEO_WIDTH + picture->right,
		SSRIDERS_VIDEO_HEIGHT, 0x000000u);
	draw_text_centred(picture, COVER_NAME_Y, 2, COVER_COLOUR, stages[console.konami_stage].label);
}
