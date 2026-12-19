# Architecture

## System overview

Double Dragon II CRT runs the statically recompiled USA Rev 1 game program on
NESRecomp's cycle-accurate NES hardware model. The Windows host combines that
runtime with the launcher, pause menu and CRT presentation. The owner supplies
the matching ROM locally. The build and distribution do not include it.

| Component | Responsibility |
| --- | --- |
| `game.toml`, `seeds.txt`, CMake | Identify the game and declare guarded hooks for code generation. |
| `nesrecomp/` | Compile the game and run the CPU, PPU, audio, mapper, input and mod host. |
| `recomp-ui/` | Provide the launcher and runtime menu model and renderer. |
| `src/dd2_extras.c`, `src/dd2_smooth.c` | Provide game-specific presentation and its settings. |
| `mods/` | Supply trusted plugins and their versioned manifests. |
| `src/dd2_level_menu.cpp` | Draw the mission dropdown and route its input through the existing menu. |
| `tools/test_level_*.py` | Check mission starts, continuation and the menu against the built host. |

The engine and UI are pinned submodules. Game-specific changes live in this
repository. CMake links the trusted plugins into the executable and stages
their manifests beside it. A manifest alone cannot add a plugin to an older
executable.

## Level select

The [player guide](../README.md#selector-de-niveles) explains how to select a
mission. The [design and verification notes](level-select.md) record the hook
signature, area mapping and test commands.

1. The player opens Escape, enables **Level select** in **Mods** and confirms
   a value in **Starting mission**.
2. The host validates the choice and saves it in `mods/state.toml`. The
   dropdown uses the same setter as other mod options.
3. When the player confirms a new local game, the [plugin](../mods/level_select.c)
   checks the mapped program bank and the game's continue flag. It supplies
   the first internal area for the selected mission.
4. The game initializes its own map, actors, music and progression. Continue
   and loaded states retain their own progress. Mission 1 follows the original
   start path.

The [manifest](../mods/packages/dd2.levels/1.0.0/manifest.toml) declares nine
choices, defaults the feature to off and targets the matching ROM identity.
Some missions span multiple internal areas. Mission 9 starts at area 13 and
continues into area 14. The plugin is local-only so peers cannot diverge over
a starting mission.

## Design decisions and maintenance

- The hook runs at the player confirmation boundary. This lets the original
  game initialize the selected area and preserves its difficulty rules.
- The dropdown extends the pinned ImGui renderer at the DD2 call sites in
  CMake. The host still owns validation and persistence. When updating either
  submodule, check the redirected functions and rerun the menu test.
- The plugin checks the ROM signature and physical bank. Unknown choices
  leave the original start path intact. The [fixed controls design](fixed-controls.md)
  describes the other optional plugin and its separate hook.
- The Windows package contains the executable, runtime libraries, assets,
  manifests, manual and licenses. User settings, saves, diagnostics and the
  ROM stay outside the package. Keep the executable and manifests together.

## Arquitectura en español

El juego usa la recompilación estática de NESRecomp y su modelo de hardware
NES. El lanzador y el menú proceden de `recomp-ui`. El código propio de
presentación CRT está en `src/` y los MODs en `mods/`. CMake integra los
plugins y copia sus manifiestos junto al ejecutable.

Para seleccionar una misión, el menú guarda la opción en `mods/state.toml`.
Al confirmar una partida nueva, el plugin comprueba la dirección y el banco
del programa y selecciona el primer nivel interno de la misión. El juego
inicializa el escenario, los personajes y la música. Las partidas guardadas y
la opción Continuar conservan su progreso. El MOD viene desactivado y se
limita al juego local.

El [diseño del selector](level-select.md) explica la firma del punto de
entrada, la correspondencia entre misiones y áreas y las pruebas. El
[README](../README.md#selector-de-niveles) contiene los pasos de uso. Tras
actualizar los submódulos, hay que revisar las llamadas del menú y repetir
las pruebas de misiones y de interfaz.
