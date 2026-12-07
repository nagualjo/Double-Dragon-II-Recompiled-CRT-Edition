Double Dragon II CRT
====================
Double Dragon II Recompiled - CRT Edition 2.0


WHAT THIS IS
------------
A native PC port of Double Dragon II: The Revenge (NES, USA Rev 1),
built with NESRecomp. The game's 6502 program is statically recompiled
to C, and the engine reproduces the NES hardware cycle by cycle.

This is not a general-purpose emulator and not a source port. The ROM is
NOT included: you must supply your own legally obtained dump of
Double Dragon II - The Revenge (USA) (Rev 1).


CONTENTS
--------
Double Dragon II CRT.exe
SDL2.dll
libc++.dll
libunwind.dll
libwinpthread-1.dll
assets\          Shaders and runtime assets
licenses\        Licenses for this program and third-party components
README.txt       This file

Keep every file and folder together. The executable needs the DLLs and
the assets folder beside it. Do not run the game from inside the ZIP.


QUICK START
-----------
1. Extract the whole folder somewhere writable (for example, Documents
   or a games folder). Do not run it from inside the ZIP.
2. Double-click "Double Dragon II CRT.exe".
3. The first time, select your USA Rev 1 ROM. The launcher verifies the
   image and refuses to start if it is not the correct one.
4. Press PLAY.

If Windows SmartScreen warns about an unknown publisher, click
"More info", then "Run anyway".

Settings are stored in config.ini beside the executable. Save states are
stored in the saves folder beside the executable. Shader presets are
staged to assets\shaders.


FEATURES AT A GLANCE
--------------------
- Camera smoothing: Off, Scenery only or Scenery and characters.
- Character glide between the game's 30 Hz positions.
- 60, 120, 180 or 240 host pictures per second.
- No sprite flicker and a steady HUD line.
- Edge crop: Off, Standard, More or Custom.
- Four CRT shaders: Crt Fast, Crt Soft, Crt Warm and Crt Sharp.
- Twelve save-state slots (F7) and a rewind browser (F8).
- Fast-forward, fullscreen and screenshots.
- Two local players, with keyboard and controller bindings.
- Launcher settings for display, audio and controls.

The presentation features change only what is displayed. They do not
patch the ROM or change game logic. The NES still runs at its native
NTSC rate of 60.0988 frames per second.


LAUNCHER SETTINGS
-----------------
The launcher opens on the Dashboard.

  Dashboard ..... Select or change the ROM. The image is verified before
                  play, and PLAY is refused if it does not match.
  Display ....... Shader, fullscreen, integer scaling and VSync.
  Audio ......... Volume.
  Controller .... Keyboard and controller bindings for both players.

Shader selection is explained below. The other settings are saved in
config.ini and restored on later launches.


HOW TO CHANGE THE MAIN SETTINGS
-------------------------------
Pictures per second .. Escape/RB -> Smooth scrolling -> Pictures per second
Character glide ...... Escape/RB -> Smooth scrolling -> Character glide
Camera smoothing ..... Escape/RB -> Smooth scrolling -> Camera smoothing
No sprite flicker .... Escape/RB -> Picture -> No sprite flicker
Steady HUD line ...... Escape/RB -> Picture -> Steady HUD line
Edge crop ............ Escape/RB -> Picture -> Edge crop
CRT shader ........... Launcher -> Settings -> Display -> Shader
Fullscreen/VSync ..... Launcher -> Settings -> Display
Volume ............... Launcher -> Settings -> Audio
Controls ............. Launcher -> Controller

The launcher is the window that opens before the game. The runtime menu
opens with Escape or the controller's right shoulder button (RB).


DEFAULT CONTROLS
----------------
Action                  Keyboard            Controller
--------------------------------------------------------------------
Move                    Arrow keys          D-pad or left stick
A                       Z                   A
B                       X                   X
Select                  \                   Back
Start                   Enter               Start
Runtime menu            Escape              RB (right shoulder)
Save-state browser      F7                  Back + L3
Rewind browser          F8                  Back + R3
Fast-forward (hold)     Tab                 RT
Fullscreen              F11                 -
Screenshot              F12                 -

Player 2 is unbound on the keyboard by default. Connect a second
controller or assign keyboard keys in the launcher's Controller page.


RUNTIME MENU - ESCAPE OR RB
---------------------------
Open the menu with Escape or the controller's right shoulder button.
Changes apply immediately and are saved in config.ini.

The rows below are specific to this port:

Smooth scrolling
  Camera smoothing
      Off / Scenery only (default) / Scenery and characters.
      Glides the playfield between the game's coarse camera steps.
      "Scenery and characters" also smooths the characters.

  Character glide
      On/off (default On).
      Moves Billy, Jimmy and enemies between the game's 30 Hz positions.
      It never draws them ahead of the game and stays at most one 30 Hz
      update behind. It also draws every sprite, so it removes flicker
      on its own.

  Pictures per second
      60 (off) / 120 / 180 / 240 host pictures per second.
      This is a display rate, not game speed. The NES machine still runs
      at its native NTSC rate of 60.0988 frames per second. At 240, the
      host presents about three additional pictures between machine
      frames. Use a value that matches your monitor's refresh rate.

Picture
  No sprite flicker
      On/off (default On).
      Draws every sprite every frame in one fixed order instead of the
      NES's eight-per-line limit. Forced on while Character glide is on.

  Steady HUD line
      On/off (default On).
      Stops the black notch above the HUD from shaking.

  Edge crop
      Off / Standard (default) / More / Custom.
      Hides the screen edges where the NES draws scrolling garbage.
      Standard crops 8 px from the top and sides and 10 px from the
      bottom. More crops 12 px. Custom uses the OverscanTop,
      OverscanBottom, OverscanLeft and OverscanRight values in
      config.ini.

