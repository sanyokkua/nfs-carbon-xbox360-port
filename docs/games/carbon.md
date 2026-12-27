# Game notes: Need for Speed Carbon (Xbox 360)

Facts about this game for developers and AI agents. How each was found: [the log](../PORTING-carbon.md).

## The game

| | |
|---|---|
| Developer, publisher | EA Black Box, Electronic Arts ([Wikipedia](https://en.wikipedia.org/wiki/Need_for_Speed:_Carbon)) |
| Year, genre | 2006, racing ([Wikipedia](https://en.wikipedia.org/wiki/Need_for_Speed:_Carbon)) |
| Engine | EA Black Box (porting kit: `docs/engines/nfs-blackbox.md`), XDK of 2006 |
| Original picture and speed | 1280x720; 30 pictures a second in races; a world step is 1/60 s |
| Files on the disc | `default.xex`, `Movies/` (65 `.wmv`), `NFS/` (`ZDIR.BIN`, `ZZDATA0.BIN` to `ZZDATA10.BIN`) |

## Supported discs

| Version | Works | Program | SHA-256 of the program |
|---|---|---|---|
| USA, Collector's Edition | yes | `default.xex`, title id 454107EC | `922c7a1a2fc77405c43aac5159ad67fb0414c872084abc3335c68dbb4bec1815` |
| USA, standard edition | no, another program | `default.xex`, the same title id | `947f95c7306eabf5bc72972938df57a922798bafbc02edf1a9107f0462c721e1` |

The disc holds 78 files, 5,738,581,376 bytes.

How the installer recognises the disc: the probe (`installer/probe.py`) takes the SHA-256 of `default.xex` and compares it with
[`games/carbon/game.json`](../../games/carbon/game.json). It also checks that `default.xex`, `Movies` and `NFS` are there.

## What is special in this game

- **Frame time.** The game turns each frame's measured time into world steps of 1/60 s, and its own rounding loses a step now and then. The port
  gives each picture whole steps, counted by the console's 60 Hz clock. A time that the game fixes itself stays.
- **60 pictures a second.** The setting Frame Rate changes the pictures only. Drift points are added per world step. Canyon duel points go by the
  picture's time. The nitrous light trail and two map cursors count pictures, so the port corrects them.
- **Picture shape.** The game still draws 1280x720. The port widens the view and narrows menus and gauges, then stretches the finished picture.
  The game parks some gauges just outside its 16:9 picture. The port cuts them at the old edge.
- **Split screen.** The game sees a second controller only when Split Screen is chosen in the quick race options.
- **Saves.** The game saves by itself once there is an alias and autosave is on. The first choice of the autosave question is No.
- **Online.** Online play does not work. Pursuit Tag is offered for Xbox Live only.
- **Shaders.** The 24 effect files come from a 2006 compiler. The graphics are made ready from the player's files, before the first menu.

## Traps

| What happens | Why | What to do |
|---|---|---|
| Only the first 256 rows of a 3D menu are right | a tiled scene's opening clear took over memory below the first tile | fixed; look here first when tiles go wrong |
| Some graphics are compiled during play | Direct3D's own pair of clear shaders was prepared with a wrong length | keep the lengths the game loads them with (27 and 9 words) |
| The world loses steps or takes none | the game's time is measured and rounded | change the ordinary path only, not the recorded or fixed time |
| 3/60 s gives two world steps | the game adds seconds and cuts the count off | give a little more than the wanted steps and clear the rest |
| The race map shows in strips | a picture that reaches from edge to edge in one direction was cut | keep such pictures whole |

## Addresses and hooks

Valid only for the program above. How we know: read in the code, seen in a run, or concluded.

| What | Address | How we know |
|---|---|---|
| Program base, entry | 0x82000000, 0x82944510 | read in the program |
| setjmp, longjmp | 0x8279CE90, 0x8279B1E0 | read in the code |
| Frame function (r3: milliseconds, 16.16) | 0x82452D78 | seen in runs |
| Frame time in 1/3600 s and seconds; also records and plays back | 0x824680C8 | read in the code |
| World steps of a frame | 0x82529BE0 | seen in runs |
| Direct3D's hang check; the mixer's budget | 0x826E0088; 0x826CDBD0 | read in the code |
| Script functions registered by name; ForceAIControl | 0x823FACF8; 0x82408648 | seen in runs |
| Effects table (22 entries of 204 bytes) | 0x82B7470C | read in the code |
| Blend modes | 0x824FF728, 0x825054E8 | read in the code |
| Motion blur | 0x825070F0 | seen in runs |
| Bloom strength (cfBloomScale) | 0x824EAE88, called from 0x82507B00 | seen in runs |
| Size of things in a view (Detail Distance) | 0x822CE870 | seen in runs |
| View projection; menus and gauges | 0x822CED84; 0x8250ADC0 | seen in runs |
| Mirror; talking crew member; shadows' area; movie shape | 0x825054C0; 0x825055F0; 0x824FCA68, 0x824FD910; 0x820103C0 | read in the code |
| Corners of menu and gauge pictures | 0x824F0418, called by 0x824F0908 | seen in runs |
| Drift points; canyon points | 0x8246A968; 0x823DC248 | read in the code |
| Nitrous light trail | 0x825AA5E0 | seen in runs |
| World View cursor; map cursor | 0x822F3B08; 0x822E5CC0 | read in the code, not measured in play |

## Fixes

| Problem | Cause | Fix | Log |
|---|---|---|---|
| Crash at start | the sound library reads the sound chip's registers itself | the shared layer has them | [4](../PORTING-carbon.md#4-first-runs) |
| 3D menus wrong below row 256 | see Traps | the clear belongs to the whole picture | [4](../PORTING-carbon.md#4-first-runs) |
| Gauges seen outside 16:9 | the game parks them just outside its picture | cut at the old edge | [6](../PORTING-carbon.md#6-effects-and-shape-of-the-picture) |
| Half as long a light trail at 60 | one place per picture | two older places from the port's own list | [7](../PORTING-carbon.md#7-60-pictures-a-second-against-30) |
| Anti-Aliasing did nothing in races | the race scene has one sample | the port gives the scene more samples | [8](../PORTING-carbon.md#8-anti-aliasing) |
| About 47 pictures a second at 3x | slow copies of the picture | the shared code draws the copies | [9](../PORTING-carbon.md#9-speed-at-3x) |
