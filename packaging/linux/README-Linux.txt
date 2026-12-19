Double Dragon II CRT
====================
Double Dragon II Recompiled - CRT Edition
Linux x86_64 AppImage


WHAT THIS IS
------------
A native PC port of Double Dragon II: The Revenge (NES, USA Rev 1),
built with NESRecomp. The game's 6502 program is statically recompiled
to C, and the engine reproduces the NES hardware cycle by cycle.

This is not a general-purpose emulator and not a source port. The ROM is
NOT included: you must supply your own legally obtained dump of
Double Dragon II - The Revenge (USA) (Rev 1).


WHAT THE RELEASE CONTAINS
-------------------------
Double.Dragon.II.CRT-Linux-x86_64.AppImage
                            The game, launcher, assets and bundled SDL2
README-Linux.txt            This file

The AppImage is a single self-contained file. It also includes the
licenses under usr/share/doc/dd2recomp. The full README is provided
beside the AppImage as README-Linux.txt.

The AppImage is read-only. On first run it copies the program, assets and
libraries to ~/.local/share/DD2Recomp and runs from there, so settings
and saves persist across updates. Set DD2RECOMP_HOME to use another base
folder.


QUICK START
-----------
1. Download Double.Dragon.II.CRT-Linux-x86_64.AppImage.
2. Make it executable:
     chmod +x Double.Dragon.II.CRT-Linux-x86_64.AppImage
   Or right-click it, open Properties, Permissions, and enable
   "Allow executing file as program".
3. Run it by double-clicking it, or from a terminal:
     ./Double.Dragon.II.CRT-Linux-x86_64.AppImage
4. The first time, select your USA Rev 1 ROM. The launcher verifies the
   image and refuses to start if it is not the correct one.
5. Optional: in Mods, enable Fixed attack buttons. NES A (Z) punches
   and NES B (X) kicks backward for both local players. Use A while
   rising for the uppercut. A+B still jumps. Off by default.
6. Press PLAY.

Before starting a new game, press Escape > Mods, turn Level select On
and open Starting mission. Choose with Up/Down and Enter or click a
mission. Escape returns to the game. Your choice is saved for new games.

If the AppImage does not start because FUSE 2 is missing, install it
(sudo apt install libfuse2 on Ubuntu/Debian) or run:
     ./Double.Dragon.II.CRT-Linux-x86_64.AppImage --appimage-extract-and-run

The AppImage is built on Ubuntu 22.04 and needs glibc 2.35 or newer.
Settings are stored in ~/.local/share/DD2Recomp/bin/config.ini.
Save states are stored in ~/.local/share/DD2Recomp/bin/saves.
Shader presets are staged to
~/.local/share/DD2Recomp/bin/assets/shaders.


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
opens assets/shaders. Clear returns to None.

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
Save states live in ~/.local/share/DD2Recomp/bin/saves.

Hold Tab (or RT) for fast-forward.
F11 toggles fullscreen.
F12 saves a screenshot.


SETTINGS FILE - CONFIG.INI
--------------------------
config.ini is created in ~/.local/share/DD2Recomp/bin. The main keys are:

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
Set DD2RECOMP_HOME to use a different base folder.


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
  ./Double.Dragon.II.CRT-Linux-x86_64.AppImage \
      --present-rate 120 --smooth 2 --char-smooth 1


TROUBLESHOOTING
---------------
The AppImage does not start
  Install FUSE 2 (sudo apt install libfuse2 on Ubuntu/Debian), or run
  ./Double.Dragon.II.CRT-Linux-x86_64.AppImage --appimage-extract-and-run.

"Permission denied" when running the AppImage
  Make it executable: chmod +x Double.Dragon.II.CRT-Linux-x86_64.AppImage.

"ROM does not match" or the game refuses to start
  Use a dump of Double Dragon II - The Revenge (USA) (Rev 1). Other
  regions and revisions are not supported by this port.

No shader, black screen or graphical glitches
  Choose None in Settings -> Display -> Shader. CRT shaders require
  desktop OpenGL 3.3 and working GPU drivers.

Controller not detected
  Connect the controller before starting the game, then rebind it in the
  launcher's Controller page.

Settings or saves are not kept
  Check that ~/.local/share/DD2Recomp is writable. If you use
  DD2RECOMP_HOME, make sure that folder is writable too.