The menu also includes NESRecomp's Graphics, Audio, Controls and System
sections.


DISPLAY SHADERS - LAUNCHER
--------------------------
Shaders are selected in the launcher, not in the runtime menu:

  Settings -> Display -> Shader

  None ....... Default SDL presentation.
  Crt Fast ... Fast scanlines, RGB mask and a little glow.
  Crt Soft ... Wider phosphor blur, gentle scanlines and a warm tint.
  Crt Warm ... Composite-style chroma bleed with a warm white point.
  Crt Sharp .. Hard pixels, thin high-contrast scanlines and a fine mask.

The selection is saved in config.ini under [Display] Shader and restored
on later launches. Browse selects a custom .glsl or .glslp file. Folder
opens assets\shaders. Clear returns to None.

A missing preset, or a renderer without desktop OpenGL 3.3, falls back to
SDL output. Screenshots and menu overlays are not filtered.

Suggested starting points:
  1080p / 60 Hz ........ Crt Sharp or Crt Fast
  High-refresh monitor . 120, 180 or 240 pictures per second + Crt Fast
  Softer look .......... Crt Soft
  Composite look ....... Crt Warm
  Maximum sharpness .... Crt Sharp


SAVE STATES, REWIND AND CAPTURES
--------------------------------
F7 opens the 12-slot save-state browser.
F8 opens the rewind browser.
Save states live in the saves folder beside the executable.

Hold Tab (or RT) for fast-forward.
F11 toggles fullscreen.
F12 saves a screenshot.


SETTINGS FILE - CONFIG.INI
--------------------------
config.ini is created beside the executable. The main keys are:

  [Display] Shader = assets/shaders/crt-fast.glslp
      Selected CRT preset. Empty for None, or a path to a custom
      .glsl/.glslp file.

  [Display] Fullscreen = 0/1/2
  [Display] IntegerScale = 0/1
  [Display] VSync = 0/1
  [Audio] Enabled = 0/1
  [Audio] Volume = 0-100

  [Game] SmoothCamera = 0/1/2
      0 off, 1 scenery only, 2 scenery and characters.
  [Game] CharSmooth = 0/1
      Character glide off/on.
  [Game] PresentRate = 60/120/180/240
      Host pictures per second.
  [Game] PresentScale = 1-6
      Internal picture scale.
  [Game] NoSpriteLimit = 0/1
      Draw every sprite instead of the NES eight-per-line limit.
  [Game] HudSplitFix = 0/1
      Steady HUD line.
  [Game] SmoothMargin = 1-12
      Camera smoothing margin in pixels.
  [Game] SmoothEase = 0/1
      Ease the camera's speed in and out.
  [Game] OverscanTop = pixels
  [Game] OverscanBottom = pixels
  [Game] OverscanLeft = pixels
  [Game] OverscanRight = pixels

Edit the file only while the game is closed. Delete config.ini to return
to the defaults. The launcher rewrites the file when settings change.


COMMAND-LINE OPTIONS
--------------------
These options apply to a single run and are not written back to
config.ini:

  --smooth <0-2>          Camera smoothing: 0 off, 1 scenery only,
                          2 scenery and characters.
  --char-smooth <0-1>     Character glide.
  --present-rate <N>      Host pictures per second. 0 presents one picture
                          per machine frame.
  --present-scale <K>     Internal picture scale, 1-6 (default 4).
  --no-sprite-limit <0-1> Draw the sprites the eight-per-line limit drops.
  --hud-split-fix <0-1>   Steady HUD line.
  --overscan <T,B,L,R>    Crop top, bottom, left and right pixels.
  --smooth-margin <N>     Smoothing margin in pixels, 1-12 (default 3).
  --smooth-ease <0-1>     Ease the camera's speed in and out.

A ROM path may also be supplied as the first non-option argument.

Example:
  "Double Dragon II CRT.exe" --present-rate 120 --smooth 2 --char-smooth 1


TROUBLESHOOTING
---------------
SmartScreen warning
  Click "More info", then "Run anyway".

"ROM does not match" or the game refuses to start
  Use a dump of Double Dragon II - The Revenge (USA) (Rev 1). Other
  regions and revisions are not supported by this port.

No shader, black screen or graphical glitches
  Choose None in Settings -> Display -> Shader. CRT shaders require
  desktop OpenGL 3.3.

Controller not detected
  Connect the controller before starting the game, then rebind it in the
  launcher's Controller page.

Settings or saves are not kept
  Make sure the game folder is writable and is not inside the ZIP or a
  read-only location.

High-refresh monitor looks uneven
  Set Pictures per second to 120, 180 or 240 to match the display, and
  enable VSync in the launcher.

Game runs too fast or too slow
  Pictures per second changes presentation only. The NES machine rate is
  fixed at 60.0988 Hz. Check that VSync is enabled and that the display
  is running at its native refresh rate.


ROM AND LEGAL
-------------
No ROM or original game data is included. You must supply a legally
obtained dump of Double Dragon II - The Revenge (USA) (Rev 1).

Double Dragon II: The Revenge is (c) Technos Japan / Arc System Works.
This is an unofficial fan project, not affiliated with or endorsed by
the rights holders.

Original code and shader presets are licensed under the PolyForm
Noncommercial License 1.0.0. Commercial use is not licensed.
Licenses for this program and its parts are in the licenses folder.


PROJECT
-------
Project page, recommended settings, downloads and source code:
https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition

Release downloads:
https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/releases

Built with NESRecomp and recomp-ui by Matthew Stanley (mstan).
