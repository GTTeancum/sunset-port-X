# First-run Boss Rush arenas

A bank lets Most Wanted Edition run the normal wanted poster and native
boss intro without playing through the hidden level first. The same
`ssriders_console_game` code is shared by the desktop, headless and device
builds. It does not need a writable save folder, a prior Boss Rush run or
any platform-specific loader. The Arcade target is unchanged.

The optional bank is intentionally **not** checked in or required for the
ordinary source build. Create it privately from your own original four-player
EAC ROM set; a build without a bank is unchanged. The loader also falls back
to the original approach when a key or its data does not match. No ROMs,
generated bank, or snapshots should be committed or added to a source PR.

## Generate and use a bank

With a native CMake build, Python 3 and initialized submodules:

```sh
cmake -S . -B build/boss-capture -DSSRIDERS_BOSS_RUSH_CAPTURE=ON \
  -DSSRIDERS_REFERENCE_TOOLS=OFF -DSSRIDERS_BIN_DIR="$PWD/build/boss-capture/bin"
cmake --build build/boss-capture --target ssriders_boss_capture --parallel
python3 tools/boss_rush/matrix.py capture build/boss-capture/bin/ssriders_boss_capture \
  /path/to/ssriders.zip build/boss-captures
python3 tools/boss_rush/bank.py --root . pack build/boss-captures build/boss-rush.bank
cmake -S . -B build/boss-enabled -DSSRIDERS_BOSS_RUSH_BANK="$PWD/build/boss-rush.bank"
cmake --build build/boss-enabled --parallel
```

Use the same bank option in a device's normal CMake configuration. The build
validates the source fingerprint and all records before generating plain C
data for the shared game target. Do not set that option in any public build
that must not distribute captured data. Full generation covers the eight
bosses, 15 distinct rider lineups, eight difficulty ranks and four effective
widths (4:3, 16:9, 20:9 and 16:10). It can take time; `matrix.py --jobs`
controls native parallelism. Use a new empty capture folder.

For a developer smoke test, `matrix.py` can narrow the stage, seats, ranks and
widths. Such a bank requires `bank.py --test-partial` and
`-DSSRIDERS_BOSS_RUSH_TEST_PARTIAL=ON`; ordinary bank builds reject incomplete
coverage. To replay captures, enable `SSRIDERS_BOSS_RUSH_CAPTURE` in the
bank-enabled native build and run `matrix.py replay` with its fixture and the
same inputs and switches. It verifies that each native boss spawns with the
same initial HP. The capture-only driver and its scripted tests are never
linked into the game executable. For Richard's private capture, the fixture
drives the Gatling gate with standard controls in 4:3, then selects the
requested width well before Richard's native arena entry. The production
replay never changes the player's display mode.

`sh tests/boss_rush/run.sh .` runs the no-ROM C and Python wire-format
regression on a POSIX development host.

## Compatibility

The key includes loaded program-data identity, stage, loop, active seats and
riders, difficulty, region and effective width. The wire format records only
selected board and WIDE geometry state with explicit little-endian fields.
It does not serialize structures with host padding, host pointers, sound
state or clock counters. A restore retains the current run's scores, lives,
credits, controls, EEPROM, and audio state. The generator captures just
before the native spawn confirmed by the original boss initializer. The
build fingerprint covers the shared game, console, and machine sources;
regenerate the bank after those change. The base game currently uses
little-endian emulated memory on its supported targets.