High-refresh monitor looks uneven
  Set Pictures per second to 120, 180 or 240 to match the display, and
  enable VSync in the launcher.

Game runs too fast or too slow
  Pictures per second changes presentation only. The NES machine rate is
  fixed at 60.0988 Hz. Check that VSync is enabled and that the display
  is running at its native refresh rate.

The AppImage is older than my distribution
  The AppImage is built on Ubuntu 22.04 and needs glibc 2.35 or newer.
  On an older distribution, use --appimage-extract-and-run after
  installing the required runtime libraries, or build from source.


ROM AND LEGAL
-------------
No ROM or original game data is included. You must supply a legally
obtained dump of Double Dragon II - The Revenge (USA) (Rev 1).

Double Dragon II: The Revenge is (c) Technos Japan / Arc System Works.
This is an unofficial fan project, not affiliated with or endorsed by
the rights holders.

Original code and shader presets are licensed under the PolyForm
Noncommercial License 1.0.0. Commercial use is not licensed.
Licenses for this program and its parts are inside the AppImage and in
the release assets.


PROJECT
-------
Project page, recommended settings, downloads and source code:
https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition

Release downloads:
https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/releases


ACKNOWLEDGEMENTS
----------------
- Matthew Stanley (mstan) created NESRecomp, the static recompilation
  engine and cycle-accurate NES backend this port is built on, and
  recomp-ui, the launcher UI:
  https://github.com/mstan/nesrecomp
- gabbycat4 created DD2Recomp, the original Double Dragon II
  recompilation project this fork is based on:
  https://github.com/gabbycat4/DD2Recomp

Thank you both.


================================================================================
VERSIÓN EN ESPAÑOL
================================================================================

La documentación en inglés está al principio de este archivo. A continuación
tienes la misma información en español.

Double Dragon II CRT
====================
Double Dragon II Recompiled - CRT Edition
AppImage para Linux x86_64


QUÉ ES ESTO
-----------
Un port nativo para PC de Double Dragon II: The Revenge (NES, USA Rev 1),
creado con NESRecomp. El programa 6502 del juego se recompila estáticamente
a C y el motor reproduce el hardware de NES ciclo a ciclo.

No es un emulador genérico ni un port del código fuente. La ROM NO está
incluida: debes aportar tu propia copia obtenida legalmente de
Double Dragon II - The Revenge (USA) (Rev 1).


QUÉ CONTIENE LA RELEASE
-----------------------
Double.Dragon.II.CRT-Linux-x86_64.AppImage
                            El juego, el launcher, los assets y SDL2
README-Linux.txt            Este archivo

El AppImage es un único archivo autocontenido. También incluye las
licencias en usr/share/doc/dd2recomp. El README completo se distribuye
junto al AppImage como README-Linux.txt.

El AppImage es de solo lectura. En el primer arranque copia el programa,
los assets y las librerías a ~/.local/share/DD2Recomp y se ejecuta desde
ahí, de modo que los ajustes y los save states se conservan entre
actualizaciones. Define DD2RECOMP_HOME para usar otra carpeta base.


INICIO RÁPIDO
-------------
1. Descarga Double.Dragon.II.CRT-Linux-x86_64.AppImage.
2. Dale permisos de ejecución:
     chmod +x Double.Dragon.II.CRT-Linux-x86_64.AppImage
   O haz clic derecho, abre Propiedades, Permisos y activa
   "Permitir ejecutar el archivo como programa".
3. Ejecútalo con doble clic o desde una terminal:
     ./Double.Dragon.II.CRT-Linux-x86_64.AppImage
4. La primera vez, selecciona tu ROM USA Rev 1. El launcher verifica la
   imagen y se niega a iniciar si no es la correcta.
5. Opcional. En Mods, activa Fixed attack buttons para los dos jugadores
   locales. A (Z) da un puñetazo y B (X) una patada hacia atrás. Pulsa A
   al levantarte para el uppercut. A+B mantiene el salto. La opción viene
   desactivada y también se puede cambiar en Escape > Mods.
6. Pulsa PLAY.

Antes de empezar una partida, pulsa Escape > Mods, activa Level select
y abre Starting mission. Elige con las flechas y Enter o haz clic en una
misión. Vuelve con Escape. La elección se guarda para partidas nuevas.

