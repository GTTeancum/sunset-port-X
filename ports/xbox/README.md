# Sunset Riders: Most Wanted Edition on Original Xbox

This is GTTeancum's independently maintained Xbox fork of [Sunset Riders by
Sebastian Toyos / ChevimanPorts](https://github.com/cheviman/sunset-port).
The upstream source, credits and licenses are retained. This Xbox work is
not endorsed or maintained by the upstream author.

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
