<p align="center"><img src="docs/screenshots/carbon/logo.webp" alt="Need for Speed Carbon title screen" width="640"></p>

# Need for Speed Carbon for Mac

*Need for Speed Carbon* (Xbox 360, 2006) as a native app for Apple Silicon Macs.

**[Download](https://github.com/sanyokkua/nfs-carbon-xbox360-port/releases/latest)** · [Install](#install) · [Controls and settings](#controls-and-settings) · [Player guide](docs/player-guide.md) · [Problems?](docs/troubleshooting.md)

More games ported to the Mac are on this site: **[Mac Game Ports](https://sanyokkua.github.io/porting-kit/)**

> [!IMPORTANT]
> This is an unofficial fan project, made in free time. No game files are included: you need your own copy of the game.

| | |
|---|---|
| Game | Need for Speed Carbon |
| Developer, publisher | EA Black Box, Electronic Arts |
| Year, genre | 2006, racing |
| Ported from | Xbox 360, USA Collector's Edition |
| Runs on | Macs with Apple Silicon (M1 or newer), macOS 15 or newer |
| Status | **Playable**, version 0.1.0. Not yet played from start to finish |

## About

A street racing game with a career, canyon duels, drift races and police pursuits.

This port turns the original Xbox 360 program into a Mac program. It is not an emulator. An installer on your Mac builds the game from your own disc image.

What is added:

- a sharper picture, up to 5 times the original width and height;
- wider picture shapes that show more of the world;
- 60 pictures a second if you choose it, at the game's own speed;
- a settings menu with anti-aliasing, colors and more;
- controllers with the usual buttons, or the keyboard.

The project is worked on when there is free time, so answers and fixes can take a while.

## Screenshots

| | |
|---|---|
| ![The main menu with a red car in front of a motor shop](docs/screenshots/carbon/03-menu-main.webp) | ![A night circuit race with the mirror and the city map](docs/screenshots/carbon/01-gameplay-circuit.webp) |
| Main menu | Circuit race |
| ![A drift race with the score on screen](docs/screenshots/carbon/02-gameplay-drift.webp) | ![Split screen with two cars, one above the other](docs/screenshots/carbon/05-gameplay-split-screen.webp) |
| Drift race | Split screen |
| ![The start of a circuit race with eight cars in a lit street](docs/screenshots/carbon/06-gameplay-race-start.webp) | ![The settings menu open over the game](docs/screenshots/carbon/04-settings-graphics.webp) |
| Race start | Settings menu |

**The macOS security warning.** It comes once, when you open the installer ([what to do](docs/troubleshooting.md#macos-blocks-the-installer)). The picture is an example: your installer has another name.

<img src="docs/screenshots/macos/2-open-anyway.webp" width="260" alt="macOS asks whether to open the installer, with the buttons Open Anyway and Done">

**Resolution Scale**, a part of the main menu's car, enlarged:

| 1x (original) | 2x | 4x |
|---|---|---|
| ![A car's headlight at the original resolution, with coarse edges](docs/screenshots/carbon/compare-scale-1x.webp) | ![The same headlight at twice the width and height, with finer edges](docs/screenshots/carbon/compare-scale-2x.webp) | ![The same headlight at four times the width and height, with the finest edges](docs/screenshots/carbon/compare-scale-4x.webp) |

**Aspect Ratio**, the main menu in three shapes:

| 16:9 (original) | 16:10 | 21:9 |
|---|---|---|
| ![The main menu in the original shape](docs/screenshots/carbon/compare-picture-16x9.webp) | ![The main menu in a taller shape, with more of the street in view](docs/screenshots/carbon/compare-picture-16x10.webp) | ![The main menu in a wide shape, with more of the motor shop in view](docs/screenshots/carbon/compare-picture-21x9.webp) |

## Install

**You need:**

- a Mac with Apple Silicon and macOS 15 or newer;
- your own disc image (ISO), or a folder with the disc's files, of the **USA Collector's Edition** Xbox 360 version. Other versions do not work;
- 7 GB of free disk space;
- Apple's free Command Line Tools. The installer tells you if they are missing and how to get them.

**Steps:**

1. Download [`Need-for-Speed-Carbon.dmg`](https://github.com/sanyokkua/nfs-carbon-xbox360-port/releases/latest/download/Need-for-Speed-Carbon.dmg), always the newest version, and open it. What is new and the checksum: [Releases](https://github.com/sanyokkua/nfs-carbon-xbox360-port/releases/latest).
2. Open the installer in the window that appears. macOS blocks it the first time, because the app is not checked by Apple. Close the message, open **System Settings > Privacy & Security**, scroll down and click **Open Anyway** ([steps with pictures](docs/troubleshooting.md#macos-blocks-the-installer)).
3. Drop your disc image on the window and click **Continue**.
4. Check the folders, click **Install** and wait. The game is compiled on your Mac. It took 3 to 7 minutes on an M1 Pro; a busy Mac takes longer.
5. Play. **Need for Speed Carbon** is in your Applications folder, unless you chose another one.

**First start:** quick, because the installer already prepared the graphics (shaders). After an update of macOS, the game prepares them once more before its first menu. It took about 70 seconds on an M1 Pro, 2 to 7 minutes when the Mac was busy.

To update, download the new installer, open it and choose **Rebuild**. To remove the game, open the installer and choose **Remove**. Your saves are kept unless you choose to delete them. More: [Player guide](docs/player-guide.md#update-and-remove).

## Controls and settings

| Action | Controller (Xbox / PlayStation) | Keyboard |
|---|---|---|
| Accelerate | RT (R2) | W |
| Brake, reverse | LT (L2) | S |
| Steer | Left stick | A / D |
| Handbrake, accept | A (Cross) | Space |
| Nitrous, back | B (Circle) | Escape |
| Speedbreaker | X (Square) | Left Shift |
| Crew member | Y (Triangle) | F |
| Pause | Start (Options) | P |
| **Open the settings menu** | **Back + Start** (Share + Options) | **F1** or **Cmd+,** |

On a MacBook, press **fn+F1**.

Most changes work at once. Each setting has a short explanation.

| Section | What you can change |
|---|---|
| Graphics | window or full screen, picture shape, resolution, edges, roads, detail, blur, glow, colors, frame rate, FPS counter |
| Sound | volume, silence in the background |
| Controls | keys, vibration, stick dead zone, keyboard use, controller test |
| Other | open the folders with game files, saves and logs; reset all settings |

All settings, saves and folders are described in the [Player guide](docs/player-guide.md).

## Known issues

- At 60 pictures a second on a 120 Hz screen, some pictures come a little early or late, usually by 4 ms. In the worst minute of driving it was one in three.
- After an update of macOS, the first start takes a minute or more ([First start](#install)).
- The game saves only if you answer **Yes** to autosave. The first choice is No.
- Online play does not work.
- Not tried: the later career, Autosculpt, a whole split screen race.

Full list and solutions: [Troubleshooting](docs/troubleshooting.md).

## Build the installer yourself

You need the items from [Install](#install), plus [Homebrew](https://brew.sh).

```sh
git clone https://github.com/sanyokkua/nfs-carbon-xbox360-port.git
cd nfs-carbon-xbox360-port
brew install cmake ninja
/usr/bin/python3 -IB mac/copy_disc.py --game carbon <your disc image> game/carbon
tools/build.sh carbon
tools/make_dmg.sh <your disc image> build/release/carbon
```

The last command writes the installer (`.dmg`) into `build/dmg/`. Each step, tests and debugging: [Development](docs/development.md).

## What is in this repository

| Folder | What is inside |
|---|---|
| `games/carbon/` | code and settings made for this game |
| `engine/` | the replacement for the Xbox 360: system, graphics, sound, controllers |
| `overlay/` | the settings menu |
| `installer/`, `mac/` | the installer and the steps it runs on your Mac |
| `tools/`, `tests/` | build tools and checks |
| `third_party/` | the sound decoder |
| `docs/` | documentation |

| Document | For |
|---|---|
| [Player guide](docs/player-guide.md) | all controls and settings, saves, folders, update, remove |
| [Troubleshooting](docs/troubleshooting.md) | known issues, solutions, how to report a problem |
| [Architecture](docs/architecture.md) | how the port works |
| [Development](docs/development.md) | build, run, test, release |
| [Game notes](docs/games/carbon.md) | supported disc and checksums, facts about the game, fixes |
| [All documents](docs/README.md) | the full list, with the notes about each game |
| [Changelog](CHANGELOG.md) | what changed in each version |

This port is made with the [porting kit](https://github.com/sanyokkua/porting-kit), shared by all ports in this series.

## Credits

| Project | Author | Used for | License |
|---|---|---|---|
| [XenonRecomp](https://github.com/hedge-dev/XenonRecomp) | hedge-dev and contributors | translating the Xbox 360 program | MIT (its disassembler GPL-2.0-or-later) |
| [Xenia](https://github.com/xenia-canary/xenia-canary) | Ben Vanik and contributors | reading the Xbox 360 program | BSD-3-Clause |
| [simde](https://github.com/simd-everywhere/simde) | simde contributors | vector instructions of the translated program | MIT |
| [FFmpeg](https://ffmpeg.org) | FFmpeg team | decoding the game's sound | LGPL-2.1-or-later |
| [SDL3](https://github.com/libsdl-org/SDL) | SDL team | window, sound, controllers | Zlib |
| [Dear ImGui](https://github.com/ocornut/imgui) | Omar Cornut | drawing the settings menu | MIT |
| [Roboto](https://fonts.google.com/specimen/Roboto) | Google | font of the settings menu | Apache-2.0 |

Full list with license texts: [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## License

The project is under the [MIT license](LICENSE). The translator, a build tool of its own, holds one GPL part and one LGPL part. Details: [NOTICE](NOTICE). The license covers this project's code only, not the game.

## Legal notice

This project is not affiliated with or endorsed by Electronic Arts or Microsoft. Need for Speed is a trademark of Electronic Arts Inc. Xbox 360 is a trademark of Microsoft. All other trademarks belong to their owners.

This repository and its downloads contain no game code and no game files. You need your own legally obtained copy of the game. Please do not ask for game files.