Si el AppImage no arranca porque falta FUSE 2, instálalo
(sudo apt install libfuse2 en Ubuntu/Debian) o ejecuta:
     ./Double.Dragon.II.CRT-Linux-x86_64.AppImage --appimage-extract-and-run

El AppImage está compilado en Ubuntu 22.04 y necesita glibc 2.35 o
posterior. Los ajustes se guardan en
~/.local/share/DD2Recomp/bin/config.ini. Los save states se guardan en
~/.local/share/DD2Recomp/bin/saves. Los presets de shaders se copian a
~/.local/share/DD2Recomp/bin/assets/shaders.


CARACTERÍSTICAS PRINCIPALES
---------------------------
- Suavizado de cámara: Off, Scenery only o Scenery and characters.
- Character glide entre las posiciones de 30 Hz del juego.
- 60, 120, 180 o 240 imágenes por segundo del host.
- Sin parpadeo de sprites y línea HUD estable.
- Recorte de bordes: Off, Standard, More o Custom.
- Cuatro shaders CRT: Crt Fast, Crt Soft, Crt Warm y Crt Sharp.
- Doce ranuras de save state (F7) y navegador de rewind (F8).
- Avance rápido, pantalla completa y capturas.
- Dos jugadores locales, con teclado y mando configurables.
- Ajustes del launcher para pantalla, audio y controles.

Las funciones de presentación solo cambian lo que se muestra. No parchean
la ROM ni modifican la lógica del juego. La NES sigue corriendo a su ritmo
NTSC nativo de 60,0988 fotogramas por segundo.


AJUSTES DEL LAUNCHER
--------------------
El launcher se abre en el Dashboard.

  Dashboard ..... Selecciona o cambia la ROM. La imagen se verifica antes
                  de jugar y PLAY se rechaza si no coincide.
  Display ....... Shader, pantalla completa, escala entera y VSync.
  Audio ......... Volumen.
  Controller .... Asignación de teclado y mando para ambos jugadores.

La selección de shader se explica más abajo. El resto de ajustes se guardan
en config.ini y se restauran en futuros arranques.


CÓMO CAMBIAR LOS AJUSTES PRINCIPALES
------------------------------------
Imágenes por segundo .. Escape/RB -> Smooth scrolling -> Pictures per second
Character glide ....... Escape/RB -> Smooth scrolling -> Character glide
Suavizado de cámara ... Escape/RB -> Smooth scrolling -> Camera smoothing
Sin parpadeo .......... Escape/RB -> Picture -> No sprite flicker
Línea HUD estable ..... Escape/RB -> Picture -> Steady HUD line
Recorte de bordes ..... Escape/RB -> Picture -> Edge crop
Shader CRT ............ Launcher -> Settings -> Display -> Shader
Pantalla/VSync ........ Launcher -> Settings -> Display
Volumen ............... Launcher -> Settings -> Audio
Controles ............. Launcher -> Controller

El launcher es la ventana que aparece antes del juego. El menú en juego se
abre con Escape o con el botón derecho del mando (RB).


CONTROLES POR DEFECTO
---------------------
Acción                   Teclado            Mando
--------------------------------------------------------------------
Mover                    Flechas            D-pad o stick izquierdo
A                        Z                  A
B                        X                  X
Select                   \                  Back
Start                    Enter              Start
Menú en juego            Escape             RB (botón derecho)
Navegador de save state  F7                 Back + L3
Navegador de rewind      F8                 Back + R3
Avance rápido (mantener) Tab                RT
Pantalla completa        F11                -
Captura                  F12                -

El jugador 2 no tiene teclas asignadas por defecto. Conecta un segundo mando
o asigna teclas en la página Controller del launcher.


MENÚ EN JUEGO - ESCAPE O RB
---------------------------
Abre el menú con Escape o con el botón derecho del mando (RB).
Los cambios se aplican al instante y se guardan en config.ini.

Estas filas son específicas de este port:

