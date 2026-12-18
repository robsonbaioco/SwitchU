<div align="center">
    <h1>SwitchU</h1>
    <p>A Wii U-style custom home menu replacement for Nintendo Switch</p>
    <p><i>Fork of <a href="https://github.com/ncarvalho99/SwitchU">ncarvalho99/SwitchU</a>, itself a fork of <a href="https://github.com/PoloNX/SwitchU">PoloNX/SwitchU</a>, whose work this is built on.</i></p>
</div>

<p align="center">
  <a rel="LICENSE" href="https://github.com/robsonbaioco/SwitchU/blob/master/LICENSE">
    <img src="https://img.shields.io/static/v1?label=license&message=GPLV3&labelColor=111111&color=0057da&style=for-the-badge" alt="License">
  </a>
  <a rel="VERSION" href="https://github.com/robsonbaioco/SwitchU/releases/latest">
    <img src="https://img.shields.io/github/v/release/robsonbaioco/SwitchU?labelColor=111111&color=06f&style=for-the-badge" alt="Version">
  </a>
  <a rel="BUILD" href="https://github.com/robsonbaioco/SwitchU/actions">
      <img src="https://img.shields.io/github/actions/workflow/status/robsonbaioco/SwitchU/switch.yml?branch=master&labelColor=111111&color=06f&style=for-the-badge" alt="Build">
  </a>
</p>

---

