# Double Dragon II Recompiled – CRT Edition

<p align="center">
  <img src="assets/images/Cartucho_Dragon_II_efectos.gif" alt="Double Dragon II: The Revenge cartridge" width="391">
</p>

[English](#english) | [Español](#español)

---

**Windows x64 · Widescreen 16:9 v1.0** · [Preview 1 / Primera compilación](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/releases/tag/widescreen-preview-1) · [Release notes / Novedades](packaging/RELEASE_NOTES_WIDESCREEN_PREVIEW_1.md)

**Windows v2.6 · DOUBLE DRAGON II — SIX PATHS OF REVENGE** · [Download ZIP / Descargar ZIP](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/releases/download/love-takes-flight-windows/Double.Dragon.II.Six.Paths.of.Revenge-Windows-x64.v2.6.zip) · [Release notes / Novedades](packaging/RELEASE_NOTES_v2.6.md)


<p align="center">
  <img src="assets/images/el-secuestro-marian.png" alt="El secuestro de Marian — Abobo in Love" width="900">
</p>

Esta recompilación de *Double Dragon II: The Revenge* para PC conserva el juego original y le añade una capa de presentación CRT, seis luchadores jugables, rutas narrativas y varios MODS opcionales que se activan desde **Esc → Mods**.

## MODS y añadidos

| Añadido | Desde | Qué aporta |
|---|---|---|
| [**Widescreen 16:9**](packaging/RELEASE_NOTES_WIDESCREEN_PREVIEW_1.md#español) | v1.0 del mod | Amplía a 16:9 los escenarios con terreno compatible, mantiene el HUD centrado y muestra las entradas de oleadas seleccionadas desde los márgenes. Opcional. |
| [**Fixed attack buttons**](#botones-de-ataque-fijos) | v2.2 | **A** siempre da el puñetazo y **B** la patada hacia atrás, sin cambiar de botón al girar. **A+B** salta y **A** al levantarse ejecuta el uppercut. Opcional. |
| [**Level select**](#selector-de-niveles) | v2.3 | Permite empezar una partida local en cualquiera de las nueve misiones. Opcional. |
| [**Character select**](#selector-de-personajes) | v2.4 | Seis luchadores jugables —Linda, Chin Taimei, Ninja Boss, Abobo, Burnov y Right Arm— con dos ataques normales y un especial cada uno. Dos jugadores locales pueden repetir personaje; todos pueden usar armas y agarrar rivales aturdidos. |
| [**Story routes**](docs/story-routes.md) | v2.5 | Rutas narrativas por personaje. Por ahora solo **Abobo** tiene introducción y transición propias; los otros cinco comparten la historia original. |
| [**Abobo in Love**](docs/Personajes%20Especiales/README.md) | v2.5–v2.6 | Introducción ilustrada de seis escenas a resolución de NES que desemboca en la Misión 1 (*Love Hurts*), y transición **Love Takes Flight** de la Misión 1 a la 2. Las otras cinco campañas están en desarrollo. |

La capa **CRT Edition** añade [movimiento suave](#movimiento-suave), [imagen más limpia](#imagen-más-limpia), [shaders CRT](#shaders-crt) y [calidad de vida](#calidad-de-vida) (save states, rewind, pantalla completa, VSync y menú en juego). Los MODS se aplican en tiempo de ejecución: la ROM no se modifica. Consulta el [roadmap de v2.6](packaging/RELEASE_NOTES_v2.6.md#roadmap--six-paths-of-revenge) para lo hecho y lo pendiente.

**Documentación técnica:** [Auditoría visual de combate](docs/combat-visual-audit.md) · [Arquitectura](docs/architecture.md) · [Diseño y pruebas del selector de niveles](docs/level-select.md) · [Botones de ataque fijos: diseño y verificación](docs/fixed-controls.md) · [Selector de personajes: pruebas de movimientos](docs/character-select.md)

---

## English

A native PC port of *Double Dragon II: The Revenge* (NES, USA Rev 1), produced with [NESRecomp](https://github.com/mstan/nesrecomp). The game's 6502 program is statically recompiled to C; NESRecomp's cycle-accurate backend supplies the NES hardware around it.

**Repository:** <https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition>

> **The ROM is not included.** You must supply a legally obtained *Double Dragon II: The Revenge* (USA, Rev 1).nes dump. See [ROM requirement](#rom-requirement).

| Item | Detail |
|---|---|
| Game | *Double Dragon II: The Revenge* (NES, USA Rev 1) |
| Engine | NESRecomp: static 6502 recompilation with a cycle-accurate NES hardware model |
| Players | 2, local |
| Machine rate | NTSC, 60.0988 Hz |
| Presentation | Optional 120, 180 or 240 pictures/s; smoothing; CRT shaders |
| Platform | Windows x64 (validated) |
| License | PolyForm Noncommercial License 1.0.0 |
| ROM | Required to build and play; not included |

### Mods and additions

This recompilation of *Double Dragon II: The Revenge* for PC keeps the original game and adds a CRT presentation layer, six playable fighters, story routes and several optional mods available from **Esc → Mods**.

| Addition | Since | What it adds |
|---|---|---|
| [**Widescreen 16:9**](packaging/RELEASE_NOTES_WIDESCREEN_PREVIEW_1.md#english) | Mod v1.0 | Extends supported scenes to 16:9, keeps the HUD centered, and brings selected enemy waves in from the edges. Optional. |
| [**Fixed attack buttons**](#fixed-attack-buttons) | v2.2 | **A** always punches and **B** always kicks backward, whichever way you face. **A+B** jumps and **A** while rising performs the uppercut. Optional. |
| [**Level select**](#level-select) | v2.3 | Start a local game on any of the nine missions. Optional. |
| [**Character select**](#character-select) | v2.4 | Six playable fighters — Linda, Chin Taimei, Ninja Boss, Abobo, Burnov and Right Arm — with two regular attacks and a special each. Both local players may pick the same fighter; all six can use weapons and grab stunned enemies. |
| [**Story routes**](docs/story-routes.md) | v2.5 | Per-character story routes. So far only **Abobo** has his own intro and transition; the other five share the original story. |
| [**Abobo in Love**](docs/Personajes%20Especiales/README.md) | v2.5–v2.6 | Six-scene NES-resolution illustrated intro leading into Mission 1 (*Love Hurts*), plus the **Love Takes Flight** transition from Mission 1 to Mission 2. The other five campaigns are in development. |

The **CRT Edition** layer adds [smooth motion](#smooth-motion), [cleaner picture](#cleaner-picture), [CRT shaders](#crt-display-shaders) and [quality of life](#quality-of-life) (save states, rewind, fullscreen, VSync and the in-game menu). Mods run at runtime: the ROM is not modified. See the [v2.6 roadmap](packaging/RELEASE_NOTES_v2.6.md#roadmap--six-paths-of-revenge-1) for what is done and what is pending.

**Technical documentation:** [Combat visual audit](docs/combat-visual-audit.en.md) · [Architecture](docs/architecture.md) · [Level select design and tests](docs/level-select.md) · [Fixed attack buttons: design and verification](docs/fixed-controls.md) · [Character select: movement tests](docs/character-select.md)

### 💡 Suggestions & Feedback

Have an idea to improve the game? Found a bug or would like to suggest a new feature?

Contributions, suggestions and feedback are always welcome!

- [Request a Feature](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/issues/new/choose)
- [Report a Bug](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/issues/new/choose)
- [Browse Existing Issues](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/issues)
  
### Installation & First Launch

1. Download the latest release from [GitHub Releases](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/releases) and extract the contents of the archive into a folder of your choice.


2. Start the executable:

   ```
   ".\Double Dragon II CRT.exe"
   ```

3. The launcher opens on the Dashboard. If no ROM is cached, select your ROM "Double Dragon II: The Revenge (USA, Rev 1).nes". The launcher verifies the image and refuses **PLAY** for a mismatch.
4. Open **Settings → Display** and choose a **Shader CRT**. **None** is the default;
 
   A CRT shader is a visual filter that simulates the appearance of classic CRT televisions, recreating characteristics such as scanlines, phosphor glow, color blending and other subtle effects. The goal is to bring back some of the visual character of the original TVs on which these games were first played.

| Preset | Description |
|---|---|
| **None** | Original image presentation, without CRT processing. |
| **CRT Fast** | Lightweight preset featuring horizontal scanlines, an RGB mask and subtle glow. Prioritizes performance. |
| **CRT Soft** | Softer image with wider phosphor diffusion, gentle scanlines and a warm tint. |
| **CRT Warm** | Inspired by composite video signals, featuring chroma bleed and a warmer white point. |
| **CRT Sharp** | Sharper image with well-defined pixels, thin high-contrast scanlines and a fine phosphor mask. |

All CRT shaders affect visual presentation only. They do not modify the original game logic or emulation.


5. Press **PLAY**.

### Why This Project?

Double Dragon II was one of my favorite games growing up. Like many others, I have fond memories of playing it, and this project began with a simple personal goal: to find a way to experience it again as faithfully as possible to the original.

Today, advances in artificial intelligence are opening up new possibilities for software preservation. AI-assisted code analysis, decompilation and recompilation are making it possible to revisit classic games, understand their inner workings, and bring them to modern hardware in ways that were once considerably more difficult.

This project is also an opportunity to explore those possibilities: combining modern development tools with the work of people who have made these technologies available, while preserving the original game and its spirit.

Ultimately, this is a personal tribute to a classic I have always enjoyed, and to all those games that deserve to remain playable for generations to come.

Some games are worth playing again, not just remembering.


### What this is

*Double Dragon II Recompiled – CRT Edition* runs the NES game's own program on a PC. At build time, NESRecomp translates the ROM's 6502 instructions into native C that reproduces each CPU cycle's bus activity. At run time, NESRecomp's cycle-accurate PPU, APU, mapper, DMA and input code provide the rest of the console. This is static recompilation, not a source port and not a general-purpose ROM emulator.

CRT Edition adds a host-side presentation layer: camera smoothing, character glide, extra pictures between machine frames, sprite and HUD fixes, edge cropping, and GLSL CRT shaders. These features affect only the displayed image. They do not patch the ROM or change game logic.

The NES machine still runs at its native NTSC rate of 60.0988 frames per second. **Pictures per second** is a display rate: at 240 pictures/s, the host presents about three additional pictures between machine frames. It does not make the game run faster.

| Layer | Responsibility |
|---|---|
| Recompiled game | The ROM's 6502 instructions, translated to native C |
| NES hardware | Cycle-accurate PPU, APU, mapper, DMA and input models |
| Presentation extras | Camera smoothing, character glide, extra pictures, sprite/HUD/crop fixes (display only) |
| CRT shaders | Single-pass GLSL applied after the NES picture is composed (display only) |

### ROM requirement

No ROM is included. To build and play, you must supply a legally obtained dump of *Double Dragon II: The Revenge* for NES, USA Rev 1.

- The build requires the ROM at configure time. The default path is `dd2.nes` in the repository root; `-DDD2_ROM=/path/to/rom.nes` selects another file.
- The same dump is needed at run time. The launcher verifies the selected image and refuses **PLAY** if it does not match the build.
- Other regions and revisions are not supported by this port.

### Features

#### Smooth motion

- **Camera smoothing** glides the playfield between the game's coarse camera steps. Modes are **Off**, **Scenery only** (default) and **Scenery and characters**.
- **Character glide** moves Billy, Jimmy and enemies between the game's 30 Hz positions. It never draws them ahead of the game and stays at most one 30 Hz update behind; punches and poses appear when the game triggers them. Character glide also draws every sprite, so it removes flicker on its own.
- **Pictures per second** offers 60 (off), 120, 180 or 240 host pictures per second. Extra pictures move the camera and characters by fractions of a pixel. This is presentation only; the NES machine rate is unchanged.

#### Cleaner picture

- **No sprite flicker** draws every sprite every frame in one fixed order instead of the NES's eight-per-line limit. The row is forced on and disabled while Character glide is on.
- **Steady HUD line** stops the black notch above the HUD from shaking.
- **Edge crop** hides the screen edges where the NES draws scrolling garbage. Presets are **Off**, **Standard** (8 px top and sides, 10 px bottom; default), **More** (12 px) and **Custom** via `config.ini`.

#### CRT display shaders

The launcher's **Settings → Display → Shader** row lists four single-pass GLSL presets staged from `assets/shaders`:

<p align="center">
   <img src="assets/images/launcher-display.jpg" alt="Double Dragon II CRT launcher, Display settings page" width="900"> 
</p>

*The launcher's **Settings → Display** page selects the shader, fullscreen mode, integer scaling and VSync. The four presets in the table are applied on top of the game picture.*

| Launcher label | File | Look |
|---|---|---|
| Crt Fast | `crt-fast.glslp` | Fast scanlines, RGB mask and a little glow; nearest source sampling |
| Crt Soft | `crt-soft.glslp` | Wider phosphor blur, gentle scanlines and a warm tint |
| Crt Warm | `crt-warm.glslp` | Composite-style chroma bleed with a warm white point |
| Crt Sharp | `crt-sharp.glslp` | Hard pixels, thin high-contrast scanlines and a fine mask |

The selection is stored in `config.ini` under `[Display] Shader` and restored on later launches. **None** (the default) uses the normal SDL presentation path. A missing preset, or a renderer without desktop OpenGL 3.3, falls back to SDL output. Screenshots and menu overlays are not filtered.

#### Quality of life

- Twelve-slot save-state browser (**F7**) and rewind browser (**F8**).
- Two local players; keyboard and controller bindings are configurable in the launcher.
- Fullscreen, integer scaling, VSync and volume controls.
- An in-game runtime menu for DD2's presentation settings, plus NESRecomp's Graphics, Audio, Controls and System sections.


### In-game settings

Open the runtime menu with **Escape** or the controller's right shoulder button (**RB**). DD2's rows appear under **Smooth scrolling** and **Picture**; NESRecomp adds **Graphics**, **Audio**, **Controls** and **System**.

<p align="center"> 
   <img src="assets/images/runtime-menu.jpg" alt="Double Dragon II CRT in-game menu, Smooth scrolling page" width="900">
</p>

*The runtime menu opens with **Escape** or **RB**. Its **Smooth scrolling** page holds Camera smoothing, Character glide and Pictures per second; the screenshot shows 240 pictures/s.*

| Section | Row | Default | Choices and effect |
|---|---|---|---|
| Smooth scrolling | Camera smoothing | Scenery only | Off, Scenery only, Scenery and characters |
| Smooth scrolling | Character glide | On | Glide characters between 30 Hz positions; also draws every sprite |
| Smooth scrolling | Pictures per second | 60 (off) | 60, 120, 180 or 240 host pictures per second |
| Picture | No sprite flicker | On | Draw every sprite in a fixed order; forced on while Character glide is on |
| Picture | Steady HUD line | On | Stop the black notch above the HUD from shaking |
| Picture | Edge crop | Standard | Off, Standard, More, Custom (config.ini) |

Changes apply immediately and are saved under `[Game]` in `config.ini`. For a custom crop, set `OverscanTop`, `OverscanBottom`, `OverscanLeft` and `OverscanRight`.

### Controls

These are the defaults. Rebind them in the launcher's **Controller** page.

| Action | Keyboard | Controller |
|---|---|---|
| Move | Arrow keys | D-pad or left stick |
| A | Z | A |
| B | X | X |
| Select | `\` | Back |
| Start | Enter | Start |
| Runtime menu | Escape | RB |
| Save-state browser | F7 | Back + L3 |
| Rewind browser | F8 | Back + R3 |
| Fast-forward (hold) | Tab | RT |
| Fullscreen | F11 | — |
| Screenshot | F12 | — |

Player 2 is unbound on the keyboard by default. Connect a second controller or assign keyboard keys in the launcher. The title screen's 2-player mode uses the second player's assigned input.

### Fixed attack buttons

New in **Windows v2.2**. In the original game, turning around swaps the punch and kick buttons. With this optional mod, **A always punches and B always kicks backward**, whichever way you face. Both local players use the same setting.

#### How to enable it

During play, press **Escape → Mods → Fixed attack buttons → On**.

<p align="center">
  <img src="assets/images/fixed-attack-buttons.png" alt="In-game Mods menu with Fixed attack buttons set to On" width="640">
</p>

You can also choose **Mods → Fixed attack buttons** in the launcher before **PLAY**. The setting starts **Off** and persists between sessions. Switch it back to **Off** for the original directional controls.

| With the mod on | NES button | Default keyboard | Default gamepad |
|---|---|---|---|
| Punch in the direction you face | A | Z | A |
| Kick behind you | B | X | X |
| Jump | A+B | Z+X | A+X |

Tap **A** while rising after a jump or knockdown for the powerful uppercut. The timing and contextual moves still come from the game. We change how it reads a new attack press while facing left. Your bindings, ROM and saves stay in place.

Keep this build's executable and `mods/packages` together. The manifest selects compiled behavior that older releases lack. The selection is saved in `mods/state.toml`. See our [design and verification notes](docs/fixed-controls.md).

### Level select

Available since Windows v2.3 for local play. The feature starts off.

![Level select showing all nine missions in the Mods menu](assets/images/level-select.png)

1. Before you confirm **1P PLAY** or **2P PLAY**, press **Escape → Mods → Level select → On**.
2. Open **Starting mission** with **Enter** or **A**. Highlight one of the nine missions with the arrows or D-pad and confirm. You can also click a mission. **Escape** or **Backspace** cancels the open list.
3. Close the menu with **Escape** and press **Start** on the player selection screen. For example, **5 - Forest of Death** starts in the forest.

The default is **Off**. The choice stays in `mods/state.toml` and applies to new games. Changing it mid-game leaves your current run, saves and continues alone. The game keeps its difficulty rules. Keep the rebuilt executable and `mods/packages` together. See [implementation and tests](docs/level-select.md).

### Character select

![Linda, Chin Taimei, Ninja Boss, Abobo, Burnov and Right Arm](assets/images/character-select.png)

**New in Windows v2.4.** Play solo or pick a pair for local co-op. Both
players may choose the same fighter.

1. Before confirming **1P PLAY** or **2P PLAY**, open **Esc → Mods → Character select**.
2. Open **Player 1 character** or **Player 2 character**. Choose a fighter and press **Enter** to save or **Esc** to cancel.
3. Return to the title screen and start a new game. **Continue** and saved games retain the pair already in play.

Hold **Up + one attack button** for the special. **A+B** jumps. With
**Fixed attack buttons** enabled, **A** always uses the first attack and
**B** the second. Otherwise, the buttons follow the direction you face.

| Fighter | First attack | Second attack | Special |
|---|---|---|---|
| Linda | Punch | Kick | Elbow |
| Chin Taimei | Weapon strike | Low kick | Flip across lanes |
| Ninja Boss | Punch | Kick | Ninja star |
| Abobo | Punch | Advancing kick | Heavy punch |
| Burnov | Punch | Heavy punch | Shoulder charge |
| Right Arm | Punch | Follow-up strike | Shoulder charge |

**Difficulty and story.** New profiles start with the selector enabled,
Abobo in P1 and the initial difficulty set to extreme. Disable it before
starting to restore the original defaults. A special fighter in either slot
opens all nine missions at any difficulty. Abobo in P1 has his own illustrated
intro and the *Love Takes Flight* transition; the other five currently share
the original story.

**Two-player combat.** The six fighters can pick up weapons and grab
stunned opponents. In **2P B**, attacks can hurt your partner. The game
keeps the original colours of each fighter, held item and opponent.
Some moves use an adapted pose, so hand placement can vary.

**Combat presentation, H11–H12.** Abobo shows a throwing pose when releasing
an item and retains his appearance when Burnov grabs him. All six fighters
show alternating poses during the aerial spin kick. Jump and press attack
near the top of the jump. See the [movement tests](docs/character-select.md)
and [architecture](docs/architecture.md) for the implementation and limits.
[Release notes](packaging/RELEASE_NOTES_v2.4.md) · [Architecture](docs/architecture.md) · [Movement tests](docs/character-select.md) · [Story profiles](docs/story-routes.md) · [Six Paths of Revenge](docs/Personajes%20Especiales/README.md) · [Research](docs/character-select-research.md)

### Command-line overrides

A ROM path may be supplied as the first non-option argument; without one, the launcher uses its cached path or you select an image on the Dashboard. The image is verified before play. These options apply to a single run and are not written back to `config.ini`:

| Option | Effect |
|---|---|
| `--smooth <0-2>` | Camera smoothing: 0 off, 1 scenery only, 2 scenery and characters |
| `--char-smooth <0-1>` | Character glide |
| `--present-rate <N>` | Host pictures per second; 0 presents one per machine frame |
| `--present-scale <K>` | Internal picture scale, 1–6 (default 4) |
| `--no-sprite-limit <0-1>` | Draw the sprites the eight-per-line limit drops |
| `--hud-split-fix <0-1>` | Steady HUD line |
| `--overscan <T,B,L,R>` | Crop top, bottom, left and right pixels |
| `--smooth-margin <N>` | Smoothing margin in pixels, 1–12 (default 3) |
| `--smooth-ease <0-1>` | Ease the camera's speed in and out |
| `--scroll-log <FILE>` | Diagnostic log of playfield scroll and sprite extent |
| `--oam-log <FILE>` | Diagnostic log of the frame's 64 sprite entries |
| `--scroll-line <N>` | Playfield line sampled by the scroll log (default 100) |

### Building from source

Build the game from source as described below.

#### Prerequisites

| Requirement | Notes |
|---|---|
| Git | A clone with submodule support |
| CMake | 3.20 or newer |
| Python | 3.11 or newer; used by the build-time recompiler scripts |
| Compiler | C11 and C++17; validated with llvm-mingw Clang 23.1.4 (x64, UCRT) |
| Build tool | Ninja (validated) or another CMake generator |
| SDL2 | Bundled under `nesrecomp/runner/external/SDL2` for Windows builds; system development package elsewhere |

#### Windows x64 (validated)

From PowerShell in the directory that will contain the checkout:

```powershell
git clone --recursive https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition.git
cd Double-Dragon-II-Recompiled-CRT-Edition
Copy-Item C:\path\to\dd2.nes .\dd2.nes
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

To keep the ROM elsewhere, pass its path during configure:

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DDD2_ROM="C:\path\to\dd2.nes"
```

The executable is written to `build\Double Dragon II CRT.exe`. The first configure runs the recompiler and can take a while; later builds reuse the generated sources. The build stages `assets/shaders` and the required runtime DLLs beside the executable.

If you cloned without `--recursive`, initialize the submodules before configuring:

```powershell
git submodule update --init --recursive
```

We tested the original Windows build with CMake 4.5, Ninja 1.13.2 and llvm-mingw Clang 23.1.4 (UCRT, x86_64). For the controls mod we used Visual Studio 2026 Build Tools x64. To reproduce our checks with Python 3.9+ and the local USA Rev 1 ROM, run

```powershell
cmake -S . -B build-fixed-mod -G "Visual Studio 18 2026" -A x64
cmake --build build-fixed-mod --config Release --target dd2recomp --parallel 4
python tools/test_fixed_attacks.py "build-fixed-mod/Release/Double Dragon II CRT.exe"
```

#### Optional: fully native RAM code

The game copies a small block of code into RAM at run time. Without `capture.txt`, that block runs on NESRecomp's built-in interpreter. CMake picks up a `capture.txt` automatically if one is present. The header of `tools/capture.sh` shows a headless build and recording recipe for POSIX shells. The game plays correctly either way.

### Platform status

| Platform | Status |
|---|---|
| Windows x64 | Validated build and runtime |
| Linux | Build files and POSIX paths exist, but this port's Linux build and runtime are not validated |
| macOS | Not validated for this port |

The Windows build is the supported, tested target. The engine and launcher retain their own platform paths, but they are not a support claim for this port.

### How it works

The presentation extras live in `src/dd2_extras.c` and `src/dd2_smooth.c` and use NESRecomp's `HOST_EXTRAS` interface:

- Camera smoothing reads the PPU's per-line scroll, tracks its speed over whole cycles of DD2's uneven scroll rhythms (2,2,3,1 walking; 3,1,2 running), and redraws the playfield alone at the smoothed position.
- Character glide reads the sprite list in one fixed order, splits it into characters, matches them frame to frame, and draws them up to one 30 Hz update behind the game.
- With a picture rate above 60, the host requests pictures between machine frames and draws them at 4x internal scale by default, so a step can be a fraction of a NES pixel.
- CRT shaders are single-pass GLSL applied after the NES picture is composed. They never touch the machine state or the unfiltered screenshot output.

`notes.txt` records the timing measurements that informed the smoothing work.


### AI-Assisted Development

This project is also an opportunity to explore the potential of modern artificial intelligence in software engineering.

Development has been carried out using free-access AI tools, primarily DeepSeek and ChatGPT, without relying on paid AI subscriptions or APIs.

The goal is to put these technologies to the test in a real-world project, exploring their ability to assist with code analysis, decompilation, recompilation, debugging, and software development.

Rather than simply discussing what AI might be capable of, this project offers a practical opportunity to discover what can actually be achieved with today's freely accessible AI tools.

### License

Original code and shader presets in this repository are licensed under the [PolyForm Noncommercial License 1.0.0](LICENSE). This is a source-available license, not an OSI open-source license. It permits noncommercial use, modification and distribution under its terms; commercial use is not licensed. Redistributions must include the license terms and the Required Notice in [NOTICE](NOTICE).

NESRecomp is also licensed under PolyForm Noncommercial 1.0.0; recomp-ui is licensed under MIT. Other third-party components carry their own licenses. See `nesrecomp/`, `recomp-ui/` and their license files. The game ROM and in-game assets are not part of this project.

### Acknowledgements

- **Matthew Stanley ([mstan](https://github.com/mstan))** created [NESRecomp](https://github.com/mstan/nesrecomp), the static recompilation engine and cycle-accurate NES backend this port is built on, and [recomp-ui](https://github.com/mstan/recomp-ui), the launcher UI. This repository pins the official `nesrecomp` submodule at `3bf283f` and `recomp-ui` at `93e1bf6`; their licenses apply.
- **gabbycat4** created [DD2Recomp](https://github.com/gabbycat4/DD2Recomp), the original Double Dragon II recompilation project, which includes additional improvements and serves as the foundation for this fork.

Thank you both.

### Credits

- *Double Dragon II: The Revenge* was developed by Technōs Japan. Double Dragon and related marks belong to their respective owners.
- This is an unofficial fan project, not affiliated with or endorsed by the rights holders.



---

## Español

Esta recompilación de *Double Dragon II: The Revenge* para PC conserva el juego original y le añade una capa de presentación CRT, seis luchadores jugables, rutas narrativas y varios MODS opcionales que se activan desde **Esc → Mods**.

## MODS y añadidos

| Añadido | Desde | Qué aporta |
|---|---|---|
| [**Widescreen 16:9**](packaging/RELEASE_NOTES_WIDESCREEN_PREVIEW_1.md#español) | v1.0 del mod | Amplía a 16:9 los escenarios con terreno compatible, mantiene el HUD centrado y muestra las entradas de oleadas seleccionadas desde los márgenes. Opcional. |
| [**Fixed attack buttons**](#botones-de-ataque-fijos) | v2.2 | **A** siempre da el puñetazo y **B** la patada hacia atrás, sin cambiar de botón al girar. **A+B** salta y **A** al levantarse ejecuta el uppercut. Opcional. |
| [**Level select**](#selector-de-niveles) | v2.3 | Permite empezar una partida local en cualquiera de las nueve misiones. Opcional. |
| [**Character select**](#selector-de-personajes) | v2.4 | Seis luchadores jugables —Linda, Chin Taimei, Ninja Boss, Abobo, Burnov y Right Arm— con dos ataques normales y un especial cada uno. Dos jugadores locales pueden repetir personaje; todos pueden usar armas y agarrar rivales aturdidos. |
| [**Story routes**](docs/story-routes.md) | v2.5 | Rutas narrativas por personaje. Por ahora solo **Abobo** tiene introducción y transición propias; los otros cinco comparten la historia original. |
| [**Abobo in Love**](docs/Personajes%20Especiales/README.md) | v2.5–v2.6 | Introducción ilustrada de seis escenas a resolución de NES que desemboca en la Misión 1 (*Love Hurts*), y transición **Love Takes Flight** de la Misión 1 a la 2. Las otras cinco campañas están en desarrollo. |

La capa **CRT Edition** añade [movimiento suave](#movimiento-suave), [imagen más limpia](#imagen-más-limpia), [shaders CRT](#shaders-crt) y [calidad de vida](#calidad-de-vida) (save states, rewind, pantalla completa, VSync y menú en juego). Los MODS se aplican en tiempo de ejecución: la ROM no se modifica. Consulta el [roadmap de v2.6](packaging/RELEASE_NOTES_v2.6.md#roadmap--six-paths-of-revenge) para lo hecho y lo pendiente.

**Documentación técnica:** [Auditoría visual de combate](docs/combat-visual-audit.md) · [Arquitectura](docs/architecture.md) · [Diseño y pruebas del selector de niveles](docs/level-select.md) · [Botones de ataque fijos: diseño y verificación](docs/fixed-controls.md) · [Selector de personajes: pruebas de movimientos](docs/character-select.md)

### Double Dragon II Recompiled CRT Edition

Un port nativo para PC de *Double Dragon II: The Revenge* (NES, USA Rev 1), creado con [NESRecomp](https://github.com/mstan/nesrecomp). El programa 6502 del juego se recompila estáticamente a C; el backend de NESRecomp, con precisión de ciclo, aporta el hardware de NES que lo rodea.

**Repositorio:** <https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition>

> **La ROM no está incluida.** Debes aportar una copia de *Double Dragon II: The Revenge* (USA, Rev 1).nes obtenida legalmente. Consulta [Requisito de ROM](#requisito-de-rom).

| Elemento | Detalle |
|---|---|
| Juego | *Double Dragon II: The Revenge* (NES, USA Rev 1) |
| Motor | NESRecomp: recompilación estática de 6502 con un modelo de hardware de NES con precisión de ciclo |
| Jugadores | 2, local |
| Frecuencia de la máquina | NTSC, 60,0988 Hz |
| Presentación | 120, 180 o 240 imágenes/s opcionales; suavizado; shaders CRT |
| Plataforma | Windows x64 (validado) |
| Licencia | PolyForm Noncommercial License 1.0.0 |
| ROM | Necesaria para compilar y jugar; no incluida |

Los añadidos de esta recompilación se resumen al inicio: [MODS y añadidos](#mods-y-añadidos).

### 💡 Sugerencias y comentarios

¿Tienes alguna idea para mejorar el juego? ¿Has encontrado un error o te gustaría proponer una nueva funcionalidad?

¡Todas las contribuciones, sugerencias y comentarios son bienvenidos!

- [Proponer una mejora](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/issues/new)
- [Informar de un error](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/issues/new)
- [Consultar propuestas existentes](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/issues)
  

### Instalación y primer arranque

1. Descarga la última versión desde [GitHub Releases](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/releases) y descomprime el contenido del archivo en una carpeta de tu elección.


2. Inicia el ejecutable:

   ```
   ".\Double Dragon II CRT.exe"
   ```

3. El launcher se abre en el Dashboard. Si no hay ninguna ROM en caché, selecciona tu ROM "Double Dragon II: The Revenge* (USA, Rev 1).nes" El launcher verifica la imagen y rechaza **PLAY** si no coincide.
4. Abre **Settings → Display** y elige un **Shader CRT**. **None** es el valor predeterminado;

Un shader CRT es un filtro visual que simula la apariencia de los antiguos televisores de tubo (CRT), recreando características como las líneas de exploración, el resplandor del fósforo, la mezcla de colores y otros efectos sutiles. Su objetivo es recuperar parte del aspecto visual de los televisores originales en los que se jugaban estos clásicos.

| Perfil | Descripción |
|---|---|
| **None** | Imagen original, sin procesamiento CRT. |
| **CRT Fast** | Perfil ligero con scanlines horizontales, máscara RGB y un ligero resplandor. Prioriza el rendimiento. |
| **CRT Soft** | Imagen más suave, con difusión de fósforo más amplia, scanlines sutiles y tonalidad cálida. |
| **CRT Warm** | Inspirado en las señales de vídeo compuesto, con mezcla cromática (*chroma bleed*) y un balance de blancos más cálido. |
| **CRT Sharp** | Imagen más definida, píxeles nítidos, scanlines finas de alto contraste y máscara de fósforo sutil. |

Todos los shaders CRT afectan exclusivamente a la presentación visual. No modifican la lógica original del juego ni su emulación.

5. Pulsa **PLAY**.

### ¿Por qué este proyecto?

Double Dragon II fue uno de mis juegos favoritos durante mi infancia. Como tantos otros, guardo muy buenos recuerdos de aquellas partidas, y este proyecto nació de un objetivo personal bastante sencillo: encontrar una forma de volver a disfrutarlo con la mayor fidelidad posible a la experiencia original.

Hoy, los avances en inteligencia artificial están abriendo nuevas posibilidades para la preservación del software. El análisis de código, la descompilación y la recompilación asistidos por IA permiten abordar la recuperación de videojuegos clásicos y comprender su funcionamiento interno de formas que hasta hace poco resultaban mucho más difíciles.

Este proyecto es también una oportunidad para explorar esas posibilidades: combinar las herramientas de desarrollo actuales con el trabajo de quienes han hecho posibles estas tecnologías, preservando al mismo tiempo el juego original y su esencia.

En definitiva, es un pequeño homenaje personal a un clásico que siempre he disfrutado, y a todos aquellos videojuegos que merecen seguir siendo jugables para las próximas generaciones.

Hay juegos que merecen volver a jugarse, no solo ser recordados.


### Qué es esto

*Double Dragon II Recompiled – CRT Edition* ejecuta en un PC el propio programa del juego de NES. En tiempo de compilación, NESRecomp traduce las instrucciones 6502 de la ROM a C nativo que reproduce la actividad del bus de cada ciclo de CPU. En tiempo de ejecución, el código de PPU, APU, mapper, DMA y entrada de NESRecomp, con precisión de ciclo, aporta el resto de la consola. Esto es recompilación estática, no un port del código fuente ni un emulador de ROM genérico.

CRT Edition añade una capa de presentación en el host: suavizado de cámara, character glide, imágenes adicionales entre fotogramas de la máquina, correcciones de sprites y HUD, recorte de bordes y shaders CRT GLSL. Estas funciones solo afectan a la imagen mostrada. No parchean la ROM ni modifican la lógica del juego.

La máquina NES sigue corriendo a su frecuencia NTSC nativa de 60,0988 fotogramas por segundo. **Pictures per second** es una frecuencia de presentación: a 240 imágenes/s, el host presenta unas tres imágenes adicionales entre fotogramas de la máquina. No hace que el juego vaya más rápido.

| Capa | Responsabilidad |
|---|---|
| Juego recompilado | Las instrucciones 6502 de la ROM, traducidas a C nativo |
| Hardware de NES | Modelos de PPU, APU, mapper, DMA y entrada con precisión de ciclo |
| Extras de presentación | Suavizado de cámara, character glide, imágenes adicionales, correcciones de sprites/HUD/recorte (solo presentación) |
| Shaders CRT | GLSL de una sola pasada aplicado después de componer la imagen de NES (solo presentación) |

### Requisito de ROM

No se incluye ninguna ROM. Para compilar y jugar, debes aportar una copia de *Double Dragon II: The Revenge* para NES, USA Rev 1, obtenida legalmente.

- La compilación requiere la ROM en el momento de configurar. La ruta predeterminada es `dd2.nes` en la raíz del repositorio; `-DDD2_ROM=/path/to/rom.nes` selecciona otro archivo.
- Se necesita la misma copia en tiempo de ejecución. El launcher verifica la imagen seleccionada y rechaza **PLAY** si no coincide con la compilación.
- Otras regiones y revisiones no son compatibles con este port.

### Características

#### Movimiento suave

- **Camera smoothing** suaviza el escenario entre los pasos de cámara del juego. Los modos son **Off**, **Scenery only** (predeterminado) y **Scenery and characters**.
- **Character glide** mueve a Billy, Jimmy y los enemigos entre las posiciones de 30 Hz del juego. Nunca los dibuja por delante del juego y se queda como máximo una actualización de 30 Hz por detrás; los golpes y las poses aparecen cuando el juego los activa. Character glide también dibuja todos los sprites, así que elimina el parpadeo por sí solo.
- **Pictures per second** ofrece 60 (off), 120, 180 o 240 imágenes por segundo del host. Las imágenes adicionales mueven la cámara y los personajes por fracciones de píxel. Esto es solo presentación; la frecuencia de la máquina NES no cambia.

#### Imagen más limpia

- **No sprite flicker** dibuja todos los sprites en cada fotograma en un orden fijo, en lugar del límite de ocho por línea de la NES. La fila se fuerza a On y queda deshabilitada mientras Character glide está activado.
- **Steady HUD line** evita que la muesca negra sobre el HUD tiemble.
- **Edge crop** oculta los bordes de pantalla donde la NES dibuja basura de scroll. Los presets son **Off**, **Standard** (8 px arriba y a los lados, 10 px abajo; predeterminado), **More** (12 px) y **Custom** mediante `config.ini`.

#### Shaders CRT

La fila **Settings → Display → Shader** del launcher lista cuatro presets GLSL de una sola pasada copiados desde `assets/shaders`:

<p align="center">
  <img src="assets/images/launcher-display.jpg" alt="Launcher de Double Dragon II CRT, página de ajustes Display" width="900">
</p>

*La página **Settings → Display** del launcher elige el shader, el modo de pantalla completa, la escala entera y VSync. Los cuatro presets de la tabla se aplican sobre la imagen del juego.*

| Etiqueta del launcher | Archivo | Aspecto |
|---|---|---|
| Crt Fast | `crt-fast.glslp` | Scanlines rápidas, máscara RGB y un poco de brillo; muestreo nearest del origen |
| Crt Soft | `crt-soft.glslp` | Desenfoque de fósforo más amplio, scanlines suaves y un tono cálido |
| Crt Warm | `crt-warm.glslp` | Sangrado de croma estilo composite con un punto blanco cálido |
| Crt Sharp | `crt-sharp.glslp` | Píxeles duros, scanlines finas de alto contraste y una máscara fina |

La selección se guarda en `config.ini` bajo `[Display] Shader` y se restaura en arranques posteriores. **None** (el valor predeterminado) usa la ruta de presentación SDL normal. Si falta un preset, o el renderizador no tiene OpenGL 3.3 de escritorio, se usa la salida SDL. Las capturas y las superposiciones del menú no se filtran.

#### Calidad de vida

- Navegador de save states de doce ranuras (**F7**) y navegador de rewind (**F8**).
- Dos jugadores locales; las asignaciones de teclado y mando se configuran en el launcher.
- Pantalla completa, escala entera, VSync y control de volumen.
- Menú en juego para los ajustes de presentación de DD2, además de las secciones Graphics, Audio, Controls y System de NESRecomp.


### Ajustes en juego

Abre el menú en juego con **Escape** o el botón de hombro derecho del mando (**RB**). Las filas de DD2 aparecen en **Smooth scrolling** y **Picture**; NESRecomp añade **Graphics**, **Audio**, **Controls** y **System**.

<p align="center">
  <img src="assets/images/runtime-menu.jpg" alt="Menú en juego de Double Dragon II CRT, página Smooth scrolling" width="900">
</p>

*El menú en juego se abre con **Escape** o **RB**. Su página **Smooth scrolling** contiene Camera smoothing, Character glide y Pictures per second; la captura muestra 240 imágenes/s.*

| Sección | Fila | Predeterminado | Opciones y efecto |
|---|---|---|---|
| Smooth scrolling | Camera smoothing | Scenery only | Off, Scenery only, Scenery and characters |
| Smooth scrolling | Character glide | On | Desliza los personajes entre las posiciones de 30 Hz; también dibuja todos los sprites |
| Smooth scrolling | Pictures per second | 60 (off) | 60, 120, 180 o 240 imágenes por segundo del host |
| Picture | No sprite flicker | On | Dibuja todos los sprites en un orden fijo; se fuerza a On mientras Character glide está activado |
| Picture | Steady HUD line | On | Evita que la muesca negra sobre el HUD tiemble |
| Picture | Edge crop | Standard | Off, Standard, More, Custom (config.ini) |

Los cambios se aplican al instante y se guardan bajo `[Game]` en `config.ini`. Para un recorte personalizado, define `OverscanTop`, `OverscanBottom`, `OverscanLeft` y `OverscanRight`.

### Controles

Estos son los valores predeterminados. Reasígnalos en la página **Controller** del launcher.

| Acción | Teclado | Mando |
|---|---|---|
| Mover | Flechas | D-pad o stick izquierdo |
| A | Z | A |
| B | X | X |
| Select | `\` | Back |
| Start | Enter | Start |
| Menú en juego | Escape | RB |
| Navegador de save state | F7 | Back + L3 |
| Navegador de rewind | F8 | Back + R3 |
| Avance rápido (mantener) | Tab | RT |
| Pantalla completa | F11 | — |
| Captura | F12 | — |

El jugador 2 no tiene teclas asignadas por defecto. Conecta un segundo mando o asigna teclas en el launcher. El modo para 2 jugadores de la pantalla de título usa la entrada asignada al segundo jugador.

### Botones de ataque fijos

Novedad de **Windows v2.2**. En el juego original, el puñetazo y la patada cambian de botón al girar. Con este MOD opcional, **A siempre da un puñetazo y B una patada hacia atrás**, mires a la derecha o a la izquierda. El ajuste se aplica a los dos jugadores locales.

#### Cómo activarlo

Durante la partida, pulsa **Escape → Mods → Fixed attack buttons → On**.

<p align="center">
  <img src="assets/images/fixed-attack-buttons.png" alt="Menú Mods durante la partida con Fixed attack buttons en On" width="640">
</p>

También puedes elegir **Mods → Fixed attack buttons** en el launcher antes de pulsar **PLAY**. La opción viene desactivada y recuerda tu elección al cerrar el juego. Vuelve a **Off** para recuperar los controles direccionales originales.

| Con el MOD activado | Botón NES | Teclado predeterminado | Mando predeterminado |
|---|---|---|---|
| Puñetazo hacia delante | A | Z | A |
| Patada hacia atrás | B | X | X |
| Salto | A+B | Z+X | A+X |

Pulsa **A** justo al levantarte después de un salto o un derribo para ejecutar el uppercut potente. El juego sigue decidiendo el momento válido y los movimientos contextuales. Solo cambiamos la lectura de los ataques nuevos al mirar a la izquierda. Se conservan las asignaciones, la ROM y las partidas guardadas.

Mantén juntos el ejecutable de esta compilación y la carpeta `mods/packages`. El manifiesto selecciona una función que las versiones anteriores no incluyen. La elección se guarda en `mods/state.toml`. Consulta las [notas de diseño y verificación](docs/fixed-controls.md).

### Selector de niveles

Disponible desde Windows v2.3 para partidas locales. El MOD viene desactivado.

1. Antes de confirmar **1P PLAY** o **2P PLAY**, pulsa **ESC → Mods → Level select → On**.
2. Abre **Starting mission** con **Enter** o **A**. Elige una de las nueve misiones con las flechas o la cruceta y confirma. También puedes hacer clic en una misión. **ESC** o **Retroceso** cancelan la lista abierta.
3. Cierra el menú con **ESC** y pulsa **Start** en la pantalla de selección de jugadores. Por ejemplo, **5 - Forest of Death** empieza en el bosque.

El MOD viene desactivado. La elección se guarda en `mods/state.toml` para las partidas nuevas. Cambiarla durante una partida conserva el nivel actual, las partidas guardadas y la opción de continuar. Se mantienen las reglas de dificultad del juego. Conserva el ejecutable recompilado junto a `mods/packages`. Consulta las [notas de implementación y pruebas](docs/level-select.md).

### Selector de personajes

![Linda, Chin Taimei, Ninja Boss, Abobo, Burnov y Right Arm](assets/images/character-select.png)

**Novedad de Windows v2.4.** Juega en solitario o elige una pareja para
el cooperativo local. Los dos jugadores pueden usar al mismo personaje.

1. Antes de confirmar **1P PLAY** o **2P PLAY**, abre **Esc → Mods → Character select**.
2. Abre **Player 1 character** o **Player 2 character**. Elige un personaje y pulsa **Enter** para guardar o **Esc** para cancelar.
3. Vuelve al título e inicia una partida nueva. **Continuar** y las partidas guardadas mantienen la pareja que ya estaba jugando.

Mantén **Arriba + un botón de ataque** para el especial. **A+B** salta.
Con **Fixed attack buttons** activado, **A** siempre ejecuta el primer
ataque y **B** el segundo. Con la opción desactivada, los botones cambian
según la dirección en la que miras.

| Personaje | Primer ataque | Segundo ataque | Especial |
|---|---|---|---|
| Linda | Puñetazo | Patada | Codazo |
| Chin Taimei | Golpe con arma | Patada baja | Voltereta con cambio de línea |
| Ninja Boss | Puñetazo | Patada | Estrella ninja |
| Abobo | Puñetazo | Patada en avance | Puñetazo fuerte |
| Burnov | Puñetazo | Puñetazo fuerte | Embestida |
| Right Arm | Puñetazo | Segundo golpe | Embestida |

**Dificultad e historia.** Los perfiles nuevos arrancan con el selector
activo, Abobo en P1 y dificultad inicial extrema. Desactívalo antes de
empezar para recuperar los ajustes originales. Un personaje especial en
cualquiera de los dos puestos abre las nueve misiones en cualquier
dificultad. Abobo en P1 tiene introducción ilustrada y transición
*Love Takes Flight* propias; los otros cinco comparten por ahora la
historia original.

**Combate en pareja.** Los seis pueden recoger armas y agarrar a rivales
aturdidos. En **2P B** puedes dañar a tu compañero. Se conservan los colores
originales del luchador, del objeto y del rival. Algunas acciones usan
poses adaptadas y la posición de la mano puede variar.

**Presentación del combate, H11–H12.** Abobo muestra el gesto de lanzamiento
al soltar un objeto y conserva su aspecto cuando Burnov lo agarra. Los seis
personajes alternan poses durante la patada giratoria aérea. Salta y pulsa
ataque cerca del punto más alto. Consulta las [pruebas de movimientos](docs/character-select.md)
y la [arquitectura](docs/architecture.md).
[Notas de la versión](packaging/RELEASE_NOTES_v2.4.md#español) · [Arquitectura](docs/architecture.md) · [Pruebas de movimientos](docs/character-select.md) · [Perfiles de historia](docs/story-routes.md) · [Six Paths of Revenge](docs/Personajes%20Especiales/README.md) · [Investigación](docs/character-select-research.md)

### Opciones de línea de comandos

Puedes pasar una ruta de ROM como primer argumento que no sea una opción; sin ella, el launcher usa su ruta en caché o seleccionas una imagen en el Dashboard. La imagen se verifica antes de jugar. Estas opciones se aplican a una sola ejecución y no se escriben de vuelta en `config.ini`:

| Opción | Efecto |
|---|---|
| `--smooth <0-2>` | Suavizado de cámara: 0 off, 1 scenery only, 2 scenery and characters |
| `--char-smooth <0-1>` | Character glide |
| `--present-rate <N>` | Imágenes por segundo del host; 0 presenta una por fotograma de la máquina |
| `--present-scale <K>` | Escala interna de la imagen, 1–6 (predeterminado 4) |
| `--no-sprite-limit <0-1>` | Dibuja los sprites que descarta el límite de ocho por línea |
| `--hud-split-fix <0-1>` | Línea HUD estable |
| `--overscan <T,B,L,R>` | Recorta píxeles arriba, abajo, izquierda y derecha |
| `--smooth-margin <N>` | Margen de suavizado en píxeles, 1–12 (predeterminado 3) |
| `--smooth-ease <0-1>` | Suaviza la entrada y salida de velocidad de la cámara |
| `--scroll-log <FILE>` | Registro de diagnóstico del scroll del escenario y la extensión de los sprites |
| `--oam-log <FILE>` | Registro de diagnóstico de las 64 entradas de sprites del fotograma |
| `--scroll-line <N>` | Línea del escenario muestreada por el registro de scroll (predeterminado 100) |

### Compilar desde el código fuente

Compila el juego desde el código fuente como se describe a continuación.

#### Requisitos previos

| Requisito | Notas |
|---|---|
| Git | Un clon con soporte de submódulos |
| CMake | 3.20 o posterior |
| Python | 3.11 o posterior; lo usan los scripts del recompilador en tiempo de compilación |
| Compilador | C11 y C++17; validado con llvm-mingw Clang 23.1.4 (x64, UCRT) |
| Herramienta de compilación | Ninja (validado) u otro generador de CMake |
| SDL2 | Incluido en `nesrecomp/runner/external/SDL2` para las compilaciones de Windows; paquete de desarrollo del sistema en otros casos |

#### Windows x64 (validado)

Desde PowerShell, en el directorio que contendrá el clon:

```powershell
git clone --recursive https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition.git
cd Double-Dragon-II-Recompiled-CRT-Edition
Copy-Item C:\path\to\dd2.nes .\dd2.nes
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Para mantener la ROM en otro lugar, pasa su ruta al configurar:

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DDD2_ROM="C:\path\to\dd2.nes"
```

El ejecutable se genera en `build\Double Dragon II CRT.exe`. La primera configuración ejecuta el recompilador y puede tardar; las compilaciones posteriores reutilizan las fuentes generadas. La compilación copia `assets/shaders` y las DLLs de tiempo de ejecución necesarias junto al ejecutable.

Si clonaste sin `--recursive`, inicializa los submódulos antes de configurar:

```powershell
git submodule update --init --recursive
```

Validamos la versión original de Windows con CMake 4.5, Ninja 1.13.2 y llvm-mingw Clang 23.1.4 (UCRT, x86_64). Para el MOD usamos Visual Studio 2026 Build Tools x64. Puedes repetir las pruebas con Python 3.9 o posterior y la ROM local USA Rev 1.

```powershell
cmake -S . -B build-fixed-mod -G "Visual Studio 18 2026" -A x64
cmake --build build-fixed-mod --config Release --target dd2recomp --parallel 4
python tools/test_fixed_attacks.py "build-fixed-mod/Release/Double Dragon II CRT.exe"
```

#### Opcional: código de RAM totalmente nativo

El juego copia un pequeño bloque de código en RAM en tiempo de ejecución. Sin `capture.txt`, ese bloque se ejecuta en el intérprete integrado de NESRecomp. CMake detecta `capture.txt` automáticamente si está presente. La cabecera de `tools/capture.sh` muestra una receta de compilación y captura sin interfaz para shells POSIX. El juego funciona correctamente de ambas formas.

### Estado de las plataformas

| Plataforma | Estado |
|---|---|
| Windows x64 | Compilación y tiempo de ejecución validados |
| Linux | Existen archivos de compilación y rutas POSIX, pero la compilación y la ejecución en Linux de este port no están validadas |
| macOS | No validado para este port |

La compilación de Windows es el objetivo compatible y probado. El motor y el launcher conservan sus propias rutas de plataforma, pero eso no implica soporte para este port.

### Cómo funciona

Los extras de presentación están en `src/dd2_extras.c` y `src/dd2_smooth.c` y usan la interfaz `HOST_EXTRAS` de NESRecomp:

- El suavizado de cámara lee el scroll por línea de la PPU, sigue su velocidad a lo largo de ciclos completos de los ritmos de scroll irregulares de DD2 (2,2,3,1 caminando; 3,1,2 corriendo) y redibuja solo el escenario en la posición suavizada.
- Character glide lee la lista de sprites en un orden fijo, la divide en personajes, los empareja fotograma a fotograma y los dibuja hasta una actualización de 30 Hz por detrás del juego.
- Con una frecuencia de imágenes superior a 60, el host solicita imágenes entre fotogramas de la máquina y las dibuja a escala interna 4x por defecto, de modo que un paso puede ser una fracción de un píxel de NES.
- Los shaders CRT son GLSL de una sola pasada que se aplica después de componer la imagen de NES. Nunca tocan el estado de la máquina ni la salida de capturas sin filtrar.

`notes.txt` recoge las mediciones de tiempos que sirvieron de base para el trabajo de suavizado.

### Desarrollo asistido por IA

Este proyecto es también una oportunidad para explorar el potencial de la inteligencia artificial actual aplicada a la ingeniería de software.

El desarrollo se ha llevado a cabo utilizando herramientas de IA con acceso gratuito, principalmente DeepSeek y ChatGPT, sin recurrir a suscripciones ni API de pago.

El objetivo es poner estas tecnologías a prueba en un proyecto real, explorando su capacidad para ayudar en tareas de análisis de código, descompilación, recompilación, depuración y desarrollo de software.

Más que hablar de lo que la IA podría llegar a hacer, este proyecto ofrece una oportunidad práctica para descubrir lo que realmente se puede conseguir con las herramientas de inteligencia artificial disponibles gratuitamente en la actualidad.

### Licencia

El código original y los presets de shaders de este repositorio se distribuyen bajo la [PolyForm Noncommercial License 1.0.0](LICENSE). Es una licencia source-available, no una licencia de código abierto de la OSI. Permite el uso, la modificación y la distribución no comerciales según sus términos; el uso comercial no está licenciado. Las redistribuciones deben incluir los términos de la licencia y el aviso requerido (Required Notice) de [NOTICE](NOTICE).

NESRecomp también se distribuye bajo PolyForm Noncommercial 1.0.0; recomp-ui bajo MIT. Otros componentes de terceros tienen sus propias licencias. Consulta `nesrecomp/`, `recomp-ui/` y sus archivos de licencia. La ROM del juego y los recursos del juego no forman parte de este proyecto.

### Agradecimientos

- **Matthew Stanley ([mstan](https://github.com/mstan))** creó [NESRecomp](https://github.com/mstan/nesrecomp), el motor de recompilación estática y backend NES con precisión de ciclo sobre el que se basa este port, y [recomp-ui](https://github.com/mstan/recomp-ui), la interfaz del launcher. Este repositorio fija el submódulo oficial `nesrecomp` en `3bf283f` y `recomp-ui` en `93e1bf6`; se aplican sus licencias.
- **gabbycat4** creó [DD2Recomp](https://github.com/gabbycat4/DD2Recomp), el proyecto original de recompilación de Double Dragon II con mejoras adicionales, en el que se basa este fork.

Gracias a ambos.

### Créditos

- *Double Dragon II: The Revenge* fue desarrollado por Technōs Japan. Double Dragon y las marcas relacionadas pertenecen a sus respectivos propietarios.
- Este es un proyecto fan no oficial, sin relación ni respaldo de los titulares de los derechos.


---

[English](#english) | [Español](#español)