Smooth scrolling
  Camera smoothing
      Off / Scenery only (predeterminado) / Scenery and characters.
      Suaviza el escenario entre los pasos de cámara del juego.
      "Scenery and characters" también suaviza a los personajes.

  Character glide
      On/off (predeterminado On).
      Mueve a Billy, Jimmy y los enemigos entre las posiciones de 30 Hz
      del juego. Nunca los dibuja por delante del juego y se queda como
      máximo una actualización de 30 Hz por detrás. También dibuja todos
      los sprites, así que elimina el parpadeo por sí solo.

  Pictures per second
      60 (off) / 120 / 180 / 240 imágenes por segundo del host.
      Es una frecuencia de presentación, no la velocidad del juego. La
      NES sigue corriendo a su ritmo NTSC nativo de 60,0988 fotogramas
      por segundo. A 240, el host presenta unas tres imágenes adicionales
      entre fotogramas de la máquina. Usa un valor que coincida con la
      frecuencia de tu monitor.

Picture
  No sprite flicker
      On/off (predeterminado On).
      Dibuja todos los sprites en cada fotograma en un orden fijo, en
      lugar del límite de ocho por línea de la NES. Se fuerza a On
      mientras Character glide está activado.

  Steady HUD line
      On/off (predeterminado On).
      Evita que la muesca negra sobre el HUD tiemble.

  Edge crop
      Off / Standard (predeterminado) / More / Custom.
      Oculta los bordes de pantalla donde la NES dibuja basura de scroll.
      Standard recorta 8 px arriba y a los lados y 10 px abajo. More
      recorta 12 px. Custom usa los valores OverscanTop, OverscanBottom,
      OverscanLeft y OverscanRight de config.ini.

El menú también incluye las secciones Graphics, Audio, Controls y System
de NESRecomp.


SHADERS CRT - LAUNCHER
----------------------
Los shaders se eligen en el launcher, no en el menú en juego:

  Settings -> Display -> Shader

  None ....... Presentación SDL normal.
  Crt Fast ... Scanlines rápidas, máscara RGB y un poco de brillo.
  Crt Soft ... Desenfoque de fósforo más amplio, scanlines suaves y un
               tono cálido.
  Crt Warm ... Sangrado de croma estilo composite con blanco cálido.
  Crt Sharp .. Píxeles duros, scanlines finas de alto contraste y una
               máscara fina.

La selección se guarda en config.ini bajo [Display] Shader y se restaura
en futuros arranques. Browse selecciona un archivo .glsl o .glslp
personalizado. Folder abre assets/shaders. Clear vuelve a None.

Si falta un preset, o el renderizador no tiene OpenGL 3.3 de escritorio,
se usa la salida SDL. Las capturas y los menús no se filtran.

Puntos de partida recomendados:
  1080p / 60 Hz ........ Crt Sharp o Crt Fast
  Monitor de alta tasa . 120, 180 o 240 imágenes por segundo + Crt Fast
  Aspecto suave ........ Crt Soft
  Aspecto composite .... Crt Warm
  Máxima nitidez ....... Crt Sharp


SAVE STATES, REWIND Y CAPTURAS
------------------------------
F7 abre el navegador de 12 ranuras de save state.
F8 abre el navegador de rewind.
Los save states se guardan en ~/.local/share/DD2Recomp/bin/saves.

Mantén Tab (o RT) para avance rápido.
F11 alterna pantalla completa.
F12 guarda una captura.


ARCHIVO DE AJUSTES - CONFIG.INI
-------------------------------
config.ini se crea en ~/.local/share/DD2Recomp/bin. Las claves principales
son:

  [Display] Shader = assets/shaders/crt-fast.glslp
      Preset CRT seleccionado. Vacío para None, o una ruta a un archivo
      .glsl/.glslp personalizado.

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
      Imágenes por segundo del host.
  [Game] PresentScale = 1-6
      Escala interna de la imagen.
  [Game] NoSpriteLimit = 0/1
      Dibuja todos los sprites en lugar del límite de ocho por línea.
  [Game] HudSplitFix = 0/1
      Línea HUD estable.
  [Game] SmoothMargin = 1-12
      Margen de suavizado de cámara en píxeles.
  [Game] SmoothEase = 0/1
      Suaviza la entrada y salida de velocidad de la cámara.
  [Game] OverscanTop = píxeles
  [Game] OverscanBottom = píxeles
  [Game] OverscanLeft = píxeles
  [Game] OverscanRight = píxeles

Edita el archivo solo con el juego cerrado. Borra config.ini para volver a
los valores predeterminados. El launcher reescribe el archivo al cambiar
ajustes. Define DD2RECOMP_HOME para usar otra carpeta base.


