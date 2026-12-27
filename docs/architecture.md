# Architecture

How the port works. Building it: [Development](development.md). Facts about the game: [game notes](games/carbon.md).

## In short

The game's program was written for the Xbox 360, with a PowerPC processor and a graphics chip that a Mac does not have. The
installer translates the program once into C++ (XenonRecomp) and compiles it for Apple Silicon. The runtime in `engine/x360/`
answers what the program asks of the console: files, threads, saves, graphics, sound and controllers. Graphics are drawn with
Metal. Hand-written code in `games/carbon/` changes only what this game needs.

## From your disc to the app

Once, when the player installs:

```mermaid
flowchart LR
    ISO["disc image<br/>(Xbox 360)"] -->|"check, copy"| GAME["the disc's files"]
    GAME -->|"the game's program"| RC["translator"]
    RC --> SRC["the program as C++"]
    SRC --> CLANG["clang<br/>(Command Line Tools)"]
    KIT["from the installer: runtime,<br/>settings menu, libraries"] --> CLANG
    CLANG --> APP["the app"]
    GAME -->|"title picture"| APP
    APP -->|"reads the disc's effects"| GFX["prepared graphics"]
```

The translator is built on the player's Mac from the source in the installer, and it is not part of the game. The shaders and
pipelines are made from the player's files during the install. If they are missing or out of date, the app makes them before its
first menu.

## While you play

```mermaid
flowchart TB
    INPUT["controller, keyboard"] --> HOST["main thread:<br/>window, pads"]
    HOST --> MENU["settings menu"]
    HOST --> CODE["the game's threads:<br/>translated program and hand-written parts"]
    CODE --> SYS["system: files, saves, threads, time"]
    CODE --> GFX["graphics (Metal)"]
    CODE --> SND["sound"]
    GFX --> PIC["picture thread"]
    MENU --> PIC
    PIC --> SCREEN["screen"]
```

## Parts

| Part | Where | What it does |
|---|---|---|
| Translator | `tools/recomp/` | finds the program's functions and writes them as C++ |
| System | `engine/x360/kernel/`, `engine/x360/cpu/` | the console's system and processor helpers |
| Graphics | `engine/x360/gpu/` | reads the graphics chip's commands and draws with Metal |
| Sound | `engine/x360/audio/`, `third_party/ffmpeg/` | decodes the game's XMA sound (FFmpeg) and plays it |
| Window and controllers | `engine/x360/host/` | the window, the finished picture, the pads, the player folder (SDL3) |
| Game parts | `games/carbon/` | addresses, hooks, settings table, shader reading |
| Settings menu | `overlay/`, `engine/x360/host/rows.cpp`, `games/carbon/game.cpp` | the menu and its rows |
| Installer | `installer/`, `mac/` | the installer app and the steps it runs on the player's Mac |

The files listed in `kit.lock` are the porting kit's and are the same in every port. Where the code comes from:
[provenance](provenance.md).

## Different from the console

- The port can draw 60 pictures a second, in other picture shapes and at higher resolutions. The defaults for these are the
  console's.
- The window opens in full screen.
- Each picture gets whole world steps, so the game's clock does not lose a step through rounding.
- The mixer does not drop voices when macOS was busy for a moment.
- Online play does not work.
