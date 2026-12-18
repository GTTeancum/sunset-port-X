# Sunset Riders on Original Xbox

GTTeancum's original Xbox port of **Sunset Riders: Most Wanted Edition**, based on
[Sebastian Toyos / ChevimanPorts' native Sunset Riders port](https://github.com/cheviman/sunset-port).
It runs as an Xbox executable, not through MAME. The dashboard title is **Sunset Riders**.

[Install, controls, and System Link](ports/xbox/README.md#install-and-play) ·
[Build from source](ports/xbox/README.md#build) ·
[Upstream PC and other platforms](https://github.com/cheviman/sunset-port)

## Xbox port screenshots

![Box art](docs/screenshots/box_art.png)

Captured from the original Xbox executable running in **xemu**. These are not PC-port screenshots or physical Xbox captures.

| System Link lobby | Stage 1 co-op (host) | Stage 1 co-op (guest) |
| --- | --- | --- |
| ![Original Xbox port in xemu: all four riders ready in the System Link lobby](docs/screenshots/xbox/system-link-ready.png) | ![Original Xbox port in xemu: four riders fighting in Stage 1, host console view](docs/screenshots/xbox/system-link-stage1-host.png) | ![Original Xbox port in xemu: four riders fighting in Stage 1, guest console view](docs/screenshots/xbox/system-link-stage1-guest.png) |

## What's in the Xbox port

- **Local play:** up to four riders on one console. During local gameplay, **Start** opens **PAUSED** with Continue, Restart, and Quit Game.
- **System Link:** standard Arcade co-op for two to four consoles, one rider per console, on the same local network. Boss Rush and Konami Code are offline only.
- **Video:** 480i / 4:3, or 480p with widescreen during supported live play. Cutscenes, menus, and System Link stay 4:3.
- **Performance:** rendering and audio optimizations. Build timings in the Xbox guide are emulator checks, not original-hardware benchmarks.

The [`xbox-port` branch](https://github.com/GTTeancum/sunset-port-X/tree/xbox-port) is the Xbox source baseline
for both the Debug build and the clean Release Candidate. Builds made with a privately generated checkpoint
bank include first-run Boss Rush shortcuts. See the [Xbox build and setup guide](ports/xbox/README.md).

## Game data and credits

Use your own original four-player EAC ROM set, `ssriders.zip`. This repository does not distribute ROMs, firmware,
or generated asset packs or checkpoints.

The port is licensed under the [BSD 3-Clause License](LICENSE). See the [upstream project](https://github.com/cheviman/sunset-port#legal)
for the decompilation, library, art, and other credits. Sunset Riders is Konami's arcade game; this independent port
is not affiliated with or endorsed by Konami.