OPCIONES DE LÍNEA DE COMANDOS
-----------------------------
Estas opciones se aplican a una sola ejecución y no se escriben en
config.ini:

  --smooth <0-2>          Suavizado de cámara: 0 off, 1 scenery only,
                          2 scenery and characters.
  --char-smooth <0-1>     Character glide.
  --present-rate <N>      Imágenes por segundo del host. 0 presenta una
                          imagen por fotograma de la máquina.
  --present-scale <K>     Escala interna de la imagen, 1-6
                          (predeterminado 4).
  --no-sprite-limit <0-1> Dibuja los sprites que descarta el límite de
                          ocho por línea.
  --hud-split-fix <0-1>   Línea HUD estable.
  --overscan <T,B,L,R>    Recorta píxeles arriba, abajo, izquierda y
                          derecha.
  --smooth-margin <N>     Margen de suavizado en píxeles, 1-12
                          (predeterminado 3).
  --smooth-ease <0-1>     Suaviza la velocidad de la cámara al entrar y
                          salir.

También puedes pasar una ruta de ROM como primer argumento que no sea una
opción.

Ejemplo:
  ./Double.Dragon.II.CRT-Linux-x86_64.AppImage \
      --present-rate 120 --smooth 2 --char-smooth 1


SOLUCIÓN DE PROBLEMAS
---------------------
El AppImage no arranca
  Instala FUSE 2 (sudo apt install libfuse2 en Ubuntu/Debian) o ejecuta
  ./Double.Dragon.II.CRT-Linux-x86_64.AppImage --appimage-extract-and-run.

"Permission denied" al ejecutar el AppImage
  Dale permisos de ejecución:
  chmod +x Double.Dragon.II.CRT-Linux-x86_64.AppImage.

"ROM does not match" o el juego no arranca
  Usa una copia de Double Dragon II - The Revenge (USA) (Rev 1). Otras
  regiones y revisiones no son compatibles con este port.

No aparece el shader, pantalla negra o fallos gráficos
  Elige None en Settings -> Display -> Shader. Los shaders CRT necesitan
  OpenGL 3.3 de escritorio y drivers de GPU funcionando.

No se detecta el mando
  Conecta el mando antes de iniciar el juego y reasigna los controles en
  la página Controller del launcher.

No se guardan los ajustes o los save states
  Comprueba que ~/.local/share/DD2Recomp tiene permisos de escritura. Si
  usas DD2RECOMP_HOME, asegúrate de que esa carpeta también los tiene.

La imagen en un monitor de alta frecuencia se ve irregular
  Pon Pictures per second en 120, 180 o 240 según tu pantalla y activa
  VSync en el launcher.

El juego va demasiado rápido o demasiado lento
  Pictures per second solo cambia la presentación. La velocidad de la NES
  es fija a 60,0988 Hz. Comprueba que VSync está activado y que el monitor
  funciona a su frecuencia nativa.

El AppImage es más antiguo que mi distribución
  El AppImage está compilado en Ubuntu 22.04 y necesita glibc 2.35 o
  posterior. En una distribución más antigua, usa
  --appimage-extract-and-run después de instalar las librerías necesarias,
  o compila desde el código fuente.


ROM Y LEGAL
-----------
No se incluye ninguna ROM ni datos originales del juego. Debes aportar tu
propia copia obtenida legalmente de
Double Dragon II - The Revenge (USA) (Rev 1).

Double Dragon II: The Revenge es (c) Technos Japan / Arc System Works.
Este es un proyecto fan no oficial, sin relación ni respaldo de los
titulares de los derechos.

El código original y los presets de shaders se distribuyen bajo la
PolyForm Noncommercial License 1.0.0. El uso comercial no está licenciado.
Las licencias de este programa y sus componentes están dentro del AppImage
y en los archivos de la release.


PROYECTO
--------
Página del proyecto, ajustes recomendados, descargas y código fuente:
https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition

Descargas de la release:
https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/releases


AGRADECIMIENTOS
---------------
- Matthew Stanley (mstan) creó NESRecomp, el motor de recompilación
  estática y backend NES con precisión de ciclo sobre el que se basa
  este port, y recomp-ui, el launcher:
  https://github.com/mstan/nesrecomp
- gabbycat4 creó DD2Recomp, el proyecto original de recompilación de
  Double Dragon II en el que se basa este fork:
  https://github.com/gabbycat4/DD2Recomp

Gracias a ambos.
