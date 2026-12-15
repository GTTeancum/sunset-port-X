/**
 *    Name:        bounty.c
 *    Description: BOUNTY HUNT's modes of the console's own: FREE PLAY (the whole game, with as many continues as one
 *                 likes), BOSS RUSH (the wanted men one after another), BONUS STAGES (the two bonus rounds in a row) and
 *                 LONE RIDER (one player against what four would face)
 *    Version:     0.1.2
 *    Created:     10-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The model is simpsons-port's console/modes.c (MR. PLOW MODE; console/PLAN.md, guidelines 1, 10, 13, 14 and 16):
 *    the rider choice as ARCADE's, then the game with MODE_LIVES a credit and MODE_CONTINUES continues after each
 *    player's first (FREE PLAY: OPTIONS' lives and as many continues as STARTs; with the KONAMI CODE's LIVES INFINITE,
 *    lives that do not run out in every mode). A mode's game over and its end are the game's own (the end screen, the
 *    initials, the attract mode), and the page again at the mode's line. The pause's RESTART starts the mode again and
 *    QUIT GAME goes to the page.
 *
 *    FREE PLAY (their FREE PLAY): ARCADE's game from its first stage, with a continue at every START.
 *
 *    BOSS RUSH (their BOSS RUSH): the stage's WANTED poster is the card; then the stage is crossed to its boss under
 *    black and as fast as the machine goes ("BOSS RUSH, BOSS N OF 8" and the man's name): the riders walk right,
 *    shooting and jumping, their lives, lives lost and scores put back as they were once he is there, and the enemies
 *    take the hit that kills them (those boss_death_cleanup would take), so that the camera's stops let go as the game
 *    lets them. The camera is pushed on at the most a rider ever pushes it: a ledge (stage 1), the rope (3), the cliff
 *    path (6) and the raft (8) hold riders who only walk and jump. The boss is there when his parts are loaded, which
 *    is when the game sets his health by the players (set_boss_health_by_player_count). The bonus rounds at the ends
 *    of stages 2 and 5 are passed.
 *
 *    BONUS STAGES (their BONUS GAMES): the two bonus rounds in a row, each with the game's own results: the game starts
 *    at stage 2 under black and ends the stage as the KONAMI CODE's BONUS 1 does, then the same for stage 5 when the
 *    next poster begins, and the page when the second round's next poster does. The program clears the stage's number
 *    as a game starts and loads that stage some frames later, its poster first, so the number is put back every frame
 *    until the stage is on (as konami.c does).
 *
 *    LONE RIDER (their FRANK GRIMES LIFE): one player, the game counting four (player_count, which
 *    calculate_difficulty_rank sets each frame of a stage: every boss's health and moves go by it). The others' START
 *    and buttons go nowhere and their boxes are blank.
 */
#include "console_internal.h"
#include "boss_checkpoint.h"

#include <stdio.h>

#define STAGES              8
#define MODE_LIVES          5      /* (a mode's lives a credit and continues after the first: Mr. Plow's) */
#define MODE_CONTINUES      3
#define MOST_PLAYERS        4u     /* what LONE RIDER's one player faces */
#define SEATS_ALL           0x0Fu
#define SEAT_BIT(seat)      ((uint8_t)(1u << (seat)))

#define SCENE_RIDERS        2u     /* the attract mode's riders screen once loaded (riders.c), */
#define RIDERS_WAIT         1u     /* ... and its scene_step while it waits */
#define SCENE_POSTER        2u     /* game_scene: the stage's WANTED poster, */
#define SCENE_LOADING       3u     /* ... the stage loading, */
#define SCENE_STAGE_END     5u     /* ... a stage's end (stages 2 and 5: their bonus round), */
#define SCENE_ENDING        8u     /* ... and the ending */
#define STAGE_END_SEQUENCE  1u     /* scene_step of SCENE_STAGE_END: the stage's own end, */
#define STAGE_END_NEXT      2u     /* ... and on to the next stage */
#define ENDING_OVER         2u     /* scene_step of the ending's last: round again or the game's end */
#define ENDING_WAIT         3u
#define SECOND_LOOP         8u     /* second_loop's value on the second time round */

#define ENEMY_OBJECTS_END   (SPRITE_RAM + 0x1C80u)    /* the objects before the riders' */
#define OBJECT_BYTES        0x80u
#define COMBAT_HURTABLE     0x40u  /* in an object's combat byte: hits count */
#define COMBAT_HIT          0x01u  /* ... a hit waiting */
#define COMBAT_STAYS        0x20u  /* in its combat_detail: boss_death_cleanup leaves it */
#define HEALTH_NONE_TAKES   0xFFFFu

