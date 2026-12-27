# Settings audit

Status: version 0.1.0.

One line per row of the settings menu (`engine/x360/host/rows.cpp`, `games/carbon/game.cpp`). A row is `proven` when its effect was seen in this
game: a picture, a log line, a measurement. `host`: seen with the stand-in console of `tests/host_test.py` only. `open`: not tried.

| Page | Row | How proven | Status |
|---|---|---|---|
| Graphics | Display mode | started in a window (a long career run) and in full screen (races): the picture is right in both; switching while the game runs not tried | proven (at start) |
| Graphics | VSync | Off: the menu runs and is drawn right; tearing not looked at | open (effect not seen) |
| Graphics | Aspect Ratio | 16:9, 16:10, 21:9, 32:9 in menu, map, loading screen and race, and Screen in the menu: more of the world, round wheels, nothing stretched | proven |
| Graphics | Resolution Scale | one captured race picture drawn again: 1280x720 at 1x, 3840x2160 at 3x with leaves, railings and the badge readable; races and menu at 2x, 3x; 5x in a checkpoint race: cars, road and gauges whole, its speed not measured; a drift race at 3x and 60 on an M1 Pro: 98% of 2,691 pictures shown for 16.7 ms | proven (1x to 3x) |
| Graphics | Anti-Aliasing | the console draws races with one sample; the same captured race picture at 1x and 3x: edges of the car and the kerb are stepped at Original, smooth at 4x | proven (Original, 4x) |
| Graphics | Anisotropic Filtering | the same captured picture at 3x: the road far ahead is a little sharper at 16x | proven (Original, 16x) |
| Graphics | Sharpening | main menu at 1x, Off against 100%: brightness steps between neighbouring dots 15 to 22 % larger; outlines and lamps crisper, no bright rims | proven |
| Graphics | Detail Distance | race paused, camera still, the factor changed every 4 s: 2,084 draws a picture at Original, 2,595 at 3x, each time; the change in the picture is small, far away | proven |
| Graphics | Motion Blur | the same race: walls and road at the sides are smeared at On, sharp at Off | proven |
| Graphics | Bloom | main menu: lamps and red signs glow at 100%, not at Off; the area around the lamps is darker in every picture compared | proven (Off, 100%) |
| Graphics | Picture Look, Brightness, Contrast, Gamma, Saturation, Warmth | main menu, each row at both ends, two of the looks (warm, black and white): each changes the picture as its text says | proven |
| Graphics | Frame Rate | the log's picture times: 33.3 ms at 30, 16.7 ms at 60; driving, drift points, canyon points and light trails compared (PORTING-carbon.md, 7) | proven |
| Graphics | Show FPS, FPS Corner, FPS Size | main menu: the counter is shown in the bottom right corner; top right and Large chosen in the menu and kept after a restart; the other corners and sizes not tried | proven (one corner) |
| Sound | Master Volume | the start movies measured at 100, 50 and 0: peak -0.4 dB, -6.5 dB, silence | proven |
| Sound | Mute | the sound the game gives to the Mac: about -20 LUFS with Off, digital silence with On | proven |
| Sound | Mute in Background | the game in front, then Finder, then the game again, 10 seconds each: about -20 dB in front, digital silence from the switch on, sound again on the return | proven |
| Controls | Vibration | felt with a real controller in a 17 minute play test; Off not tried | proven (On) |
| Controls | Stick Dead Zone | the kit's input-map test; drift race, car log: a stick held 35% to the right turns the car into the wall within 3 s at Original; at 25% it bends away far less and drives on | proven (Original, 25%) |
| Controls | Trigger Dead Zone | drift race, car log: a trigger pressed 20% drives off at Original and does nothing at 25%; a full press drives at both | proven (Original, 25%) |
| Controls | Keyboard as Controller | the kit's input-map test; not seen in the game | open |

## Resolution Scale

The game's own picture is 1280x720. 1x is the default.
