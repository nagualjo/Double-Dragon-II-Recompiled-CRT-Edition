# Double Dragon II Recompiled – CRT Edition

<p align="center">
  <img src="assets/images/dd2-cartucho.gif" alt="Double Dragon II: The Revenge cartridge" width="391">
</p>

A native PC port of *Double Dragon II: The Revenge* (NES, USA Rev 1), produced with [NESRecomp](https://github.com/mstan/nesrecomp). The game's 6502 program is statically recompiled to C; NESRecomp's cycle-accurate backend supplies the NES hardware around it.

**Repository:** <https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition>

> **The ROM is not included.** You must supply a legally obtained *Double Dragon II: The Revenge* (USA, Rev 1) dump. See [ROM requirement](#rom-requirement).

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

## What this is

*Double Dragon II Recompiled – CRT Edition* runs the NES game's own program on a PC. At build time, NESRecomp translates the ROM's 6502 instructions into native C that reproduces each CPU cycle's bus activity. At run time, NESRecomp's cycle-accurate PPU, APU, mapper, DMA and input code provide the rest of the console. This is static recompilation, not a source port and not a general-purpose ROM emulator.

CRT Edition adds a host-side presentation layer: camera smoothing, character glide, extra pictures between machine frames, sprite and HUD fixes, edge cropping, and GLSL CRT shaders. These features affect only the displayed image. They do not patch the ROM or change game logic.

The NES machine still runs at its native NTSC rate of 60.0988 frames per second. **Pictures per second** is a display rate: at 240 pictures/s, the host presents about three additional pictures between machine frames. It does not make the game run faster.

| Layer | Responsibility |
|---|---|
| Recompiled game | The ROM's 6502 instructions, translated to native C |
| NES hardware | Cycle-accurate PPU, APU, mapper, DMA and input models |
| Presentation extras | Camera smoothing, character glide, extra pictures, sprite/HUD/crop fixes (display only) |
| CRT shaders | Single-pass GLSL applied after the NES picture is composed (display only) |

## ROM requirement

No ROM is included. To build and play, you must supply a legally obtained dump of *Double Dragon II: The Revenge* for NES, USA Rev 1.

- The build requires the ROM at configure time. The default path is `dd2.nes` in the repository root; `-DDD2_ROM=/path/to/rom.nes` selects another file.
- The same dump is needed at run time. The launcher verifies the selected image and refuses **PLAY** if it does not match the build.
- Other regions and revisions are not supported by this port.

## Features

### Smooth motion

- **Camera smoothing** glides the playfield between the game's coarse camera steps. Modes are **Off**, **Scenery only** (default) and **Scenery and characters**.
- **Character glide** moves Billy, Jimmy and enemies between the game's 30 Hz positions. It never draws them ahead of the game and stays at most one 30 Hz update behind; punches and poses appear when the game triggers them. Character glide also draws every sprite, so it removes flicker on its own.
- **Pictures per second** offers 60 (off), 120, 180 or 240 host pictures per second. Extra pictures move the camera and characters by fractions of a pixel. This is presentation only; the NES machine rate is unchanged.

### Cleaner picture

- **No sprite flicker** draws every sprite every frame in one fixed order instead of the NES's eight-per-line limit. The row is forced on and disabled while Character glide is on.
- **Steady HUD line** stops the black notch above the HUD from shaking.
- **Edge crop** hides the screen edges where the NES draws scrolling garbage. Presets are **Off**, **Standard** (8 px top and sides, 10 px bottom; default), **More** (12 px) and **Custom** via `config.ini`.

### CRT display shaders

The launcher's **Settings → Display → Shader** row lists four single-pass GLSL presets staged from `assets/shaders`:

<p align="center">
  <img src="assets/images/launcher-display.jpg" alt="Double Dragon II CRT launcher, Display settings page" width="900"> 
</p>

*The runtime menu opens with **Escape** or **RB**. Its **Smooth scrolling** page holds Camera smoothing, Character glide and Pictures per second; the shader selected in the launcher is applied on top of the resulting picture.*

| Launcher label | File | Look |
|---|---|---|
| Crt Fast | `crt-fast.glslp` | Fast scanlines, RGB mask and a little glow; nearest source sampling |
| Crt Soft | `crt-soft.glslp` | Wider phosphor blur, gentle scanlines and a warm tint |
| Crt Warm | `crt-warm.glslp` | Composite-style chroma bleed with a warm white point |
| Crt Sharp | `crt-sharp.glslp` | Hard pixels, thin high-contrast scanlines and a fine mask |

The selection is stored in `config.ini` under `[Display] Shader` and restored on later launches. **None** (the default) uses the normal SDL presentation path. A missing preset, or a renderer without desktop OpenGL 3.3, falls back to SDL output. Screenshots and menu overlays are not filtered.

### Quality of life

- Twelve-slot save-state browser (**F7**) and rewind browser (**F8**).
- Two local players; keyboard and controller bindings are configurable in the launcher.
- Fullscreen, integer scaling, VSync and volume controls.
- An in-game runtime menu for DD2's presentation settings, plus NESRecomp's Graphics, Audio, Controls and System sections.

## First launch

1. Start the executable:

   ```powershell
   & ".\build\Double Dragon II CRT.exe"
   ```

2. The launcher opens on the Dashboard. If no ROM is cached, select your USA Rev 1 dump. The launcher verifies the image and refuses **PLAY** for a mismatch.
3. Open **Settings → Display** and choose a **Shader**. **None** is the default; the bundled presets are listed in [CRT display shaders](#crt-display-shaders). **Browse** selects a custom `.glsl` or `.glslp` file, **Folder** opens `assets/shaders`, and **Clear** returns to **None**.
4. Press **PLAY**.

The shader selection is stored in `config.ini` under `[Display] Shader` and restored on subsequent launches. It is not exposed in the in-game menu.

Settings are saved in `config.ini` beside the executable. Save states live in `saves` beside the executable, and shader presets are staged to `assets/shaders` beside it.

## In-game settings

Open the runtime menu with **Escape** or the controller's right shoulder button (**RB**). DD2's rows appear under **Smooth scrolling** and **Picture**; NESRecomp adds **Graphics**, **Audio**, **Controls** and **System**.

<p align="center">
  <img src="assets/images/runtime-menu.jpg" alt="Double Dragon II CRT in-game menu, Smooth scrolling page" width="900">
</p>

*The launcher's **Settings → Display** page selects the shader, fullscreen mode, integer scaling and VSync. The rows below are changed in the runtime menu.*

| Section | Row | Default | Choices and effect |
|---|---|---|---|
| Smooth scrolling | Camera smoothing | Scenery only | Off, Scenery only, Scenery and characters |
| Smooth scrolling | Character glide | On | Glide characters between 30 Hz positions; also draws every sprite |
| Smooth scrolling | Pictures per second | 60 (off) | 60, 120, 180 or 240 host pictures per second |
| Picture | No sprite flicker | On | Draw every sprite in a fixed order; forced on while Character glide is on |
| Picture | Steady HUD line | On | Stop the black notch above the HUD from shaking |
| Picture | Edge crop | Standard | Off, Standard, More, Custom (config.ini) |

Changes apply immediately and are saved under `[Game]` in `config.ini`. For a custom crop, set `OverscanTop`, `OverscanBottom`, `OverscanLeft` and `OverscanRight`.

## Controls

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

## Command-line overrides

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

## Building from source

Build the game from source as described below.

### Prerequisites

| Requirement | Notes |
|---|---|
| Git | A clone with submodule support |
| CMake | 3.20 or newer |
| Python | 3.11 or newer; used by the build-time recompiler scripts |
| Compiler | C11 and C++17; validated with llvm-mingw Clang 23.1.4 (x64, UCRT) |
| Build tool | Ninja (validated) or another CMake generator |
| SDL2 | Bundled under `nesrecomp/runner/external/SDL2` for Windows builds; system development package elsewhere |

### Windows x64 (validated)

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

The current Windows build was validated with CMake 4.5, Ninja 1.13.2 and llvm-mingw Clang 23.1.4 (UCRT, x86_64). Other compilers and generators may work, but they are not validated here.

### Optional: fully native RAM code

The game copies a small block of code into RAM at run time. Without `capture.txt`, that block runs on NESRecomp's built-in interpreter. CMake picks up a `capture.txt` automatically if one is present. The header of `tools/capture.sh` shows a headless build and recording recipe for POSIX shells. The game plays correctly either way.

## Platform status

| Platform | Status |
|---|---|
| Windows x64 | Validated build and runtime |
| Linux | Build files and POSIX paths exist, but this port's Linux build and runtime are not validated |
| macOS | Not validated for this port |

The Windows build is the supported, tested target. The engine and launcher retain their own platform paths, but they are not a support claim for this port.

## How it works

The presentation extras live in `src/dd2_extras.c` and `src/dd2_smooth.c` and use NESRecomp's `HOST_EXTRAS` interface:

- Camera smoothing reads the PPU's per-line scroll, tracks its speed over whole cycles of DD2's uneven scroll rhythms (2,2,3,1 walking; 3,1,2 running), and redraws the playfield alone at the smoothed position.
- Character glide reads the sprite list in one fixed order, splits it into characters, matches them frame to frame, and draws them up to one 30 Hz update behind the game.
- With a picture rate above 60, the host requests pictures between machine frames and draws them at 4x internal scale by default, so a step can be a fraction of a NES pixel.
- CRT shaders are single-pass GLSL applied after the NES picture is composed. They never touch the machine state or the unfiltered screenshot output.

`notes.txt` records the timing measurements that informed the smoothing work.

## License

Original code and shader presets in this repository are licensed under the [PolyForm Noncommercial License 1.0.0](LICENSE). This is a source-available license, not an OSI open-source license. It permits noncommercial use, modification and distribution under its terms; commercial use is not licensed. Redistributions must include the license terms and the Required Notice in [NOTICE](NOTICE).

NESRecomp is also licensed under PolyForm Noncommercial 1.0.0; recomp-ui is licensed under MIT. Other third-party components carry their own licenses. See `nesrecomp/`, `recomp-ui/` and their license files. The game ROM and in-game assets are not part of this project.

## Acknowledgements

- **Matthew Stanley ([mstan](https://github.com/mstan))** created [NESRecomp](https://github.com/mstan/nesrecomp), the static recompilation engine and cycle-accurate NES backend this port is built on, and [recomp-ui](https://github.com/mstan/recomp-ui), the launcher UI. This repository pins the official `nesrecomp` submodule at `3bf283f` and `recomp-ui` at `93e1bf6`; their licenses apply.
- **gabbycat4** created [DD2Recomp](https://github.com/gabbycat4/DD2Recomp), the original Double Dragon II recompilation project this fork is based on.

Thank you both.

## Credits

- *Double Dragon II: The Revenge* was developed by Technōs Japan. Double Dragon and related marks belong to their respective owners.
- This is an unofficial fan project, not affiliated with or endorsed by the rights holders.