#define BONUS_ROUNDS        2
#define BONUS_SETTLE        30     /* frames of the stage before its bonus round is forced (konami.c's) */
#define COVER_MOST          1200   /* frames the black before a bonus round holds at most */
#define RUSH_MOST_FRAMES    12000u /* a stage crossed this long without its boss: the players' from there */
#define PRESS_FRAMES        2u     /* the crossing's riders: SHOOT 2 frames in every 8, */
#define SHOOT_EVERY         8u
#define JUMP_EVERY          64u    /* ... JUMP 2 in every 64 */
#define CROSSING_PUSH       (PUSH_SPEED_X_CEILING >> 8)    /* ... and push_speed as with a rider far ahead */

#define TILE_ROW_BYTES      0x80u  /* a row of the text's tile map, two bytes a cell */
#define BOX_BLANK_TILE      0x10u
#define BOX_CELLS           9u     /* a status box's two rows of PRESS START, */
#define BOX_FREE_AT         6u     /* ... and FREE in the row above: from this byte, */
#define BOX_FREE_CELLS      4u     /* ... this many cells */

#define CARD_COLOUR         0xF7E700u
#define CARD_HEADING_Y      64
#define CARD_NUMBER_Y       96
#define CARD_NAME_Y         120
#define LONE_Y              202    /* the rider choice's line under CHOOSE YOUR RIDER (riders.c's JOIN_Y) */

static const uint8_t bonus_stages[BONUS_ROUNDS] = { 1u, 4u };    /* stage_number of the rounds: stages 2 and 5 */

static bool stage_pending;          /* the game is not at its stage yet (BONUS STAGES) */
static int bonus_round, settle, covered;
static bool crossing;               /* BOSS RUSH: the stage crossed under black */
static int rush_stage;              /* ... the stage whose boss is on its way or fought */
static uint32_t rush_frames;
static bool ending_marked;          /* second_loop set for the ending's last step */

/* The seats' values as the crossing began (or the player came in) */
static uint8_t saved_seats;
static struct
{
	uint8_t lives, lives_lost, extends;
	uint32_t score, next_extend;
} saved[CONSOLE_PLAYERS];

static uint8_t seats_in(void)
{
	return (uint8_t)((players_playing | players_in_game | players_entering) & SEATS_ALL);
}

/* ---- the menu's side ---- */

void bounty_start(int hunt, int player)
{
	console.hunt = hunt;
	console.konami = false;
	riders_open(player);
}

void bounty_to_page(void)
{
	const int line = console.hunt - HUNT_FREE_PLAY;    /* (the page's lines are the modes' order) */

	console.hunt = HUNT_NONE;
	console_open_page(PAGE_BOUNTY);
	console.line = line;
}

static const char *bounty_stage_name(int stage)    /* 0-7: the stage's wanted man */
{
	static const uint8_t in_konami[STAGES] = { 0, 1, 3, 4, 5, 7, 8, 9 };    /* (its list has the bonus rounds too) */

	return konami_stage_name(in_konami[stage]);
}

/* ---- lives, continues and players ---- */

int bounty_lives(int options)
{
	return console.hunt == HUNT_NONE || console.hunt == HUNT_FREE_PLAY ? options : MODE_LIVES;
}

static bool lives_endless(void)
{
	return console_settings.konami_code && console.infinite_lives;
}

int bounty_continues(int options)
{
	if (console.hunt == HUNT_NONE)
		return options;
	if (console.hunt == HUNT_FREE_PLAY || lives_endless())
		return CONSOLE_CONTINUES_UNLIMITED;
	return MODE_CONTINUES;
}

bool bounty_may_join(int player)
{
	return console.hunt != HUNT_LONE_RIDER || player == console.chooser;
}

bool bounty_box_blank(int seat)
{
	return console.page == PAGE_GAME && console.hunt == HUNT_LONE_RIDER && console.seat[console.chooser] != seat;
}

void bounty_filter_inputs(uint8_t pressed[CONSOLE_PLAYERS], uint8_t fresh[CONSOLE_PLAYERS], uint8_t *starts)
{
	for (int player = 0; player < CONSOLE_PLAYERS; player++)
		if (!bounty_may_join(player))
		{
			pressed[player] = 0u;
			fresh[player] = 0u;
			*starts &= (uint8_t)~SEAT_BIT(player);
		}
}