- [Features](#features)
- [Screenshots](#screenshots)
- [Installing](#installing)
- [How to build](#how-to-build)
- [Transition performance audit](#transition-performance-audit)
- [Known issues](#known-issues)
- [Help me](#help-me)
- [Credits](#credits)
- [License](#license)

## Features

### The home menu

- A Wii U-style grid over an animated background, with pages, a configurable
  layout (3–8 columns, 2–5 rows) and drag-to-reorder edit mode, in which an
  icon can be dropped on any empty slot of any page.
- Games launch through a daemon that replaces qlaunch, so the menu is a real
  home menu: HOME returns to it, a suspended game resumes, and the console
  sleeps, restarts and shuts down from it.
- Coming back from a game is immediate: the menu shows the screen you left
  while it rebuilds behind it, on the same page, folder and focus. A suspended
  game resumes with a short fade rather than the full launch animation.
- Animated in the Wii U manner: tiles wiggle while one is being moved and the
  moved icon glides into place, folders zoom out of their tile and back into it,
  and page changes and the switch to the single-row view are animated.
- **Nine views** cycled on **−** (full selector in SwitchU Menu > Options):
  the grid; a **single-row view** — one large icon with its neighbours either
  side, the game's hero art filling the screen behind it and its logo above the
  row, a carousel that wraps in both directions, skips empty slots, and repeats
  while ZL, ZR or the d-pad is held; **Flow**, **Shelf** and **Deck**, three 3D
  rows of game cases that wear SteamGridDB vertical covers when a personal API
  key is set; **Cover**, one fullscreen cover at a time; **XMB**, the PSP/PS3
  cross-media bar; **List (Niagara)**, a vertical list with a details card and
  a synopsis from the nlib API; and **Metro**, a live-tile wall where **Y**
  cycles a tile between 1×1, 2×1 and 2×2. Ported from
  [OmniLaunch](https://github.com/ncarvalho99/omnilaunch), untested on a
  console as of 2.11.0.
- Sorting on **R**: your own arrangement, A–Z, recently played,
  **favorites** first, and **most played**, ordered by the play time the
  console itself records. In the most
  played view each icon carries its hours. The grid remembers the page you were
  on per title rather than per page number, so it lands in the right place after
  being rebuilt at a different width. The single-row view keeps your own
  arrangement instead, so R does nothing there.

### From ncarvalho99's 2.6.x

2.6.0 brings in the features ncarvalho99 added to his fork from 2.5.0 to 2.6.4:
**favorites** and a favorites sort, a **Quick Settings** panel, a daily
**Activity Log**, an **Atmosphere cheat manager** in each game's dossier,
**WaraWara Plaza**, a **custom soundtrack** from your own music folder with a
**Multimedia Center** and a music shop, page auto-flip while holding the d-pad,
page deletion on ZL, folders that move across empty slots, clock sync over the
internet at boot, and names for game updates that store them compressed. What
depended on his servers was left out or given a public fallback; see
[Known issues](#known-issues).

### Folders

- Group software into folders with a name, a colour and their own pages. Games
  and homebrew mix freely.
- The tile shows up to nine of the icons inside it, on clear glass, in a grid
  that follows how many members there are. That is the **Classic** style; six
  others (Simple, Minimal, Tab, Ring, Manila, Label) and a **Show cover** option
  that puts the first game on the tile are in the folder options, for every
  folder at once.
- Inside a folder, dropping a game on another swaps the two, and a tap outside
  the icons closes the folder.
- **+** on a title files it into a folder. Inside an open folder, **R** takes
  the focused title straight back out, and **↑** reaches the folder's name to
  rename it.

### Widgets

- Tiles that are not software: a clock, console and Joy-Con battery, the last
  game you played, recent playtime, a pinned image and a random screenshot.
- 1x1 and 2x1 sizes, placed and moved like any other tile.

### Per-game panel

Pressing **+** on a game opens its panel:

- **Details** — a dossier with the description, genre, developer, release date
  and reviews, fetched from a metadata service. Only for native applications;
  homebrew and ports get a smaller menu instead of an empty dossier.
- **Gallery** — covers and backgrounds from SteamGridDB, picked on the console
  and stored per game, independent of the theme.
- **Mods** — enables, disables and removes LayeredFS content under
  `atmosphere/contents/<titleId>`, one mod at a time rather than treating the
  whole folder as opaque.
- **Delete software** — removes the title *and* what it left on the card:
  `atmosphere/contents`, the older `atmosphere/titles`, the SX OS layout and the
  launcher's own artwork caches. The folders are named before you confirm, and a
  progress bar runs while they go. A port installed by hand is removed too,
  which the system's own uninstall leaves behind.

### Artwork

- SteamGridDB heroes and logos behind the menu, scanned for the whole library or
  chosen title by title. Their options -- on or off, how opaque the artwork is,
  the API key and the library scan -- are in the **SteamGridDB** tab of the
  SwitchU menu.
- **No API key needed.** Searches, heroes and grids go through the service
  ncarvalho99 runs for the SwitchU forks. A personal key is still accepted and
  additionally unlocks logos.

### Themes

- Five tabs: **Installed**, **Static Themes**, **Animated Themes**, **Options**
  and **Update**.
- **Automatic Theme**, in Options, switches between a day theme and a night
  theme at fixed hours or at sunrise and sunset. The sun times need a rough
  location, which the console asks ip-api.com for once, from its public IP, and
  only when that mode is chosen.
- Animated themes are frame sequences compressed as BC1/BC7 and sampled by the
  GPU without unpacking, read a few frames per rendered frame so the menu opens
  immediately and the rest arrives while it is already in your hands.
- The catalogue says what each theme costs to download and what it occupies once
  unpacked, per theme and as a total, and marks the ones already installed.
- L and R turn the page anywhere in the catalogue.
- **Options** tunes the look directly: glass sharpness, background blur,
  background animation speed, grid columns and rows, menu music and volumes.
- Making one is a folder with a `theme.json` in it, copied to the card
  (`switch/SwitchU/themes/`, next to the Theme Shop's `config/SwitchU/themes/`) --
  colours, the drifting shapes behind the grid, a wallpaper, fonts, icons and
  sounds. [docs/themes.md](docs/themes.md) is the guide, and
  [docs/example-theme](docs/example-theme) a skeleton that works as it is.

### Settings

- **System** — SwitchU's own language, firmware and Atmosphère versions, EmuNAND
  state, nickname, timezone and clock sync.
- **Internet**, **Bluetooth** (real pairing and connection, not just a saved
  flag), **Audio**, **Display**, **Storage**, **Sleep** and **Controllers**,
  including a **controller test** for sticks, buttons and the touch screen.
- An **on-screen keyboard** for every text field, with accented characters, a
  symbols page and touch. The system keyboard cannot be used from a menu that
  runs as a library applet, so SwitchU draws its own.

### Updating itself

- The Update tab shows the installed version, what the last check found and what
  changed. The notes for the installed build ship with it, so the tab answers
  before it has spoken to anyone.
- GitHub is checked once a day, and there is a button to check immediately.
- An accepted update is downloaded, checked against the published size and
  inspected path by path; the daemon puts the files in place at the next boot,
  before the menu exists, because a running menu cannot replace the font and
  binaries it is holding open. **That first boot takes about half a minute
  longer.**

### Accessibility and languages

- Voice guidance through eSpeak NG, reading the focused item, its role and its
  position, with a configurable speech rate.
- Eight languages: English, Portuguese, Spanish, French, German, Italian, Dutch
  and Russian. Changing SwitchU's language applies immediately, without a
  restart, and is separate from the console's own setting.

## Screenshots

![](./screenshots/1.jpg)

<details>
  <summary><b>More screenshots</b></summary>

![](./screenshots/2.jpg)
![](./screenshots/3.jpg)
![](./screenshots/4.jpg)
![](./screenshots/5.jpg)
![](./screenshots/6.jpg)
![](./screenshots/7.jpg)
![](./screenshots/8.jpg)
![](./screenshots/9.jpg)
![](./screenshots/10.jpg)
![](./screenshots/11.jpg)
![](./screenshots/12.jpg)
![](./screenshots/13.jpg)
![](./screenshots/14.jpg)
![](./screenshots/15.jpg)
![](./screenshots/16.jpg)
![](./screenshots/17.jpg)
![](./screenshots/18.jpg)
![](./screenshots/19.jpg)
![](./screenshots/20.jpg)
![](./screenshots/21.jpg)
![](./screenshots/22.jpg)
![](./screenshots/23.jpg)
![](./screenshots/24.jpg)
![](./screenshots/25.jpg)
![](./screenshots/26.jpg)
![](./screenshots/27.jpg)
![](./screenshots/28.jpg)
![](./screenshots/29.jpg)
![](./screenshots/30.jpg)

</details>

## Installing

Download the archive from the [latest release](https://github.com/robsonbaioco/SwitchU/releases/latest)
and copy `atmosphere` and `switch` to the root of the microSD card, replacing
what is there. Restart the console.

Updating from an older build works the same way. Nothing is deleted that the
launcher does not own: your themes, artwork and settings live under
`config/SwitchU` and are left alone.

> **Updating Atmosphere or the firmware with a pack** (the CNX Pack and its CNX
> Updater, and the like) can switch SwitchU off and erase its settings:
>
> - SwitchU replaces the HOME menu through
>   `atmosphere/contents/0100000000001000/exefs.nsp`, the folder a HOME menu
>   theme uses. Before a firmware update the CNX Updater offers only to delete
>   that folder or to cancel, so the console comes back on Nintendo's HOME menu
>   and SwitchU Manager reports "SwitchU state unavailable". Open the Manager
>   and choose **Update** or **Repair installation** (from 2.5.8 on), or copy
>   that one file from the release archive back to the card, and restart.
> - A **clean install** deletes every folder at the root of the card except a
>   few, `config/SwitchU` among the ones deleted: settings, the SteamGridDB key,
>   folders and game order, themes and artwork. From 2.5.9 on, SwitchU keeps a
>   copy of that folder in `backup/SwitchU`, which clean installs leave alone,
>   and puts it back at the first boot that finds the configuration missing.
>   Before 2.5.9, copy `config/SwitchU` to a computer before the update.

## How to build

### Requirements

- [devkitPro](https://devkitpro.org/wiki/Getting_Started)
- [Xmake](https://xmake.io/#/)

### Clone

```bash
git clone --recursive https://github.com/robsonbaioco/SwitchU
cd SwitchU
```

### Build (production daemon + external menu mode)

```bash
xmake f -p cross --toolchain=devkita64 --homebrew=n --backend=deko3d
xmake
```

### Build (homebrew .nro mode)

```bash
xmake f -p cross --toolchain=devkita64 --homebrew=y --backend=deko3d
xmake
```

### Clean

```bash
xmake clean
```

Build outputs are generated under `build/cross/aarch64/<mode>/`.

### Local Windows build with Docker

The reproducible local environment is defined in `tools/Dockerfile.build`; it
pins the devkitPro base image used to make SwitchU. After installing Docker
Desktop, create it once and then build the installable sysmodule archive:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\build-image.ps1 -PullBase
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\build-local.ps1 -Mode release -Variant sysmodule
```

The resulting archive is `artifacts/SwitchU-sysmodule-release.zip`. When the
Switch microSD card is connected, pass its drive letter with `-ConsoleDrive`
(`E:` by default): a successful sysmodule build copies `atmosphere` and `switch`
to it and verifies the main binaries by SHA-256. Use `-SkipConsoleDeploy` to
keep a build local. Read hardware logs directly with:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\read-console-logs.ps1
```

## Transition performance

Raw-tick hardware traces of launch and HOME-return can be summarized with
[`tools/analyze-transition-traces.ps1`](./tools/analyze-transition-traces.ps1).

## Known issues

As of 2.17.0. Each one is tracked as an issue with what is known so far and what
it would take to close it.

- **Play time can count the time the console sleeps.** Three games (all
  unofficial ports so far) gained 27 to 166 hours while the console slept with
  them open. The likely cause is that SwitchU puts the console to sleep without
  taking focus from the game. 2.17.0 logs whether the system counts the sleep
  (`[playtime-trace]`); the fix comes after that result. Hours already counted
  stay in the system's records.
- **The menu runs at about 15 fps in handheld mode with the GPU at 230 MHz.**
  It reaches 30 fps at 460 MHz. If a sys-clk profile lowers HOME's GPU clock,
  that is the likely cause; from 2.17.0 Send logs includes the sys-clk settings.

- **A CNX pack update erases SwitchU's settings and turns the launcher off.**
  The pack empties `/config` and deletes the HOME override on purpose. The
  settings come back from `/backup/SwitchU` on the next boot (from 2.16.1
  behind a progress screen; on 2.16.0 and earlier the console sat on a black
  screen for minutes, so let it finish), but the launcher has to be turned back
  on in SwitchU Manager. Keeping launchers across pack updates was suggested at
  [CostelaCNX/CNX#286](https://github.com/CostelaCNX/CNX/issues/286); the
  maintainer closed it, offering to look into it with no commitment. The
  restore screen has not run on a console yet.

- **Sleep may only turn the screen off.** With SwitchU, the console has seemed
  to stay awake behind a dark screen. 2.16.0 has the menu pause its music and
  stop drawing before sleep (the PoloNX handoff the fork lacked) and logs, on
  every wake, whether the console really slept and how fast the battery
  dropped. If sleep still looks wrong, sleep for ten minutes or more, wake it
  and send the logs from Settings > System.
- **The 2.16.0 port has not run on a console.** Sideways Joy-Cons, the live
  dock resize (handheld is now 1280x720), the 30 fps idle rate, music resume,
  lock screen transitions, manual themes and the battery widget were merged by
  hand into the fork's own code (both build variants compile). Music resume
  can be turned off in Theme Shop > Sounds.

- **2.11.0 and 2.12.0 cannot update themselves.** Their menu lost
  internet access (Theme Shop, update check, Send logs) to the clock sync
  holding the socket service; 2.12.1 fixed that, but the broken updater cannot
  fetch the fix. Update from SwitchU Manager in the Homebrew Menu, or copy the
  zip to the SD card.
- **On 2.13.0 to 2.13.3, a game set to play offline keeps the menu offline
  while it is suspended.** The wireless only came back when the game closed,
  so the update check fails with it suspended. Close that game first, then
  update; 2.14.0 gives the wireless back on HOME.
- **The menu closed by itself three times in a row once** (2.13.2, a game
  suspended, right after an overlay opened). Its log just stops, which points
  at the GPU, and Atmosphère's own reports are the evidence that is missing:
  from 2.14.0 Send logs includes the newest of them. From 2.16.2 a GPU queue
  fault makes the menu exit cleanly (logged as `[gpu-fault]`) and the daemon
  relaunches it even with a game suspended; neither has run on a console yet.
  If it happens to you, send the logs.
- **2.15.0 hangs on a black screen on consoles without Frame Tap.** Fixed in
  2.15.1; the boot guard now also ends a menu that never draws its first frame.
  Hold Power for 12 seconds and copy the 2.15.1 zip to the SD card from a
  computer.
- **The 2.15.0 port from PoloNX has barely run on a console.** Posters in the
  single row, folder previews, icon packs, the reorganized Theme Shop, the
  new tile sizes and Battery Saver were merged by hand into the fork's own
  code (both build variants compile). If HOME misbehaves, switch the posters
  off in SwitchU Menu > SteamGridDB, press Minus to go back to the Grid, and
  send the logs.
- **Most of 2.11.0 to 2.14.0 is still untested on a console.** The first
  console logs of 2.12.0 show the menu starting, the clock sync and the
  connection applet working, and those of 2.13.2 waking from sleep, the
  vibration test and offline play switching the wireless; the nine launcher views, safe mode, the update
  rollback, the new Settings (timezone, console language, live audio,
  underscan), the theme cleanup, the memory work and offline play all compile and follow the
  sources they were ported from, but have not been exercised yet. The Grid
  view is always one Minus press away if a view misbehaves, and safe mode
  itself is the recovery if the menu stops starting. Wi-Fi, auto-sleep and the
  old-theme case log everything they need
  ([#1](https://github.com/robsonbaioco/SwitchU/issues/1),
  [#3](https://github.com/robsonbaioco/SwitchU/issues/3)): after testing, send
  the logs from Settings > System.
- **Parts of Settings are still missing**
  ([#1](https://github.com/robsonbaioco/SwitchU/issues/1)). The timezone is
  editable from 2.11.0, and the console language, the live TV audio format and
  the TV screen size (underscan) from 2.12.0. Users, parental controls, data
  management, system update and the connection test are not there at all. There
  is no shortcut for them either: on a retail console the stock System Settings
  live inside the HOME menu that SwitchU replaces, so each one has to be built
  against its own system service.
- **Memory is tight with many sysmodules running**
  ([#2](https://github.com/robsonbaioco/SwitchU/issues/2)). The System pool,
  shared by every sysmodule on the card, sits at 221 of its 232 MB with about
  ten megabytes free, while the pool the menu itself runs in has hundreds free.
  Forty-four samples from a console over two days, docked and handheld, with and
  without a game running, put it at that same figure every time. So this is not
  something the menu can fix by using less; what is in SwitchU's hands is the
  daemon. Its heap's high-water mark, logged since 2.5.6, never passed 8 KB in
  45 samples from 2.13.0, game launches and an update install included, so
  2.13.2 cuts the heap from 8 MB to 2 MB (the smallest size Horizon accepts above zero is one 2 MB step; 2.13.1 tried 1 MB and did not boot) and gives 6 MB back to that pool. Four days of 2.13.2 logs put the high-water mark at 8 KB of those 2 MB, so the daemon is as small as Horizon allows.
  Meanwhile the System tab shows the
  pool's free space and the sysmodules started at boot, which is the place to
  look when a game fails to start.
- **Half of a Joy-Con pair cannot press anything.** A Joy-Con the console
  still holds as half of a pair is reported in its upright layout however you
  hold it, so a left one has a d-pad and a stick and no action buttons at all.
  The console's own menu behaves the same way. Register it as a player of its
  own in Change Grip/Order -- SL+SR -- and from 2.5.5 on it works held
  sideways, its four direction buttons standing in for A/B/X/Y.
- **A firmware update through the CNX Updater switches SwitchU off.** It treats
  SwitchU's folder in `atmosphere/contents` as a HOME menu theme and deletes it
  before updating, with no way to keep it and go on. The console then boots
  into Nintendo's HOME menu, and SwitchU Manager says the override was not
  found; its **Update** or **Repair installation** (from 2.5.8 on) puts it
  back. A clean install deletes `config/SwitchU` as well, which SwitchU restores
  from `backup/SwitchU` from 2.5.9 on. See [Installing](#installing).
- **ncarvalho99's online services are closed to this fork.** Since
  2026-09-21 his servers answer only his own builds. From 2.6.0 the dossier
  gets its details on the console instead: description, publisher, release
  date, genres and screenshots from the nlib title API, with no key; the
  **metascore** (RAWG) and **time to beat** (IGDB) need keys of your own, set
  in the SwitchU menu > SteamGridDB > Game details (under Settings before
  2.9.0). There is no user score any more.
  The dossier's **Gallery** tab and SteamGridDB **without** a
  personal key still depend on him and do not work. From 2.13.0 the Theme Shop
  reads his public GitHub mirror (8 themes) instead of his server, which lists
  about sixty but refuses every download. The music shop searches
  and downloads through public YouTube fallbacks, which can break without
  notice; `tools/switchu_ytdl_service.py` can be self-hosted and set as
  `ytdlBackendUrl` in `config/SwitchU/config.json`.
- **A restart from the power menu ended on a black screen once.** Seen a single
  time and not reproduced; restarting again worked. ncarvalho99 reports the same
  on unpatched consoles with AutoRCM and changed how his build restarts; this
  fork keeps its restart path, the one that stopped the SD card corruption, and
  from 2.9.0 writes a `[power] request` line to `daemon.log` before powering
  down. If it happens to you, that log is what to send.
- **The menu came back slow after a long session in an application once.** It
  drew three times slower and stayed that way until a restart, which is what a
  CPU boost left on by the application looks like. From 2.10.0 the daemon asks
  for the normal mode when an application closes and writes `[perf-config]`
  lines to `daemon.log`. Not confirmed on a console yet: if it happens to you
  on 2.10.0 or later, send the logs.
- **A title with no name of its own shows its title id** only when nothing can
  name it. Some releases -- downgraded builds in particular -- carry no usable
  name; from 2.6.0 such titles are named from a built-in table of well-known
  games or, once per title, from the nlib title API, which also makes the
  SteamGridDB search work. Renaming the game from its dossier still wins over
  both.
- **Rebuilding names and icons takes minutes.** Reading a title's name and icon
  from the console costs about a second, so a full library is a few minutes of
  work. Only "Rebuild names and icons" pays that; the ordinary reload does not.
- **Play time counts every profile on the console**, not only the one in use, so
  the figure on the grid can be larger than the one the system's own play
  activity shows for you.
- **A theme deleted before v1.1.0+fork.11 left its folder on the card**
  ([#3](https://github.com/robsonbaioco/SwitchU/issues/3)). That folder should
  come back in the Installed list and delete correctly now, which is still to be
  confirmed on a console. Folders left behind by an interrupted install are swept
  automatically from 2.5.2 on.

## Help me

If you want to help, open an issue when you find a bug and open a pull request
if you have a fix. Reports that come with the logs -- **Send logs to the
developer** in Settings > System from 2.10.0 on, or the files from
`config/SwitchU` -- and,
when the console crashed, the files from `atmosphere/fatal_reports` and
`atmosphere/crash_reports`, are the ones that get fixed.

## Credits

- [PoloNX](https://github.com/PoloNX) for SwitchU itself. This fork adds to his
  work and does not replace it.
- [ncarvalho99](https://github.com/ncarvalho99) for the
  [fork this one continues](https://github.com/ncarvalho99/SwitchU), whose
  2.5.0–2.6.4 features 2.6.0 brings in, and for the theme catalogue the menu
  still lists.
- [bshurikan](https://github.com/bshurikan) for the folder styles, the instant
  return to HOME and the quick resume, brought in from PoloNX's repository.
- [PtitLegume](https://github.com/PtitLegume) for the animations and the
  automatic theme, and [tomvita](https://github.com/tomvita) for the Switch 2
  Edition names, also from PoloNX's repository.
- Thanks to [Xortroll](https://github.com/Xortroll) for the help and for
  [uLaunch](https://github.com/Xortroll/uLaunch) which inspired this project a lot

## License

This project is licensed under the GNU General Public License v3.0. See the [LICENSE](https://github.com/robsonbaioco/SwitchU/blob/master/LICENSE) file for details.
