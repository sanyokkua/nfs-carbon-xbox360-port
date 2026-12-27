# Development

Build, run, test and release. How the parts fit together: [Architecture](architecture.md). Rules: [AGENTS.md](../AGENTS.md).

## What you need

- A Mac with Apple Silicon, macOS 15 or newer, Apple's Command Line Tools and [Homebrew](https://brew.sh).
- Your own disc image of a supported version ([game notes](games/carbon.md#supported-discs)).

## Build and run

From the root of the repository. Disc files go to the ignored folder `game/carbon/`.

```sh
brew install cmake ninja                                     # for SDL3, which the build makes into build/deps
/usr/bin/python3 -IB mac/copy_disc.py --game carbon <disc image> game/carbon
tools/build.sh carbon                                        # translate and build, as the installer does; TRANSLATE=1: translate again
tools/play.sh carbon                                         # play this build, with a player folder of its own
```

## Tests

```sh
tests/host_test.py build/host-test                           # the window, the settings menu and a pad without a game; needs build/deps (tools/build.sh makes it)
tests/cpu_test.sh build/cpu-test                             # the processor layer
tests/kernel_test.sh build/kernel-test                       # the console's system, with a made-up program
tests/recompiler_test.sh build/recompiler-test               # the translator's output
tests/shader_test.sh build/shader-test                       # the shader translator, on the graphics chip
tests/gpu_test.sh build/gpu-test                             # the graphics part
tests/audio_test.sh build/audio-test                         # sound; streams of your own game are optional
installer/test.sh
/usr/bin/python3 -IB -m unittest discover -s tests -p 'test_*.py'
```

## Diagnostics

| Variable | What it does |
|---|---|
| `GAME_DIR`, `BUILD_DIR`, `DEPS_DIR` | folders of the disc's files, the build and the libraries (`tools/build.sh`) |
| `PLAYER_DIR` | player folder of `tools/play.sh` (default `<BUILD_DIR>/player`) |
| `CARBON_PLAYER_DIR` | player folder of the program itself |
| `X360_GAME_DIR`, `X360_IMAGE_DIR` | disc files, and the folder of `image.bin` and `xex_header.bin` |
| `X360_BUILD_JOBS` | compilers at a time |
| `CARBON_<setting key>` | set a setting for one run, for example `CARBON_SCALE=3`, `CARBON_FRAME_RATE=60`, `CARBON_ASPECT=21:9` |
| `X360_LOG_STDERR=1`, `X360_NO_DIALOG=1` | log to the terminal; no message windows |
| `X360_NO_PREPARE=1` | do not make the graphics ready before the start; compile counts of such a run say nothing |
| `X360_NOAUDIO=1` | no sound |
| `X360_PAD`, `X360_PAD_FILE` | a controller that plays by a script (format: `engine/x360/host/pad_script.cpp`) |
| `X360_PICTURE_LOG=1` | each picture's way to the screen |
| `X360_MOTION_LOG=1` | world steps per picture; read with `tools/motion_report.py <log>` |
| `X360_FRAME_LOG=1` | each frame's measured time and steps |
| `CARBON_AUTOPILOT=1` | the game's own driver steers your car from the start signal on; the log tells laps and finishes |
| `CARBON_TEST_DRIVE=1` | your car drives by a fixed plan, to compare two runs |
| `CARBON_CAR_LOG=<n>` | speed and place of your car every n world steps |
| `CARBON_NO_UI=1` | the installer without a window |
| `CARBON_IMPORT_ISO`, `CARBON_INSTALL_DIR`, `CARBON_DATA_DIR` | its disc image, app folder, data folder |
| `CARBON_ACTION` | `install`, `rebuild` or `remove` |
| `CARBON_DELETE_SAVES=1` | `remove` also deletes saves and settings |
| `CARBON_STOP_AFTER=<step id>` | without a window: stop after this step of `installer/installer.json` (not `finish`) |
| `CARBON_OVERLAY_SCRIPT="<seconds>:<action>,..."` | drive the settings menu |
| `CARBON_OVERLAY_PAD=...` | drive it with controller input |
| `CARBON_OVERLAY_SHOT=<prefix>` | save pictures of the window |

With a throwaway `HOME` the installer refuses `/Applications`: set `CARBON_INSTALL_DIR` too.

## Make the installer

```sh
tools/make_dmg.sh <disc image> build/release/carbon          # into build/dmg/; checks that no game code is inside
```

It needs a clean `git status`, the same version in `VERSION` and `installer/installer.json`, and unchanged shared files.

## Release

1. Change `VERSION`, `installer/installer.json` and `CHANGELOG.md`.
2. `python3 tools/kit_check.py .` and `tools/publish_check.sh`.
3. In the porting kit: `/usr/bin/python3 -IB tools/docs_check.py --release <this repo>`.
4. Make the installer, install from it with a throwaway `HOME` and `CARBON_INSTALL_DIR`, play.
5. Push, tag and release only after explicit approval.

The full list: the porting kit's [release-and-installer.md](https://github.com/sanyokkua/porting-kit/blob/main/docs/release-and-installer.md).