/* (KONAMI CODE's LIVES INFINITE: a rider in the game is kept at the mode's lives, two at least, as konami.c does) */
static void keep_lives(void)
{
	const int lives = bounty_lives(console_settings.lives);
	const uint8_t kept = (uint8_t)(lives > 2 ? lives : 2);
	const uint8_t in = seats_in();

	for (int seat = 0; seat < CONSOLE_PLAYERS; seat++)
		if ((in & SEAT_BIT(seat)) && PLAYER_RECORD(PLAYER_RECORD_ADDRESS(seat))->lives < kept)
			PLAYER_RECORD(PLAYER_RECORD_ADDRESS(seat))->lives = kept;
}

/* ---- the game ---- */

void bounty_game_begins(void)
{
#if defined(SSRIDERS_BOSS_BANK) || defined(SSRIDERS_BOSS_CAPTURE)
	boss_checkpoint_begin();
#endif
	stage_pending = console.hunt == HUNT_BONUS_STAGES;
	bonus_round = 0;
	settle = 0;
	covered = 0;
	crossing = console.hunt == HUNT_BOSS_RUSH;
	rush_stage = 0;
	rush_frames = 0u;
	saved_seats = 0u;
	ending_marked = false;
}

static void put_stage(uint8_t stage)
{
	stage_number = stage;
	bounty_index = (uint8_t)((stage > 1u) + (stage > 4u));    /* (the bonus rounds before it, as the program counts) */
}

static void restore_crossing_stats(void)
{
	for (int seat = 0; seat < CONSOLE_PLAYERS; seat++)
		if (saved_seats & SEAT_BIT(seat))
		{
			const uint32_t record = PLAYER_RECORD_ADDRESS(seat);

			PLAYER_RECORD(record)->lives = saved[seat].lives;
			PLAYER_RECORD(record)->extends = saved[seat].extends;
			PLAYER_RECORD(record)->score = saved[seat].score;
			PLAYER_RECORD(record)->next_extend = saved[seat].next_extend;
			RAM8(p1_lives_lost_ADDRESS + (uint32_t)seat) = saved[seat].lives_lost;
		}
}

static void crossing_ends(void)
{
    restore_crossing_stats();
	saved_seats = 0u;
	crossing = false;
}

/* The hit that kills, on every object a boss's death would clear: each goes the game's own way */
static void enemies_off(void)
{
	for (uint32_t object = SPRITE_RAM; object < ENEMY_OBJECTS_END; object += OBJECT_BYTES)
		if (OBJECT(object)->flags != 0u && (OBJECT(object)->combat & COMBAT_HURTABLE) != 0u
			&& (OBJECT(object)->combat_detail & COMBAT_STAYS) == 0u && OBJECT(object)->health != HEALTH_NONE_TAKES)
		{
			OBJECT(object)->health = 1u;
			OBJECT(object)->combat |= COMBAT_HIT;
		}
}

static void crossing_frame(void)
{
	const uint8_t in = seats_in();

	for (int seat = 0; seat < CONSOLE_PLAYERS; seat++)
	{
		const uint32_t record = PLAYER_RECORD_ADDRESS(seat);
		uint8_t kept;

		if (!(in & SEAT_BIT(seat)))
			continue;
		if (!(saved_seats & SEAT_BIT(seat)))
		{
			saved[seat].lives = PLAYER_RECORD(record)->lives;
			saved[seat].extends = PLAYER_RECORD(record)->extends;
			saved[seat].score = PLAYER_RECORD(record)->score;
			saved[seat].next_extend = PLAYER_RECORD(record)->next_extend;
			saved[seat].lives_lost = RAM8(p1_lives_lost_ADDRESS + (uint32_t)seat);
			saved_seats |= SEAT_BIT(seat);
		}
		kept = saved[seat].lives > 2u ? saved[seat].lives : 2u;    /* (a death under black costs nothing) */
		if (PLAYER_RECORD(record)->lives < kept)
			PLAYER_RECORD(record)->lives = kept;
	}
	enemies_off();
	/* The camera pushed along the stage's path, whatever the riders do: a ledge, a rope or a raft holds them, and one
	   who only walks and jumps never passes. Its stops hold it still as ever (compute_scroll_speed) */
	push_speed_x = CROSSING_PUSH;
	push_speed_y = CROSSING_PUSH;
}

