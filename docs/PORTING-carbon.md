# Need for Speed Carbon (Xbox 360): port log

What was found, how it was solved and the evidence, for version 0.1.0. Every number is measured, on an M1 Pro.

## Sources

| What | Where | Pin |
|---|---|---|
| Runtime, host, build, installer | the porting kit, layers `common` and `xbox360` | `kit.lock` |
| Recompiler | XenonRecomp with our changes | `tools/recomp/xenonrecomp` |
| Disc | Xbox 360, USA, Collector's Edition, title id 454107EC, 78 files, 5,738,581,376 bytes | `default.xex` SHA-256 in `games/carbon/game.json`; its SHA-1 in `.recomp.json` |

## 1. The disc

- At the top: `default.xex`, `Movies/` (65 `.wmv`), `NFS/` (ZDIR.BIN, ZZDATA0 to 10). The standard edition shares the title id and has another
  program; the probe tells them apart by its SHA-256 and refuses it.
- The program: base 0x82000000, 0x10D0000 bytes, entry 0x82944510, 369 imports.
- ZDIR.BIN: little-endian entries of 24 bytes, 1,265 files. 24 of them are compiled effects of a 2006 compiler (first word A3D70141).

## 2. Recompile

- 72,610 functions, 788 jump tables, no unknown instruction. setjmp 0x8279CE90, longjmp 0x8279B1E0 (`games/carbon/recomp.toml`).

## 3. Hooks

- Frame time: the main loop gives milliseconds (16.16) to 0x82452D78. It becomes 1/3600 s in 0x824680C8 (also recorded, played back or fixed
  there) and is added up as seconds in 0x82529BE0, where a world step is 1/60 s. The game's own rounding loses a step now and then. The port gives whole
  steps tied to the vblanks, and only on the ordinary path: a time that the game fixes itself stays.
- 0x826E0088, Direct3D's check for a hung GPU, gives the core away after a short spin. 0x826CDBD0, the mixer's budget, drops no voices.
- 0x823FACF8 registers the functions of the game's scripts by name. `CARBON_AUTOPILOT=1` calls ForceAIControl (0x82408648) for tests.

## 4. First runs

- The sound library reads the XMA registers itself (0x7FEA1800): the layer has them now. After that the game plays its movies, asks for an alias, saves, shows its
  menus and starts the career's first race.
- The 3D menus are drawn in three EDRAM tiles (256 rows each, 4x). The clear that opens a tiled scene belongs to the whole picture and must not take over
  what lies in EDRAM below the first tile, else only the first tile is right.

## 5. Graphics made ready ahead

- `games/carbon/shaders.cpp` reads the 24 effects from the archives, the vertex layouts from the program's table (0x82B7470C) and the blend modes from the
  instructions that set them (0x824FF728, 0x825054E8). No list of a game run is in the repository.

## 6. Effects and shape of the picture

- Motion blur is drawn by 0x825070F0 alone: Off leaves it out. Bloom: the final picture gives its strength (cfBloomScale) through 0x824EAE88, called
  from 0x82507B00. Detail: 0x822CE870 tells how large a view shows things, and the game picks its models by it.
- Aspect Ratio: hooks inside the functions that make a view's projection (0x822CED84), the matrix of menus and gauges (0x8250ADC0), the mirror's place
  (0x825054C0), the shadows' area (0x824FCA68, 0x824FD910) and the movies' shape (constant 0x820103C0).
- The small picture of the crew member who talks: its function (0x825055F0) places it like the mirror, by the corner helper 0x82505248, so the
  mirror's hook runs there too (0x825056F0). Without it the picture stood about 28 of 800 lines above its frame at 16:10 and was 1.11 times too tall. Seen in the
  crew race of the career at 16:10: the picture fills its frame. At 21:9 and 32:9 too.
- The title's black ground reaches only 1.29 times the 16:9 width, so at 21:9 strips of the last movie would show at both sides. Plain covers (the
  game's white picture of 32 x 32, from edge to edge) go on to the new edge.
- The shape set back to 16:9 while playing: the matrix of menus and gauges is sent again once, since the game sends it only when its address changes. Seen in
  a drift race, 21:9 to 16:9: the gauges have their size at once.
