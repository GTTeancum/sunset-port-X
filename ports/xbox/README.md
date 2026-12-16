# Sunset Riders: Most Wanted Edition on Original Xbox

This is GTTeancum's independently maintained Xbox fork of [Sunset Riders by
Sebastian Toyos / ChevimanPorts](https://github.com/cheviman/sunset-port).
The upstream source, credits and licenses are retained. This Xbox work is
not endorsed or maintained by the upstream author.

## Source branches

| Branch | What it contains |
| --- | --- |
| [`xbox-port`](https://github.com/GTTeancum/sunset-port-X/tree/xbox-port) | Xbox baseline: Start-button pause menu, System Link and four-player rendering/audio improvements. |
| [`xbox-boss-rush-checkpoints`](https://github.com/GTTeancum/sunset-port-X/tree/xbox-boss-rush-checkpoints) | Separate Xbox first-run Boss Rush work. A build with the complete checkpoint bank skips the hidden stage traversal even on the first run. The bank is generated privately from an original EAC ROM set and is not in the repository. |
| [`boss-rush-portable`](https://github.com/GTTeancum/sunset-port-X/tree/boss-rush-portable) | Separate platform-agnostic change proposed in [upstream PR #7](https://github.com/cheviman/sunset-port/pull/7). It is not the Xbox build. |

Start from `xbox-port` for the Xbox instructions below. This fork's default
`main` branch is the upstream base and does not build the original Xbox executable.

### Dashboard icon and title

The executable is named **Sunset Riders** on the dashboard, with its existing title ID.
To build it with an icon, install Python 3 and Pillow 11.2+ and use a local PNG
that you have permission to use (art is not bundled in this repository):

```sh
make -f Makefile.xbox dashboard-xbe XBOX_DASHBOARD_ICON=/path/to/local-icon.png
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
make -f Makefile.xbox -j4
```

No ROM is needed to compile. Use a separate checkout for host builds if
switching toolchains, to keep local build outputs separate.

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
- **Video:** Fixed 4:3, 480-line output. Back + Y toggles the diagnostics overlay.
  Q shows the recent range of queued stereo frames; R counts buffer recoveries.

## Current validation

Four xemu instances ran synchronized Stage 1 combat over System Link. The
[lobby and combat screenshots](../../README.md#xbox-port-screenshots) are from
that run. That check did not reach the first boss or Stage 2 over System Link.

The combined Xbox test build was also checked in xemu at 64 MiB: Boss Rush
opened Simon's arena from a fresh install using an embedded checkpoint, with no
learned checkpoint on disk. The exact combined source is not on the published
`xbox-port` branch. Emulator timing is not a physical Xbox performance result.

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
