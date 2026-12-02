# DD2Recomp migration to modern NESRecomp

Work tree: `C:\DD2-MIGRATION\04-DD2-WORK`. Reference sources are read-only:
`01-DD2-ORIGINAL`, `02-NESRECOMP-OFFICIAL`, `03-SUPERMARIO-REFERENCE`, `05-ROM`.

## Decisions

- Use the official `mstan/nesrecomp` master pinned at `3bf283f` rather than the
  old `dd2-240hz` fork. The official engine already contains the fork's
  240 Hz work (present-rate / present-phase, emulation thread, window pacing;
  PR #99, merge `3f7421c`) plus newer shader, audio, launcher and SDL work.
- Use recomp-ui `93e1bf6` (the version pinned by SuperMarioBrosNESRecomp
  1.12.14) because it has the NES-relative shader preset picker used by the
  launcher's Display section.
- Keep `src/dd2_extras.c` and `src/dd2_smooth.c`: the new engine retained the
  `cyc_host_extras.h` / `cyc_render.h` interfaces they use, so the DD2
  presentation features (smooth camera, character glide, no sprite limit,
  HUD split fix, edge crop, in-between pictures and the in-game rows) carry
  over instead of being rewritten.
- Do not set `present_from_snapshot`: DD2's `present` reads live PPU state for
  each in-between picture, so the sequential 240 Hz path is intentionally
  retained.
- Ship CRT/scanline GLSL presets under `assets/shaders` and stage them with
  `NESRECOMP_SHADER_PRESET_DIR`; the launcher then lists them in its Shader
  row and the selection persists in `config.ini [Display] Shader`.

## Stage 0 - inventory and compatibility study (completed)

- Old project: DD2Recomp with `nesrecomp` fork at `8c619f5` and recomp-ui
  `1fb529b`; presentation additions in `src/dd2_extras.c`,
  `src/dd2_smooth.c`; `game.toml`, `seeds.txt`, `route.txt`, `notes.txt`.
- The old fork's only commits over its base are the 240 Hz window work
  (`7f9f9a6`, `443cbfc`, `8c619f5`). All of them are ancestors of official
  `3bf283f`, and the official engine extends them (`present_from_snapshot`,
  emulation thread, pacing log).
- Checked `cyc_render.h` is identical between the old fork and official
  master; `cyc_host_extras.h` only adds fields (AOE/init only), so the DD2 host
  extras remain source compatible.
- Official adds Display Shaders (`cyc_shader.c`, `[Display] Shader`), auto
  launcher/menu integration, mod runtime, shared cores and startup diagnostics.

## Stage 1 - engine and launcher update (completed)

- `nesrecomp` fetched from the local official checkout, checked out at
  `3bf283f`; all eight engine submodules initialized from local reference
  copies at their pinned commits.
- `recomp-ui` fetched from the local SMB reference, checked out at `93e1bf6`.
- Root `.gitmodules` points `nesrecomp` at
  `https://github.com/mstan/nesrecomp.git` branch `master`.
- Root `CMakeLists.txt` uses `nesrecomp_add_cycle_game` with
  `GAME_ID double-dragon-2`, `PLAYERS 2`, `REGION NTSC`, `HOST_EXTRAS`,
  `BOXART`, and `NESRECOMP_SHADER_PRESET_DIR`.
- `game.toml` updated for the modern `GAME_ID` / cycle host format; `dd2.nes`
  copied from `05-ROM` (SHA256
  `3e08783757936ddcf4a6ad3f8dd901dda227269e34a56608237172f480702752`).
- `packaging/boxart.tga` made from the existing 256x256 boxart PNG.

## Stage 2 - build (completed)

- Configured with CMake 4.5, Ninja 1.13.2 and the llvm-mingw Clang 23.1.4
  toolchain; `cmake --build build` completes.
- Binary: `build/dd2recomp.exe`.
- The pinned persistence core's `worker.cpp` uses `std::system_error` without
  including `<system_error>`; libc++ does not pull it in transitively. Root
  CMake force-includes the header for the C++ sources of
  `recomp_persistence_core`, so the submodule stays pristine.
- Build-time shader staging copies `assets/shaders` beside the executable.
- A separate clean configure/build (209 targets) also completed, and the
  clean binary ran 120 hidden frames with the CRT shader at 240 Hz.

## Stage 3 - launcher, shaders, settings (completed)

- Launcher opens from the modern recomp-ui; the Display section shows the
  Shader row with `None`, `crt-fast`, `crt-soft`, `crt-warm`, `crt-sharp`.
- All four presets compile and draw the full window; runtime screenshots were
  checked for each.
- Launcher selection persists in `config.ini`:
  `[Display] Shader = assets/shaders/crt-fast.glslp`; `SkipLauncher`,
  `WindowScale`, integer scaling, vsync, audio and the DD2 `[Game]` rows are
  written and read back.
- Shaders are single-pass GLSL with the cycle host's 0..1 `VertexCoord`
  convention and explicit `in` declarations.

## Stage 4 - runtime validation (completed)

- Game reaches Mission 1 gameplay from the title/menu with the scripted route;
  HUD split, edge crop, sprite handling, camera smoothing and character glide
  are active.
- Keyboard input: `Z`/`X`, arrows and `Return` start work through the normal
  binding path.
- Controller input: a virtual SDL controller driven over TCP (`pad` with
  `dpright`, `a`) moves and punches player 1; the physical controller is also
  opened and listed in `state.pads`.
- Two-player mode: the title menu selects `2P PLAY A`; both players appear
  with separate HUD lives, and scripted controller-2 input moves Jimmy
  independently of player 1. A physical second controller was not available
  for this run; the controller-1 virtual-pad test exercises the same SDL
  binding path.
- Audio: 48 kHz device active, `fed:true`, `underruns:0` in gameplay runs.
- 240 Hz: `PresentRate=240`, `VSync=0`; pacing logs show three in-between
  pictures per machine frame at roughly 2.73/6.90/11.07 ms, i.e. 240
  pictures/s. 120 and 180 Hz were checked too: one and two in-between
  pictures per frame respectively.
- Build and run tested with `build/dd2recomp.exe`; no shader compile errors in
  stderr.
- Headless `--scroll-log` / `--oam-log` run: 31 sprites listed, HUD line 186,
  `noLimit 1`, `droppedPx 0`, so the DD2 extras are still driving the picture.
  The first enemy wave keeps the camera locked, so smoothed-scroll movement
  was not re-measured; that code path is unchanged and the settings are
  active.

## Stage 5 - cleanup and documentation (completed)

- README refreshed: removed the old experimental-fork section, documented the
  four display-shader presets and their persistence, and updated the engine
  credits to the official `mstan/nesrecomp` master.
- Temporary probe configs, screenshots, logs, pacing captures, replay
  diagnostics and test routes were removed from `build` and the work tree;
  `build/config.ini` and the launcher window state were kept.
- No engine submodule source changes remain: the `<system_error>` build fix is
  a root-CMake compile option for `recomp_persistence_core`.

## Pending / optional follow-ups

- None required for the migration. Optional: a soak test with two physical
  controllers, and release-package/CI regeneration outside this work tree.