static void boss_rush_frame(void)
{
	/* (the next stage's poster: its crossing) */
	if (game_scene == SCENE_POSTER && stage_number == rush_stage + 1)
	{
		rush_stage = stage_number;
#if defined(SSRIDERS_BOSS_BANK) || defined(SSRIDERS_BOSS_CAPTURE)
		boss_checkpoint_begin();
#endif
		crossing = true;
		rush_frames = 0u;
		saved_seats = 0u;
	}
	/* (the bonus rounds passed) */
	if (game_scene == SCENE_STAGE_END && scene_step == STAGE_END_SEQUENCE
		&& (stage_number == bonus_stages[0] || stage_number == bonus_stages[1]))
		scene_step = STAGE_END_NEXT;
#if defined(SSRIDERS_BOSS_BANK) || defined(SSRIDERS_BOSS_CAPTURE)
    if (game_scene == SCENE_STAGE && scene_step == 0 && stage_number == rush_stage &&
        boss_checkpoint_step(stage_number, seats_in(), rush_frames, crossing))
        restore_crossing_stats(); /* Keep real stats, not temporary crossing lives. */
#endif
	if (!crossing || game_scene != SCENE_STAGE)
		return;
	if (++rush_frames >= RUSH_MOST_FRAMES)
		crossing_ends();
	else
		crossing_frame();
}

/* True when the game's frame is not to run: the second round is over and the game ends at the next */
static bool bonus_frame(void)
{
	if (!stage_pending && game_scene == SCENE_POSTER)    /* (the stage after the round) */
	{
		if (++bonus_round >= BONUS_ROUNDS)
		{
			bonus_round = BONUS_ROUNDS - 1;
			console_quit_game();
			return true;
		}
		stage_pending = true;
		settle = 0;
		covered = 0;
	}
	if (!stage_pending)
		return false;
	covered++;
	if (game_scene < SCENE_STAGE)
		put_stage(bonus_stages[bonus_round]);
	else if (game_scene == SCENE_STAGE && ++settle >= BONUS_SETTLE)
	{
		game_scene = SCENE_STAGE_END;    /* (as the bounty's tally leaves for it: finish_bounty_tally) */
		scene_step = 0u;
		scene_substep = 0u;
		scene_subsubstep = 0u;
		scene_minor_step = 0u;
		stage_pending = false;
	}
	return false;
}

/* A mode ends with its ending: the program's last step takes the second time round's way, to the end screen and the
   initials, instead of going round again */
static void ending_frame(void)
{
	if (game_scene != SCENE_ENDING)
		return;
	if (scene_step == ENDING_OVER && second_loop == 0u)
	{
		second_loop = SECOND_LOOP;
		if (power_on_shown == 0u)
			power_on_shown = 1u;
		ending_marked = true;
	}
	else if (scene_step == ENDING_WAIT && ending_marked)
	{
		second_loop = 0u;
		ending_marked = false;
	}
}

bool bounty_game_frame(void)
{
	if (console.hunt == HUNT_NONE)
		return false;
	if (lives_endless())
		keep_lives();
	if (console.hunt == HUNT_BONUS_STAGES)
		return bonus_frame();
	if (console.hunt == HUNT_BOSS_RUSH)
		boss_rush_frame();
	ending_frame();
	return false;
}

/* The crossing's riders: right all along, shooting, jumping now and then */
void bounty_controls(void)
{
	const uint8_t in = seats_in();
	uint8_t pressed = SSRIDERS_RIGHT;

	if (console.hunt != HUNT_BOSS_RUSH || !crossing || game_scene != SCENE_STAGE)
		return;
	if (rush_frames % SHOOT_EVERY < PRESS_FRAMES)
		pressed |= SSRIDERS_BUTTON1;
	if (rush_frames % JUMP_EVERY >= JUMP_EVERY - PRESS_FRAMES)
		pressed |= SSRIDERS_BUTTON2;
	for (int seat = 0; seat < CONSOLE_PLAYERS; seat++)
	{
		const int player = console_player_of(seat);

		if ((in & SEAT_BIT(seat)) && !(player >= 0 && console.change[player]))
			ssriders_board.players[seat] = (uint8_t)~pressed;
	}
}

/* ---- the picture ---- */

bool bounty_covering(void)
{
	if (console.hunt == HUNT_BONUS_STAGES)
		return console.page == PAGE_STARTING
			|| (console.page == PAGE_GAME && stage_pending && covered < COVER_MOST);
	return console.page == PAGE_GAME && console.hunt == HUNT_BOSS_RUSH && crossing
		&& (game_scene == SCENE_LOADING || game_scene == SCENE_STAGE);
}

