# Sunset Riders on Original Xbox

GTTeancum's original Xbox port of **Sunset Riders: Most Wanted Edition**, based on
[Sebastian Toyos / ChevimanPorts' native Sunset Riders port](https://github.com/cheviman/sunset-port).
It runs as an Xbox executable, not through MAME. The dashboard title is **Sunset Riders**.

[Install, controls, and System Link](ports/xbox/README.md#install-and-play) ·
[Build from source](ports/xbox/README.md#build) ·
[Upstream PC and other platforms](https://github.com/cheviman/sunset-port)

## Xbox port screenshots

Captured from the original Xbox executable running in **xemu**. These are not PC-port screenshots or physical Xbox captures.

| System Link lobby | Stage 1 co-op (host) | Stage 1 co-op (guest) |
| --- | --- | --- |
| ![Original Xbox port in xemu: all four riders ready in the System Link lobby](docs/screenshots/xbox/system-link-ready.png) | ![Original Xbox port in xemu: four riders fighting in Stage 1, host console view](docs/screenshots/xbox/system-link-stage1-host.png) | ![Original Xbox port in xemu: four riders fighting in Stage 1, guest console view](docs/screenshots/xbox/system-link-stage1-guest.png) |

## What's in the Xbox port

- **Local play:** up to four riders on one console. During local gameplay, **Start** opens **PAUSED** with Continue, Restart, and Quit Game.
- **System Link:** standard Arcade co-op for two to four consoles, one rider per console, on the same local network. Boss Rush and Konami Code are offline only.
- **Performance:** rendering and audio optimizations for four-player battles. Improvements were measured in xemu, not on original hardware.

The [`xbox-port` branch](https://github.com/GTTeancum/sunset-port-X/tree/xbox-port) is the Xbox source baseline. The
[first-run Boss Rush shortcut](https://github.com/GTTeancum/sunset-port-X/tree/xbox-boss-rush-checkpoints) is on its own Xbox branch,
not in the published `xbox-port` baseline. See the [Xbox build and branch guide](ports/xbox/README.md#source-branches)
for details.

## Game data and credits

Use your own original four-player EAC ROM set, `ssriders.zip`. This repository does not distribute ROMs, firmware,
or generated asset packs or checkpoints.

The port is licensed under the [BSD 3-Clause License](LICENSE). See the [upstream project](https://github.com/cheviman/sunset-port#legal)
for the decompilation, library, art, and other credits. Sunset Riders is Konami's arcade game; this independent port
is not affiliated with or endorsed by Konami.
