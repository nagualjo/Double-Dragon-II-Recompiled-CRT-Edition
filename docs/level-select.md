# Level select for DD2

[English](#level-select-for-dd2) · [Español](#selector-de-niveles-para-dd2) · [Project milestones](hitos/README.md)

## What a player should see

With a fresh profile, **Escape → Mods → Level select** is off and **Starting mission** is dimmed. Turn it on and press Enter on the mission field. The dot marks the saved value. Move the highlight and confirm with Enter, or cancel with Escape. The choice survives a restart. See the [player guide](../README.md#level-select).

The choice applies when a local player confirms 1P or 2P on the player selection screen. Opening the menu during gameplay does not reload the scene. Turning the feature off restores the normal start and keeps the previous choice available.

## Integration

We used a separate [package](../mods/packages/dd2.levels/1.0.0/manifest.toml) and a [compiled plugin](../mods/level_select.c) for the USA Rev 1 image. The host owns option validation, persistence and the local-only policy. Keep the rebuilt executable alongside its manifests. The old Windows v2.2 binary lacks the new hook.

The runtime menu normally steps through choice values when the player presses Enter. Our [ImGui adapter](../src/dd2_level_menu.cpp) adds a dropdown to the **Starting mission** mod option. We scope the CMake redirects to the ImGui row renderer and the cycle menu's input and close calls. The adapter reads the host's choice labels and delegates changes to its normal setter. This preserves its enabled checks and error reporting. The row key depends on catalog order, so the adapter checks the mod key prefix, type and label. When updating the pinned UI or changing the option label, rerun the window test and inspect the list.

## Why we select the first area

We matched the names and positions in the [area table](#misiones-y-áreas-del-desensamblado) against the local USA Rev 1 cartridge and the original transition scenes. Undersea Base, Trap Room and Final Confrontation start at the first area of their respective sequences.

The hook at CPU `$ED7C` runs after the player selection and Continue handling and before the prologue and area initialization. The verified USA Rev 1 code calls `$FAAA` at that site. The public annotated bank calls `$FA91`, so the plugin uses the local eight-byte signature and PRG offset `0x1ED7C`. A real Continue already has bit 6 of `$35` set and takes precedence. For a new game in missions 2–9, that bit tells the original initializer to keep the area written to `$0422`. The game consumes it at `$EE66` and initializes the scene and players. [Hook signature](../game.toml) · [Implementation and rationale](#por-qué-el-enganche-está-en-ed7c).

## Local checks

Run these commands from the project root with the matching local dump and a Windows x64 build.

```powershell
$exe = "build-level-select/Release/Double Dragon II CRT.exe"
python -B tools/test_level_menu.py $exe
python -B tools/test_level_select.py $exe
python -B tools/test_fixed_attacks.py $exe
```

- The [hidden SDL test](../tools/test_level_menu.py) drives Escape, arrows and Enter through the host. It checks cancel, confirmation, persistence and the Mission 9 area after two starts. It uses the pinned host's loopback test driver, dummy audio/video and a temporary catalog.
- The [game test](../tools/test_level_select.py) checks the [original 3,000-frame reference](fixed-controls.md), all nine starts and distinct pictures, a changed preference on load, Game Over with and without a Continue, both players with fixed attacks and a malformed selection. The Mission 2 completion flag is injected to exercise the game's transition to Mission 3.
- For the visual check, open the list on a fresh 3× window, move to Mission 5, cancel and reopen. The saved dot stays at 1. Confirm 5, close the menu and start a game. The forest should appear. Smaller windows scroll the list. Check that changes while playing leave the current scene intact.

In the Windows v2.3 results, a Mission 5 state still loaded area 5 with Mission 8 selected. After Game Over in Mission 6, an accepted Continue restored area 6 and four lives. Starting a new game from the same Game Over state used area 12, the start of Mission 8. The [test matrix](#verificación-de-partida-nueva-continue-y-carga) identifies what was driven through input and what was prepared by the harness. [v2.3 verification record](../PROGRESS.md#selector-de-niveles--entrega-local).

---

## Selector de niveles para DD2

El mod de Windows v2.3 permite elegir una misión antes de confirmar **1P PLAY** o **2P PLAY**. La preferencia se guarda en `mods/state.toml`. Al abrir la lista, el punto marca la elección guardada. Enter confirma y Esc cancela. El desplegable usa el mismo validador del menú de mods. La primera versión de la interfaz recortaba la última fila y aplicaba la escala dos veces en ventanas grandes. El adaptador ajustó el tamaño y permite desplazar la lista cuando falta espacio. [Instrucciones de uso](../README.md#selector-de-niveles) · [Adaptador de menú](../src/dd2_level_menu.cpp) · [Notas de v2.3](../packaging/RELEASE_NOTES_v2.3.md#español).

### Misiones y áreas del desensamblado

El menú ofrece nueve misiones. El juego usa `$0422` para identificar 15 áreas jugables. Los nombres del desensamblado y la tabla `tbl_A453_positions` del banco 06 identifican las áreas y sus posiciones iniciales de cámara y jugador. Los 15 pares de punteros coinciden con la copia local USA Rev 1. Las cartelas y las escenas de transición observadas en el ejecutable original sirvieron para asociar esos índices con las nueve misiones del menú. [Constantes de área](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_val.inc#L80-L94) · [Tabla de posiciones](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_06.asm#L7657-L7702) · [Valores del selector](../mods/level_select.c).

| Misión / Mission | Nombre de referencia / Reference name | Área de arranque / First area | Áreas de la misión / Areas | Fila inicial en el banco 06 / First row |
| --- | --- | --- | --- | --- |
| 1 | Into the Turf (Rooftops en el menú) | `$00` (0) | `$00` | `$A453` |
| 2 | At the Heliport | `$01` (1) | `$01` | `$A457` |
| 3 | Battle in the Chopper | `$02` (2) | `$02` | `$A45B` |
| 4 | Undersea Base | `$03` (3) | `$03–$04` | `$A45F` |
| 5 | Forest of Death | `$05` (5) | `$05` | `$A467` |
| 6 | Mansion of Terror | `$06` (6) | `$06` | `$A46B` |
| 7 | Trap Room | `$07` (7) | `$07–$0B` | `$A46F` |
| 8 | The Double Illusion | `$0C` (12) | `$0C` | `$A483` |
| 9 | Final Confrontation | `$0D` (13) | `$0D–$0E` | `$A487` |

Esta correspondencia explica el salto de `$07` a `$0C` en los arranques del menú. Las áreas `$08–$0B` son las otras cuatro salas de Trap Room. El inicio de la misión 9 usa `$0D` para conservar su primer tramo antes de la arena de `$0E`.

### Por qué el enganche está en ED7C

1. El bucle nativo atiende primero el posible Continue en `$F2E9` y la confirmación de jugadores en `$F3DF`. Al llegar a `$ED7C`, el juego ya dispone del modo 1P o 2P y aún no ha inicializado el área. Ese orden permite leer la decisión definitiva del jugador una sola vez. [Bucle del banco fijo](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_FF.asm#L7657-L7667) · [Ruta de Continue](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_FF.asm#L8553-L8564).
2. El plugin comprueba el desplazamiento PRG `0x1ED7C` y la firma de ocho bytes con CRC32 `BFE88625` del cartucho local. La referencia pública muestra una llamada a `$FA91` en ese punto. En la copia USA Rev 1 comprobada, la llamada va a `$FAAA`. El desensamblado permite seguir el flujo y la firma identifica la revisión ejecutada. En los listados, el desplazamiento de archivo incluye la cabecera iNES de 16 bytes. [Firma del enganche](../game.toml) · [Plugin](../mods/level_select.c).
3. Si el bit `$40` de `$35` ya está activo, la decisión pertenece a Continue. En una partida nueva con una misión de 2 a 9, el plugin escribe el área en `$0422` y activa ese bit después de que pasó la comprobación de Continue. El área seleccionada hace que el juego salte el prólogo de la primera misión. El inicializador comprueba el bit antes de la escritura de `$EE33`, conserva el área elegida y limpia el bit al actualizar las banderas en `$EE66`. El juego construye su mapa, actores y estado inicial mediante sus rutinas normales. Misión 1 y entradas inválidas conservan el arranque ordinario. [Inicializador original](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_FF.asm#L7748-L7775) · [Paquete del selector](../mods/packages/dd2.levels/1.0.0/manifest.toml).

Una escritura en la interfaz habría ocurrido antes de que la rutina inicial decidiera el área. Una escritura durante la partida podría sustituir el área antes de que sus recursos y actores estuvieran listos. El enganche permite que el juego entre con el contexto completo y mantenga su avance, sus puntos de control y la carga de estados.

### Verificación de partida nueva, Continue y carga

Los resultados corresponden a la compilación local de v2.3 para Windows x64. Se revisaron el registro `build-level-checks/missions.log`, los casos del arnés y el [registro de la entrega](../PROGRESS.md#selector-de-niveles--entrega-local). El arnés trabaja con catálogos temporales y, salvo donde se indica una preparación, lleva el juego por entradas de mando. [Pruebas de juego](../tools/test_level_select.py) · [Prueba de menú](../tools/test_level_menu.py).

| Caso | Preparación y entrada | Resultado comprobado |
| --- | --- | --- |
| Partida nueva | Confirmar los nueve arranques y leer la RAM y la imagen en el fotograma 1069 | Las nueve áreas coinciden con la tabla. Hay nueve capturas distintas, P1 activo, cuatro vidas y dificultad normal. Los bits de pausa y Continue ya están descartados. |
| Carga | Guardar la misión 5 en el fotograma 1030, elegir misión 8 y cargar el estado | Se conserva el área 5. La preferencia de misión 8 queda disponible para el próximo inicio. |
| Continue | Llegar a Game Over en la misión 6, guardar el estado, elegir misión 8 y aceptar el Continue nativo | En el fotograma 2500, P1 vuelve al área 6 con cuatro vidas. |
| Partida nueva después de Game Over | Cargar el mismo estado de Game Over y empezar de nuevo desde el menú | En el fotograma 2500, P1 tiene cuatro vidas en el área 12, inicio de la misión 8. |
| Avance nativo | Empezar en misión 2 y preparar solo el indicador de fin de área en el fotograma 1040 | El juego carga el área 2, inicio de la misión 3. Es una prueba de transición con evento preparado. |
| Compatibilidad y referencia | Iniciar misión 5 en 2P con Ataques fijos. Repetir la ruta de Original con perfil nuevo, selector apagado con misión 9 guardada y selector activo en misión 1 | Ambos jugadores activos y puñetazo fijo de P1 mirando a la izquierda. Los tres perfiles reproducen los 3.000 fotogramas de referencia. El valor inválido `42` conserva el inicio de la misión 1. |

La prueba de menú interactúa con la ventana SDL simulada por teclado y verifica cancelación, confirmación, reinicio y dos arranques de misión 9. Quedaron fuera de la entrega local el mando físico, el lanzador previo a **PLAY**, Linux y las partidas en red. Los [comandos de reproducción](#local-checks) usan un ejecutable local de Windows y la ROM indicada por el usuario.
