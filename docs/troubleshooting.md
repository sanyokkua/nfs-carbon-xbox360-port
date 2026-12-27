# Troubleshooting

## Installing

| Problem | What to do |
|---|---|
| macOS says the installer cannot be opened | Allow it once: see [macOS blocks the installer](#macos-blocks-the-installer) |
| macOS says the file is damaged | Delete it and download it again from [Releases](https://github.com/sanyokkua/nfs-carbon-xbox360-port/releases/latest) |
| Command Line Tools are missing | Open Terminal, type `xcode-select --install`, wait until it finishes, press **Try again** in the installer |
| The installer refuses your disc image | It must be a supported version: see "Supported discs" in the [game notes](games/carbon.md#supported-discs) |
| Not enough disk space | Free the amount the installer asks for. Part of it is needed only while installing |
| The installer says to quit the game first | Quit the game. If the installer does not go on by itself, press **Remove** or **Try again** |
| The installation stops with an error | Try once more. If it stops again, report it with the installer's log (below) |

### macOS blocks the installer

The installer is not checked by Apple, so macOS blocks it the first time. Do this only with a file from this project's
[Releases](https://github.com/sanyokkua/nfs-carbon-xbox360-port/releases/latest) page. The picture is an example: your installer has another name.

1. Open the installer once and close the message with **Done**.
2. Open **System Settings > Privacy & Security** and scroll down to **Security**. Click **Open Anyway** next to the installer's name.

   <img src="screenshots/macos/1-privacy-and-security.webp" width="480" alt="The Security section of Privacy & Security, with Open Anyway next to the blocked installer">

3. macOS asks once more. Click **Open Anyway**.

   <img src="screenshots/macos/2-open-anyway.webp" width="260" alt="macOS asks whether to open the installer, with the buttons Open Anyway and Done">

4. Confirm with Touch ID or your Mac password. The installer opens, and macOS does not ask for this copy again.

   <img src="screenshots/macos/3-touch-id-or-password.webp" width="260" alt="macOS asks for Touch ID or an administrator's password">

You do not need to change **Allow applications from**.

## Playing

| Problem | What to do |
|---|---|
| The game shows "Preparing the graphics" at the start | Wait. The installer has done this already, but after an update of macOS it is needed once more. It took about 70 seconds on an M1 Pro, and 2 to 7 minutes when the Mac was busy. The next start is quick |
| The game runs slowly | Lower **Resolution Scale** in the settings menu, or set **Frame Rate** to 30 |
| The controller does nothing | Check it in the settings menu: **Controls > Test controller and keys** |
| The settings menu does not open with F1 | On a MacBook press **fn+F1**, or use **Cmd+,** |
| Your progress is gone after a restart | Answer **Yes** to autosave when you make your alias |
| A setting made things worse | **Other > All settings > Reset to default** |

## Known issues

| What you see | When | What to do |
|---|---|---|
| Pictures come a little early or late, for seconds or minutes | Frame Rate 60 on a 120 Hz screen. In races of 90 to 110 seconds at 3x, 87 to 100 % of the pictures came evenly; in 18 minutes of the career, 56 to 100 % from minute to minute, menus and loading included | Set **Frame Rate** to 30 if it disturbs you |
| A movie keeps its old place on the screen | you change Aspect Ratio while it plays | Nothing: the next movie is right |
| The outer sides stay bright while the rest goes dark | the game asks a question or saves, at 32:9 | Nothing: only the look, not at 21:9 |
| Online play does not work | Quick Match, Custom Match, Pursuit Tag | Play offline or in split screen |
| The installer refuses the standard edition and other regions | at install | Only the USA Collector's Edition works |

**Not tested:**

- the career after its first races, and Autosculpt;
- a split screen race to its end: it was driven for one lap;
- the map cursor at 60 pictures a second;
- movie sound and picture in step;
- tearing with VSync off;
- a race at Resolution Scale 4x, and the speed at 5x;
- the installer's window step by step, and **Remove** with the saves ticked;
- any Mac other than one with an M1 Pro.

## Logs and reports

1. Write down what you did, what you expected and what happened.
2. Open the logs: settings menu, **Other > Logs**. The game's log is `carbon.log`; earlier runs end in `.1` to `.5`. The installer
   writes a file named `install-` with the date and time.
3. Open an [issue](https://github.com/sanyokkua/nfs-carbon-xbox360-port/issues) with the game, the port's version, your Mac, the macOS
   version, a screenshot and the log.

Read the log before you attach it: it can contain folder names of your Mac. Never attach game files.