- The game parks gauges just outside its 16:9 picture: a pulsing ring at the bottom, the lower edge of the crew member's portrait at the top left. In a taller or
  wider picture they would be seen. The corners of every menu and gauge picture come from 0x824F0418 (called by 0x824F0908); behind it the port cuts them at the
  old edge, 1 / the game's own scales 0.69 and 0.92 (kit: host/picture_edge.h). Seen at 16:10: the ring is gone; the race map keeps its black bars.
  21:9 and 32:9 are right too.

## 7. 60 pictures a second against 30

- `CARBON_CAR_LOG=<n>` logs the player's car every n world steps. `CARBON_TEST_DRIVE=1` drives it by a fixed plan in world time, without the game's driver.
- Driven by the fixed plan, the cars at 30 and 60 are 0.02 to 0.10 m apart up to the first wall after 3 s. After a crash the paths part, as any small difference
  then grows. Two runs at 30 stay the same to the centimetre.
- The whole drift race with the game's own driver ends after 131.3 s at 30 and 131.0 s at 60.
- Drift points: 0x8246A968 adds them once per world step, 1/60 s at both rates. Canyon duel points: 0x823DC248 runs once per picture and multiplies by that
  picture's time; the time it counted was the world's at both rates.
- The light trail of the nitrous goes through a car's last three places, one per picture (0x825AA5E0). At 60 it would be half as long, so
  `carbon_light_trail` takes the two older places from a list of its own: 2.0 and 4.0 world steps back were measured at both rates.
- World map: the cursor of World View moves by the stick's value times 15 per picture (0x822F3B08), that of the map by a part per picture and a part by time
  (0x822E5CC0). Both parts now go by the picture's time. Found by reading the code; not measured in play. The race's standings, the garage's camera and the
  ticker go by time already.

## 8. Anti-aliasing

- The race scene is 1280x720 in 7e3 with one sample, drawn whole; the 3D menus, the mirror and the reflections have 4x. The row Anti-Aliasing gives the
  scene more samples through `gpu_options.scene_pitch` (games/carbon/game.cpp). Original stays without.
- Direct3D's own clear (0x8204E7E8, 0x8204E7C4) is loaded with an empty instruction at its end, 27 and 9 words. Prepared with 24 and 6 words it
  would be compiled in play.

## 9. Speed at 3x

- A race picture copies the scene and its half-size pictures 15 times. Written by a compute kernel these copies took 11.7 of about 20 ms of graphics time at
  3x, and a race ran at about 47 pictures a second. The kit draws the copies instead (2.6 ms); the result is the same bit for bit.
- Drift race at 3x, frame rate 60, the Mac otherwise idle: 2,634 of 2,691 pictures at 16.7 ms, 99% within 18.8 ms, one world step a picture, none compiled in play.
- The kit times each picture so that it does not wait for the window (host/picture_pace.h). Full screen, 3x, 60: 43 to 47 ms from reading the controller to
  the picture on the screen.
- Races and driving in the career ran at 57 to 60 pictures a second. In races of 90 to 110 s 87 to 100% of the pictures came at 16.7 ms; in 18 minutes of the career
  56 to 100% from minute to minute, loading and menus included, and 67% in the worst minute of driving. Open: a 120 Hz screen with a free rate falls into 12.5
  and 20.8 ms for some seconds, with an even plan and pictures ready in time. Following the screen's own ticks is no better, and showing each picture twice
  can leave the input delay up to 17 ms higher after one late picture.
- Even motion: the world moves one step of 1/60 s in 3,943 of 3,964 pictures (`X360_MOTION_LOG=1`, tools/motion_report.py).

## 10. The test driver starts at the start signal

- `CARBON_AUTOPILOT=1` calls ForceAIControl every 60 frames, but only from the start signal on. Called while the race is still being set up, it leaves the car
  and the opening camera 1 m under the road, and a road seen from below is not drawn: it looks like a fault of the graphics, but is one of the test.

## 11. Installing and the prepared graphics

- The installer runs the new app once with `--prepare`: it compiles the 22,104 pipelines into `cache/gpu/prepared`. A start opens them in 0.3 to 0.5 s.
- They count for one version of macOS, of the graphics driver and of the game. After an update of macOS the game makes them again before its
  first menu; for a new version of the game the installer does it.
  Measured on copies that macOS had nothing cached for: 70 s with the other work on the Mac paused, 133 and 427 s with much other work.
- Install from a disc image: 188 to 437 s. Rebuild: 194 to 420 s. The long times were measured with other work on the Mac.
- Rebuild and Remove are refused while the game runs.
