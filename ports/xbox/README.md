# Sunset Riders: Most Wanted Edition on Original Xbox

This is GTTeancum's independently maintained Xbox fork of [Sunset Riders by
Sebastian Toyos / ChevimanPorts](https://github.com/cheviman/sunset-port).
The upstream source, credits and licenses are retained. This Xbox work is
not endorsed or maintained by the upstream author.

## Source branches

| Branch | What it contains |
| --- | --- |
| [`xbox-port`](https://github.com/GTTeancum/sunset-port-X/tree/xbox-port) | Current Xbox source for Debug and Release Candidate: pause, System Link, dual video modes, performance changes, and first-run Boss Rush support. |
| [`xbox-boss-rush-checkpoints`](https://github.com/GTTeancum/sunset-port-X/tree/xbox-boss-rush-checkpoints) | Earlier standalone Xbox Boss Rush checkpoint branch. Use the current Xbox branch for the integrated build. |
| [`boss-rush-portable`](https://github.com/GTTeancum/sunset-port-X/tree/boss-rush-portable) | Separate platform-agnostic change proposed in [upstream PR #7](https://github.com/cheviman/sunset-port/pull/7). It is not the Xbox build. |

Start from `xbox-port` for the Xbox instructions below. This fork's default
`main` branch is the upstream base and does not build the original Xbox executable.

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

## Build

Clone the Xbox branch, then install the [nxdk prerequisites](https://github.com/XboxDev/nxdk) (including
Clang and LLD; Clang/LLD 19 was used for this test build). From the repository
root, set up the dependencies and build:

```sh
git clone --branch xbox-port https://github.com/GTTeancum/sunset-port-X.git
cd sunset-port-X
git submodule update --init tools/core lan
# Set this to a separate nxdk checkout, not a directory inside this fork.
export NXDK_DIR=/absolute/path/to/nxdk
git -C "$NXDK_DIR" checkout 848bc0e9b4cfbc07905b95acd63d7a08f82f89dc
git -C "$NXDK_DIR" submodule update --init --recursive
export PATH="$NXDK_DIR/bin:$PATH"
make -f Makefile.xbox -j4 XBOX_BOSS_CHECKPOINT_DIR=/path/to/checkpoints
```

Use a fresh checkout or clean the Xbox objects before switching build settings.

- **Debug** (optimized, with performance HUD): the default, or use
  `XBOX_RELEASE_CANDIDATE=0`.
- **Release Candidate** (optimized, without diagnostics): add
  `XBOX_RELEASE_CANDIDATE=1` to the same command. Pass the flag to
  `dashboard-xbe` too when packaging the icon.

For a compile-only build without captured checkpoints, use `XBOX_BOSS_LOCAL_ONLY=1`
instead of a checkpoint directory. Use a separate checkout for non-Xbox builds.

## Install and play

Put `build/xbox/default.xbe`, `console/art/chevimanports.bmp` and your own
original four-player EAC `ssriders.zip` together in your Xbox game folder.
The game prepares its asset cache on first run; existing Xbox test installs
can keep their ROM zip and cache and replace only the XBE. No ROM, cache,
firmware or disk image is supplied by this fork.

- **Menus:** D-pad / left stick, A or X to select, B to go back, Start also selects.
- **Play:** X shoots, A jumps. Start joins or opens the PAUSED menu during local play. Back inserts credits in Insert Coins mode.
  Original Xbox local joins are supported. See System Link below for linked play.
- **Reset:** LT + RT + Back + Black on the same pad returns to the dashboard.
  The combo and firmware launch sequence follow
  [Perfect Dark X](https://github.com/GTTeancum/Perfect-Dark-X/blob/46aa1ed530008060a0ee6a0b90d47590b5f400ed/port/src/input.c).
- **Video:** On NTSC, disable 480p in the Xbox dashboard for 480i / 4:3,
  or enable 480p with an HDTV adapter for 480p output. Restart the game after
  changing it. In 480p, live offline Arcade and Boss Rush can use widescreen;
  the opening, attract demos, menus, and wanted posters stay 4:3 with side bars.
  System Link keeps the 4:3 playfield. **Options → Video** shows the output mode.
- **Debug only:** Back + Y toggles the performance HUD. Q shows the recent range
  of queued stereo frames; R counts buffer recoveries.

## Current validation

Four xemu instances ran synchronized Stage 1 combat over System Link. The
[lobby and combat screenshots](../../README.md#xbox-port-screenshots) are from
that run. That check did not reach the first boss or Stage 2 over System Link.

Debug and Release Candidate were both checked in xemu for 4:3 scenes, live
480p widescreen, and pause/resume. The Release Candidate also entered Simon's
arena from a clean cache using the embedded bank. Original-console timing,
audio, and System Link for those exact builds were not requalified.

To run the PCM stream check on a host (no ROM needed):

```sh
cc -O2 -Wall -Wextra -fsanitize=undefined ports/xbox/pcm-bridge-test.c -o /tmp/sunset-pcm-test
/tmp/sunset-pcm-test
```

## System Link

Open **System Link** from the Xbox main menu. Choose **Host** on one console
and **Join** on the others. Confirm the console name if prompted. The host can start with two to four connected consoles. The lobby
shows each responding player as READY and an unresponsive player as WAITING.
No separate ready button is needed.
Use the same game build on each Xbox and the same local Ethernet network
with IPv4 addresses (dashboard configuration or DHCP).

System Link runs **standard Arcade co-op**, one rider on each console.
Bounty Hunt (Boss Rush), Konami Code, and multiple riders on one console
remain offline-only. Offline Start opens **PAUSED**. In a linked
match no one can pause the shared simulation; Back leaves the match.
The host's gameplay options apply to that match only.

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
