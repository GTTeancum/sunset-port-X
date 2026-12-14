# The console build: what it adds, and in what order

Two executables from the same C (ports/PLAN.md):

- **Sunset Riders Arcade**: the arcade game as it is.
- **Sunset Riders: Most Wanted Edition**: the arcade game made for playing at home (Sebas, 10-12-2026: "vamos con
  el most wanted", of the three proposed: Most Wanted, after the WANTED poster before each stage; Bury Me With My
  Money, the first boss's line; Cormano, the icon).

The console build: `console/replaced.txt` read by the decompiler beside `runtime/sound_replaced.txt`,
`CONSOLE_ORIGINAL(name)` (already in `runtime/include/game/support.h`), `ssriders_console` and
`ssriders_console_headless`. The model for what it offers is simpsons-port's console/ (The Simpsons Mr. Plow
Edition, 1.0.5) and its players' reports; for the shell under it, tmnt-port's.

## The guidelines (proposed 10-12-2026, from The Simpsons': Sebas confirms, changes or drops each)

### What every console version has

1. **The names and the menu**: ARCADE, BOUNTY HUNT (MR. PLOW MODE's: FREE PLAY, BOSS RUSH, BONUS STAGES, LONE
   RIDER; the names proposed), MULTIPLAYER, OPTIONS, EXIT; KONAMI CODE once the code is entered; the version under
   the menu.
2. **No coins**: PRESS START, and START brings a player in at any time, up to four.
3. **Who plays whom**: each player picks a rider on the game's own pictures, one each (Steve, Billy, Bob, Cormano);
   to read in the C first how the four players' set gives each slot its rider. After a continue, or for a new
   player, START picks again.
4. **The pause**: CONTINUE, RESTART, QUIT GAME (SAVE STATE and LOAD STATE with 17). Only START pauses, with each
   player's own controls and the touch screen; in the scenes START skips instead.
5. **OPTIONS**: CONTROLS (four players: UP, DOWN, LEFT, RIGHT, SHOOT, JUMP, START, DEFAULTS), DIFFICULTY, LIVES,
   CONTINUES (0 to 9 or UNLIMITED), VIDEO (WINDOW, FULL SCREEN, PIXELS sharp, smooth, bilinear or CRT, INTEGER
   SCALE, WIDE, VSYNC on, FPS, SCREEN), SOUND (DEMO SOUND, VOLUME, MONO or STEREO), in `ssriders.ini` with each
   setting explained; the enums grow only at their end.
6. **The presentation** (Sebas, 10-12-2026): the game's Konami logo with stage 1's stampede running across it ("quiero
   que el logo de konami le pasen las vacas del nivel 1"), then Sebas's own splash, ChevimanPorts ("y quiero que
   agreguemos un splash mio", "dps del logo de konami, le agregamos eso"; `local/chevimanports_logo.png`, 1536 x
   1024, from `ChevimanPorts_pixel_logo.svg`), drawn down to the game's picture. Left alone, the cabinet's attract
   mode follows; any button opens the menu.
7. **The menu's screen**: one of the game's own pictures behind the menu (to choose with Sebas: the title, a
   stage's scenery, a WANTED poster).
8. **WIDE** (AUTO, 16:10, 16:9, 20:9): the cabinet shows 288 columns, so the sides are wider than The Simpsons'
   (about 35, 55 and 105 columns a side at 224 lines); the stages drawn past them from the stage's own map, the
   spawns waiting past the wider edges, the cabinet's limits by name (ports/PLAN.md A1), the players' boxes in
   the middle, and a scene shown as the cabinet's picture 4:3 with black sides.
9. **The Konami code on the menu**: a stage select, infinite lives, two or more players with the same rider; and
   what the game keeps unused (`symbols.txt`: a hidden colour editor and a sprite editor), if Sebas wants them.
10. **Lives and continues in our own modes**.
11. **MULTIPLAYER over the LAN**, four devices, in lockstep from a board reset with the host's settings
    (arcade-lan, `lan/`), as The Simpsons. MULTIPLAYER > CONTINUES (14-12-2026, Sebas: "fijate, que en tmnt o en
    los simpsons lo pusimos en multiplayer"): OPTIONS' CONTINUES or FREE PLAY, the host's, sent with its START (as
    simpsons-port's MULTIPLAYER > CREDITS); LAN_GAME_VERSION 3.

### What this game could add (to weigh)

12. **The high scores kept** between sessions: at the end (ports/PLAN.md). Until then as the arcade, which keeps
    none.
13. **BOSS RUSH**: the wanted men one after another, each stage crossed to its boss out of sight, the bounty screen
    as its card.
14. **BONUS STAGES**: the game's bonus stage (its hits, 50 a perfect) in a row, for one to four players, with their
    results.
15. **STEREO**: the YM2151's two outputs where the music pans them (the same sound board as The Simpsons').
16. **LONE RIDER** (FRANK GRIMES LIFE's): one player, the whole game, against what four would face.
17. **Save states** from the pause: to design first. The program runs in tasks (`runtime/src/tasks.c`), each with a
    C stack of its own, and tmnt-port, the same, has none: a state has to carry the tasks' stacks, or be taken only
    where no task is half run.

### From the other ports' players, from the start

- The scenes skipped by START; one START skips a whole story; nothing pauses in a scene.
- The menu left alone half a minute plays the attract mode; any button brings it back.
- CONTROLS on every device (the Switch's buttons by their letters), a game controller before a TV's remote.
- VSYNC on by default, the game at its own pace; no frames left out (Sebas on tmnt-port: "nada de frameskip").

### Later (simpsons-port's players' requests, after 1.0)

RUN-AHEAD, the players' boxes at the screen's edges in WIDE, a window across two screens, WIDE 32:9, the scaling
filters on the GPU.

## The order (proposed)

The build first, then 1, 2, 3, 4, 5 and 7, then 6, 8, 9 and 10, 11, then the additions Sebas keeps from 12 to 17.

## What was done

- 10-12-2026: the plan, from simpsons-port's console/ and its release notes.
