# Player guide

How to use the port after it is installed. Installing: [README](../README.md#install). Something does not work:
[Troubleshooting](troubleshooting.md).

## Controls

A controller works as on the Xbox 360.

| Controller (Xbox / PlayStation) | In the game |
|---|---|
| A (Cross) | handbrake, accept |
| B (Circle) | nitrous, back |
| X (Square) | Speedbreaker |
| Y (Triangle) | crew member |
| LB (L1) | look back |
| RB (R1) | change camera |
| LT (L2) | brake, reverse |
| RT (R2) | accelerate |
| Start (Options) | pause |
| Back (Share) | reset car |
| Left stick | steer |
| Right stick up / down | shift up, shift down |
| D-pad up | start event |

The keyboard works when no controller is connected. You can change this and each key under **Controls** in the settings menu.

| Key | In the game |
|---|---|
| Space, Return, Keypad Enter | A: handbrake, accept |
| Escape, Backspace, Left Alt | B: nitrous, back |
| Left Shift | X: Speedbreaker |
| F | Y: crew member |
| Q | look back |
| E | change camera |
| S | brake, reverse |
| W | accelerate |
| P | pause |
| Tab | reset car |
| A / D | left stick left / right: steer |
| Keypad 2 / Keypad 8 | left stick down / up |
| J / L | right stick left / right |
| K / I | right stick down / up: shift down, up |
| Z, C | left and right stick click |
| Arrow keys | D-pad |

## Settings menu

| | Controller | Keyboard and mouse |
|---|---|---|
| Open and close | **Back + Start** (Share + Options) | **F1** (**fn+F1** on a MacBook) or **Cmd+,** |
| Choose a section | up / down, then **A** | arrows, then Return, or the mouse |
| Choose a setting | up / down | arrows, or the mouse |
| Change it | left / right | arrows, or click the arrows |
| Go back | **B** | Esc |
| Jump to the sections | **LB** (L1) | Q, Page Up or Shift+Tab |
| Jump to **Exit Game** and **Close Menu** | **RB** (R1) | E, Page Down or Tab |

The game gets no input while the menu is open. The game keeps running: pause it first.

The choices rise from left to right; **Off** or the original stands first. Defaults are in **bold**.

| Section | Setting | Choices | What it does |
|---|---|---|---|
| Graphics | Display mode | Window, **Full Screen** | window or whole screen; Cmd+F switches too |
| Graphics | VSync | Off, **On** | shows a picture only when the screen is ready |
| Graphics | Aspect Ratio | **16:9 (Original)**, Screen, 16:10, 21:9, 32:9 | another shape shows more of the world; nothing is stretched |
| Graphics | Resolution Scale | **1x**, 2x, 3x, 4x, 5x | draws the game with more detail; needs a restart |
| Graphics | Anti-Aliasing | **Original**, 2x, 4x | smooth edges, also in races, where the console had none; needs a restart |
| Graphics | Anisotropic Filtering | **Original**, 2x, 4x, 8x, 16x | sharper roads seen at a slant |
| Graphics | Sharpening | **Off (Original)**, 25%, 50%, 75%, 100% | crisper outlines and small text |
| Graphics | Detail Distance | **Original**, 1.5x, 2x, 3x | things keep their full detail farther away |
| Graphics | Motion Blur | Off, **On (Original)** | the smear at speed |
| Graphics | Bloom | Off, 50%, **100% (Original)**, 150%, 200% | the glow of lamps and signs |
| Graphics | Picture Look | **Original**, Warm, Cool, Classic, Vivid, Black and White | ready-made colors |
| Graphics | Brightness | -50 to +50, **+0** | lighter or darker |
| Graphics | Contrast | 50% to 150%, **100%** | difference between light and dark |
| Graphics | Gamma | 50% to 200%, **100%** | brightness of the middle tones |
| Graphics | Saturation | 0% to 200%, **100%** | how strong the colors are |
| Graphics | Warmth | -100 to +100, **+0** | towards blue or orange |
| Graphics | Frame Rate | **30 (Original)**, 60 | pictures a second; the race runs at the same speed |
| Graphics | Show FPS | **Off**, On | pictures a second, and the slowest one in milliseconds |
| Graphics | FPS Corner | **Top left**, Top right, Bottom left, Bottom right | where these numbers stand |
| Graphics | FPS Size | Small, **Medium**, Large | how big these numbers are |
| Sound | Master Volume | 0% to **100%** | volume of the whole game |
| Sound | Mute | **Off**, On | no sound; the volume you chose stays |
| Sound | Mute in Background | **Off**, On | silence while another app is in front |
| Controls | Vibration | Off, **On** | rumble of the controller |
| Controls | Stick Dead Zone | **Original**, 5% to 25% | ignores small stick movements |
| Controls | Trigger Dead Zone | **Original**, 5% to 25% | ignores the first bit of both triggers |
| Controls | Keyboard as Controller | Off, **Without a controller**, With the first controller, As one more controller | when the keyboard plays, and as which player |
| Controls | Test controller and keys | Start test | shows what the game receives; hold **B** or press Esc to end it |
| Controls | Keyboard keys | Reset to default | puts every key back to its default |
| Other | Game files, Saves, Logs | Open | opens the folder in Finder, behind the game |
| Other | About | - | the port's version, license and credits |
| Other | All settings | Reset to default | puts every setting and key back to its default |

Not tried in the game yet: switching Display mode while you play, VSync's effect on torn pictures, Keyboard as Controller, and most FPS corners
and sizes. The proof for each row: [settings audit](settings-audit-carbon.md).

## Picture and speed

**Resolution Scale** draws the game with more detail than the original. The help text in the menu names the best step for your
display. Higher steps need much more graphics power.

| Scale | Picture size | Good for |
|---|---|---|
| 1x (original) | 1280 x 720 | the console's picture |
| 2x | 2560 x 1440 | 1440p screens |
| 3x | 3840 x 2160 | 4K screens |
| 4x | 5120 x 2880 | larger screens; tried in the menus only |
| 5x | 6400 x 3600 | needs a fast Mac; tried in a short race |

On an M1 Pro at 3x with Frame Rate 60, races, a drift race and a pursuit of the career ran at 57 to 60 pictures a second.
No other Mac was tried.

**Prepared graphics.** The installer prepares the game's graphics (shaders), so nothing has to be compiled while you play, and the first start is as quick as
any other. After an update of macOS, the game does it once more before its first menu and shows a bar. It took about 70 seconds on an M1 Pro,
and 2 to 7 minutes when the Mac was busy.

## Saving and quitting

The game saves by itself after you make an alias and answer **Yes** to autosave. The first choice of that question is No, so choose
Yes. At the next start the game loads that alias.

To quit, choose **Exit Game** in the settings menu, press **Cmd+Q** or close the window. First wait until the game no longer says that it saves.
Progress after your last save is lost.

## Files and folders

The installer accepts a disc image (`.iso` or `.xiso`) or a folder of the disc's files. Before installing you can change where the
app, the game files, the saves and the logs go. **Stop** during the installation removes what was written, except the log.

The app is in Applications. Everything else is in `~/Library/Application Support/Need for Speed Carbon/`, unless you chose other places in the installer. In
Finder: **Go > Go to Folder**. The settings menu opens the game files, saves and logs too (**Other**).

| Folder | What is inside |
|---|---|
| `saves/` | your saves. Copy this folder to back them up |
| `player/` | `settings.ini`, the choices of the settings menu |
| `game/` | the files from your disc |
| `logs/` | logs of the game and the installer |
| `cache/` | prepared graphics and the game's cache; made again when missing |
| `install.json`, `paths.ini` | where everything was installed. The game and the installer read them: do not delete them |

## Update and remove

**Update:** download the new installer, open it and choose **Rebuild**. It does not ask for the disc again. Saves and settings
stay. An installer of the same version shows **Reinstall** instead.

**Remove:** open the installer and choose **Remove**. Your saves and settings stay unless you tick **Also delete my saves and settings**.

After installing you can delete the `.dmg` file and the installer. Keep your disc image: a new installation needs it. Keep a way to get the installer again: you
need it to update or remove the game.
