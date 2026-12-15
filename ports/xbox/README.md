# Sunset Riders: Most Wanted Edition on Original Xbox

This is GTTeancum's independently maintained Xbox fork of [Sunset Riders by
Sebastian Toyos / ChevimanPorts](https://github.com/cheviman/sunset-port).
The upstream source, credits and licenses are retained. This Xbox work is
not endorsed or maintained by the upstream author.

## Developer handoff

Start from this repository’s `xbox-port` branch. The default `main` branch is the upstream base; it does not build the original Xbox executable. The Xbox code baseline is [`7f05974`](https://github.com/GTTeancum/sunset-port-X/commit/7f059745cadd38547df7fac1732b67cf980114e4). Keep Xbox changes in this fork.

### Dashboard icon and title

The executable is named **Sunset Riders** on the dashboard, with its existing title ID.
To build it with an icon, install Python 3 and Pillow 11.2+ and use a local PNG
that you have permission to use (art is not bundled in this repository):

```sh
make -f Makefile.xbox dashboard-xbe XBOX_DASHBOARD_ICON=/path/to/local-icon.png \
  XBOX_BOSS_CHECKPOINT_DIR=/path/to/checkpoints
```

This writes `build/xbox-dashboard/default.xbe` from the clean executable in
`build/xbox/`. It embeds title and save art without changing the certificate
or executable sections. Verify it on hardware: highlight before launch, launch,
exit and re-highlight. The earlier dashboard crash happened on highlight, not
during the in-game reset.

### Baseline and next tests

1. Build using the pinned nxdk instructions below. Keep the `tools/core` submodule at the repository revision.
2. Smoke-test with xemu set to 64 MiB and your own test firmware and EAC ROM set. Boot from a clean game folder once to exercise asset creation. Run a second launch with the cache intact. Check title/menu controls, a Stage 1 fight, pause/resume, and the same-controller reset chord. Never commit or share firmware, ROMs, or generated game data.
3. On a stock-memory Xbox, verify dashboard behavior, cold/warm load, frame pacing in busy scenes, and audio without dropouts. The xemu speed in the earlier baseline is not a stock-console benchmark.
4. Four-player couch play needs independent physical-controller verification: join with all four pads, exercise simultaneous controls, then test pause, continue and a stage change. System Link is not implemented for Xbox in this baseline; the upstream desktop LAN path is reference code, not a verified Xbox backend. GPU acceleration, hardware four-player verification, and System Link are continuation work, not features this handoff claims are complete.

**Where to work:** `ports/xbox/main.c` contains Xbox input, presentation, audio delivery and first-run setup; `Makefile.xbox` selects the Xbox build; `console/` and `runtime/` contain the shared game/frontend. Fix shared systems, not individual scenes or characters. Use the hardware and emulator results separately.

## Build

Install the [nxdk prerequisites](https://github.com/XboxDev/nxdk) (including
Clang and LLD; Clang/LLD 19 was used for this test build). From the repository
root, set up the dependencies and build:

```sh
git submodule update --init tools/core
# Set this to a separate nxdk checkout, not a directory inside this fork.
export NXDK_DIR=/absolute/path/to/nxdk
git -C "$NXDK_DIR" checkout 848bc0e9b4cfbc07905b95acd63d7a08f82f89dc
git -C "$NXDK_DIR" submodule update --init --recursive
export PATH="$NXDK_DIR/bin:$PATH"
make -f Makefile.xbox XBOX_BOSS_CHECKPOINT_DIR=/path/to/checkpoints -j4
```

For the checkpoint-enabled release, supply the private bank described below.
For a compile-only build without ROM-derived input, set
`XBOX_BOSS_LOCAL_ONLY=1`. Use a separate checkout for host builds if
switching toolchains, to keep local build outputs separate.

## Install and play

Put `build/xbox/default.xbe`, `console/art/chevimanports.bmp` and your own
original four-player EAC `ssriders.zip` together in your Xbox game folder.
The game prepares its asset cache on first run; existing Xbox test installs
can keep their ROM zip and cache and replace only the XBE. No ROM, cache,
firmware or disk image is supplied by this fork.

- **Menus:** D-pad / left stick, A or X to select, B to go back, Start also selects.
- **Play:** X shoots, A jumps. Start joins or pauses; Back pauses in free play.
  Original Xbox local joins are supported. LAN is disabled.
- **Reset:** LT + RT + Back + Black on the same pad returns to the dashboard.
  The combo and firmware launch sequence follow
  [Perfect Dark X](https://github.com/GTTeancum/Perfect-Dark-X/blob/46aa1ed530008060a0ee6a0b90d47590b5f400ed/port/src/input.c).
- **Video:** Fixed 4:3, 480-line output. Back + Y toggles the diagnostics overlay.
  Q shows the recent range of queued stereo frames; R counts buffer recoveries.

## Current validation

The latest standalone Xbox build ran Arcade gameplay at about 59 FPS in xemu
with no repeated audio buffer resets in the sampled run. A/B menu navigation,
pause and dashboard reset were tested. Physical Xbox audio quality and reset
are still awaiting confirmation. No claim of widescreen or all modes tested.

To run the PCM stream check on a host (no ROM needed):

```sh
cc -O2 -Wall -Wextra -fsanitize=undefined ports/xbox/pcm-bridge-test.c -o /tmp/sunset-pcm-test
/tmp/sunset-pcm-test
```

## Boss Rush quick start

The Xbox release XBE includes compressed, verified checkpoints for all eight
bosses, every distinct rider lineup, and each of the eight difficulties in
the supported four-player EAC set (960 exact matches). The wanted poster and
boss intro still play; even on a fresh install the game skips the hidden
stage traversal. It loads just the matching checkpoint and keeps the current
run’s scores, lives, credits, controls, leaderboard, and audio settings.

The first-loop EAC bank is built from a privately supplied original ROM set.
No ROM, extracted assets, or captured arena data are tracked in this branch.
From a Linux build checkout with `tools/core` initialized, generate and
verify the bank in a new empty directory, then pass that directory to nxdk:

```sh
bash ports/xbox/boss_checkpoint_tools/generate.sh /path/to/ssriders.zip /path/to/checkpoints
make -f Makefile.xbox XBOX_BOSS_CHECKPOINT_DIR=/path/to/checkpoints -j4
```

Use the same variable when making `dashboard-xbe`. A release build fails
instead of accepting a partial bank. For development only,
`XBOX_BOSS_ALLOW_PARTIAL=1` permits an incomplete bank, or
`XBOX_BOSS_LOCAL_ONLY=1` builds the old learning-only behavior with no
private capture files. The separate no-ROM loader regression is
`sh tests/xbox/boss_checkpoint/run.sh .`.

A missing or incompatible key falls back to the local cache, and then to
the normal stage traversal if that cache is absent or invalid. An otherwise
uncovered Richard Rose approach may require taking control at the Gatling
gate. A completed native boss entry can then be learned locally. Delete an
invalid `E:\ssr-br*.dat` cache to relearn that entry; add
`E:\ssriders-boss-warp-off.flag` before launch to disable both quick-load
and learning. These checkpoints are not interchangeable game saves.
