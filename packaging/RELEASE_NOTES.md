## Download and play

You need your own dump of **Double Dragon II - The Revenge (USA) (Rev 1)**.
These downloads contain no ROM or original game data; the game asks for your
ROM the first time it starts and checks that it is the right one.

### Windows
1. Download the **Windows x64 ZIP** from this release and extract the entire folder.
2. Keep the executable, DLLs, `assets` and `mods` together. Start **Double Dragon II CRT.exe**.
3. Select your USA Rev 1 ROM when asked. Settings and saves stay in the same folder.

### Fixed attack buttons

During play, press **Escape → Mods → Fixed attack buttons → On**. For both
local players, A punches and B kicks backward whether you face left or right.
Press A as you rise after landing or getting knocked down for the uppercut.
A+B still jumps. The game remembers your choice. Turn the mod off for the
original directional controls.

### Cómo activar el MOD

Durante la partida, pulsa **Escape → Mods → Fixed attack buttons → On**.
Para ambos jugadores locales, A da un puñetazo y B una patada hacia atrás
en los dos sentidos. Pulsa A al levantarte para el uppercut. A+B mantiene
el salto. El juego recuerda tu elección. Vuelve a Off para recuperar los
controles originales.

### Linux
1. Download **Double.Dragon.II.CRT-Linux-x86_64.AppImage**.
2. Make it executable: right-click, *Properties*, *Permissions*, tick
   *Allow executing as program* (or
   `chmod +x Double.Dragon.II.CRT-Linux-x86_64.AppImage`).
3. Double-click it and pick your ROM when asked. Settings and saves are kept
   in `~/.local/share/DD2Recomp`.

If the AppImage won't start on an older distribution, install FUSE 2
(`sudo apt install libfuse2` on Ubuntu/Debian), or run it with
`--appimage-extract-and-run`.

### Controls
Escape (or the right shoulder button) opens the menu. F11 fullscreen,
F7 save states, F8 rewind, Tab fast forward. The README explains the
picture-rate settings for high-refresh monitors.

The full bilingual manual is included in the Windows zip as **README.txt**
and attached to this release as **README-Linux.txt** for Linux.

## Acknowledgements

- **Matthew Stanley ([mstan](https://github.com/mstan))** created
  [NESRecomp](https://github.com/mstan/nesrecomp), the static recompilation
  engine and cycle-accurate NES backend this port is built on, and
  [recomp-ui](https://github.com/mstan/recomp-ui), the launcher UI.
- **gabbycat4** created
  [DD2Recomp](https://github.com/gabbycat4/DD2Recomp), the original Double
  Dragon II recompilation project this fork is based on.

Thank you both.

## Agradecimientos

- **Matthew Stanley ([mstan](https://github.com/mstan))** creó
  [NESRecomp](https://github.com/mstan/nesrecomp), el motor de recompilación
  estática y backend NES con precisión de ciclo sobre el que se basa este
  port, y [recomp-ui](https://github.com/mstan/recomp-ui), el launcher.
- **gabbycat4** creó
  [DD2Recomp](https://github.com/gabbycat4/DD2Recomp), el proyecto original
  de recompilación de Double Dragon II en el que se basa este fork.

Gracias a ambos.