void bounty_overlay(console_picture *picture)
{
	const int width = picture->left + SSRIDERS_VIDEO_WIDTH + picture->right;
	char text[24];

	if (console.page == PAGE_CHOICE && console.hunt == HUNT_LONE_RIDER && game_scene == SCENE_RIDERS
		&& scene_step == RIDERS_WAIT)
	{
		/* (over riders.c's PRESS START TO JOIN) */
		draw_fill(picture, -picture->left, LONE_Y - 2, width, 14, 0x000000u);
		draw_text_centred(picture, LONE_Y, 1, CARD_COLOUR, "LONE RIDER");
		return;
	}
	if (!bounty_covering())
		return;
	draw_fill(picture, -picture->left, 0, width, SSRIDERS_VIDEO_HEIGHT, 0x000000u);
	if (console.hunt == HUNT_BOSS_RUSH)
	{
		draw_text_centred(picture, CARD_HEADING_Y, 2, CARD_COLOUR, "BOSS RUSH");
		snprintf(text, sizeof(text), "BOSS %d OF %d", rush_stage + 1, STAGES);
		draw_text_centred(picture, CARD_NUMBER_Y, 1, INK_WHITE, text);
		draw_text_centred(picture, CARD_NAME_Y, 1, CARD_COLOUR, bounty_stage_name(rush_stage < STAGES ? rush_stage : 0));
	}
	else
	{
		draw_text_centred(picture, CARD_HEADING_Y, 2, CARD_COLOUR, "BONUS STAGES");
		/* (before the game begins, the round is still the last game's) */
		snprintf(text, sizeof(text), "%d OF %d", console.page == PAGE_GAME ? bonus_round + 1 : 1, BONUS_ROUNDS);
		draw_text_centred(picture, CARD_NUMBER_Y, 1, INK_WHITE, text);
		draw_text_centred(picture, CARD_NAME_Y, 1, CARD_COLOUR, "SHOOT ENEMIES");
	}
}

void bounty_describe(char *text, size_t size)
{
	static const char *const names[HUNT_KINDS] = { "none", "free play", "boss rush", "bonus stages", "lone rider" };

	snprintf(text, size, ", hunt %s, stage %u scene %u step %u, boss %d%s, round %d%s, player_count %u, lives a "
		"credit %u", names[console.hunt], (unsigned)stage_number, (unsigned)game_scene, (unsigned)scene_step,
		rush_stage, crossing ? " crossing" : "", bonus_round + 1, stage_pending ? " on its way" : "",
		(unsigned)player_count, (unsigned)lives_per_credit);
}

/* ---- the game's functions the console puts its own in place of (console/replaced.txt) ---- */

/* LONE RIDER: the game counts four players while the one plays */
uint32_t calculate_difficulty_rank(uint32_t score)
{
	const uint32_t result = original_calculate_difficulty_rank(score);

	if (console.page == PAGE_GAME && console.hunt == HUNT_LONE_RIDER && player_count < MOST_PLAYERS)
		player_count = MOST_PLAYERS;
	return result;
}

/* LONE RIDER: the others' boxes show their number and nothing else. The game draws FREE and PRESS START there each
   frame (over draw_join_now_text's words), so both are blanked after it */
void draw_player_status(uint32_t sprite_destination, uint32_t *p_input_flags, uint32_t *p_tile_flags,
	uint32_t *p_player_index, uint32_t *p_player_record)
{
	const int seat = (int)(*p_player_index & 3u);

	original_draw_player_status(sprite_destination, p_input_flags, p_tile_flags, p_player_index, p_player_record);
	if (!bounty_box_blank(seat))
		return;
	for (uint32_t cell = 0u; cell < BOX_CELLS; cell++)
	{
		write_tile_cell(BOX_BLANK_TILE, sprite_destination + cell * 2u);
		write_tile_cell(BOX_BLANK_TILE, sprite_destination + TILE_ROW_BYTES + cell * 2u);
	}
	for (uint32_t cell = 0u; cell < BOX_FREE_CELLS; cell++)
		write_tile_cell(BOX_BLANK_TILE, sprite_destination - TILE_ROW_BYTES + BOX_FREE_AT + cell * 2u);
}

/* BOSS RUSH: the game sets a boss's health as his parts are loaded, so the crossing is over (the objects of type 8,
   which are not a stage's wanted man, take theirs here too) */
void set_boss_health_by_player_count(uint32_t object, uint32_t table)
{
	original_set_boss_health_by_player_count(object, table);
#ifdef SSRIDERS_BOSS_CAPTURE
    if (console.page == PAGE_GAME && console.hunt == HUNT_BOSS_RUSH)
        boss_checkpoint_spawn(stage_number, seats_in(), table);
#endif
	if (console.page == PAGE_GAME && console.hunt == HUNT_BOSS_RUSH && crossing
		&& table != type_8_parts_difficulty_ADDRESS)
		crossing_ends();
}
