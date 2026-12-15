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
make -f Makefile.xbox dashboard-xbe XBOX_DASHBOARD_ICON=/path/to/local-icon.png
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
4. Four-player couch play needs independent physical-controller verification: join with all four pads, exercise simultaneous controls, then test pause, continue and a stage change. The System Link implementation below is separate from couch play. Physical Xbox System Link and GPU acceleration are not validated by the original baseline.

**Where to work:** `ports/xbox/main.c` contains Xbox input, presentation, audio delivery and first-run setup; `Makefile.xbox` selects the Xbox build; `console/` and `runtime/` contain the shared game/frontend. Fix shared systems, not individual scenes or characters. Use the hardware and emulator results separately.

## Build

Install the [nxdk prerequisites](https://github.com/XboxDev/nxdk) (including
Clang and LLD; Clang/LLD 19 was used for this test build). From the repository
root, set up the dependencies and build:

```sh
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

The latest standalone Xbox build ran Arcade gameplay at about 59 FPS in xemu
with no repeated audio buffer resets in the sampled run. A/B menu navigation,
pause and dashboard reset were tested. Physical Xbox audio quality and reset
are still awaiting confirmation. No claim of widescreen or all modes tested.

To run the PCM stream check on a host (no ROM needed):

```sh
cc -O2 -Wall -Wextra -fsanitize=undefined ports/xbox/pcm-bridge-test.c -o /tmp/sunset-pcm-test
/tmp/sunset-pcm-test
```

## System Link

Open **System Link** from the Xbox main menu. Set a console name, then Host
or Join. The host can start with two to four connected consoles. The lobby
shows each responding player as READY and an unresponsive player as WAITING.
No separate ready button is needed.
Use the same game build on each Xbox and the same local Ethernet network
with IPv4 addresses (dashboard configuration or DHCP).

System Link runs **standard Arcade co-op**, one rider on each console.
Bounty Hunt (Boss Rush), Konami Code, and multiple riders on one console
remain offline-only. Offline Start opens Pause as before. In a linked
match no one can pause the shared simulation; Back leaves the match.
The host's gameplay options apply to that match only.
