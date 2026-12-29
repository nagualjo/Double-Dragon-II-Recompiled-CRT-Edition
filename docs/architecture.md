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

The local [character selector](character-select.md) latches both choices at
player confirmation, before level selection. The game keeps its two original
player objects. The adapter selects a fighter's attack states and contact
tables, tags its sprite slots through OAM reversal and DMA, then draws only
those slots with graphics and palettes from the player's verified cartridge.
If an NMI arrives during sprite assembly, DMA repeats the previous complete
list with its original owners. The interrupted list resumes on return from NMI.
Save states keep both the visible ranges and the unfinished actor's identity
and starting slot. [Frame tests](character-select.md)
cover both player slots, facing directions and mid-build saves.

During a grab or pickup the game hides the linked object's own animation.
The adapter reads the original player's secondary sprite from PRG bank 03
and emits it outside the fighter's owned slots. Weapons and restrained
enemies keep the scene graphics and palette. The fighter uses native poses
for each phase of the action. The mixed-pair regression compares both
parts independently.

[Story profiles](story-routes.md) determine mission order, transitions and
difficulty limits. P1 owns the shared route. Either special fighter unlocks
all paths. Abobo in P1 uses the original mission order with an illustrated
opening and two custom transitions. [Abobo release history](hitos/abobo-in-love.md).

### Level select and packaging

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

## Selector de personajes

El [selector local](character-select.md) captura las dos opciones en `$F47C`
antes de que el selector de niveles modifique las banderas. Los espacios
humanos mantienen sus identificadores en `$BF/$C0`. El perfil añade acciones
y tablas de contacto. La presentación asocia los sprites con cada actor al
construir la lista OAM, sigue su inversión y conserva la asociación hasta la
transferencia a vídeo. Cada pieza usa el banco y la paleta de su personaje.
Tanto el dibujo normal como el suavizado comparten esas funciones.

Los estados guardan la firma, las identidades y los intervalos de sprites
en `$0436–$0441`. Mientras se construye una lista para personajes especiales,
`$0442` guarda el bit de actividad y el ID del actor especial en curso.
`$0443` conserva su posición inicial en bytes. Se limpian al terminar.
Al cargar se reconstruyen tanto la lista visible como el trabajo pendiente.

Entre `$E7A2` y `$E867` una interrupción de vídeo puede encontrar el dibujo
a medias. En `$FE59` se conserva temporalmente la página de trabajo
`$0200–$02FF` y la transferencia DMA repite la última lista completa. La
inversión en `$D0E2` deja intactos los intervalos pendientes. En `$EC21`
se repone la página antes de salir de la interrupción. El juego ejecuta
sus rutinas originales y conserva los tiempos de transferencia. La prueba
`tools/test_character_frames.py` cubre el guardado dentro de esa construcción.

### Armas y rivales agarrados

La animación de Billy o Jimmy puede contener una orden `$06` que dibuja el
segundo objeto asociado a `$044A + jugador`. Durante el agarre, la animación
propia del rival pasa a `$7F`. Al reemplazar el cuerpo se perdía también el
rival. Algunas tablas de los enemigos solo contienen dos variantes de esa
orden. Linda podía consultar fuera de la lista al llevar ciertas armas.

En `$E938`, solo para un actor especial, se omite la referencia de la tabla
del enemigo con el valor nativo `$FF`. `linked_sprite` consulta la orden
del jugador en el banco PRG 03 del cartucho, aun cuando esté activo el
banco de Chin. Valida el índice, la longitud de la orden y los punteros.
`draw_linked_sprite` interpreta los formatos 1 y 2, aplica el volteo y
el recorte de `$EA7B` y respeta el límite de la lista. Dibuja la segunda
figura antes o después del cuerpo según su posición en la tabla, siempre
fuera del intervalo al que se aplica la paleta especial. `interaction_pose`
elige el gesto del luchador sin intervenir en el cálculo de contacto.
En el alcance de H9, se corrige la posición de las piezas en la fase
de alcance del bastón y en el agarre sostenido. Las correcciones se expresan
en píxeles y se reflejan al girar. El recorte usa las mismas coordenadas y
reglas que las demás piezas. La prueba `--edges` comprueba ambos bordes
laterales, el límite vertical del área visible y planos con distinta altura.
La animación del segundo objeto y el cálculo de contacto conservan sus datos
del juego.

`tools/test_character_pairs.py` contrasta las piezas adicionales con las de
Billy y Jimmy. La opción `--campaigns` verifica la progresión por eventos
de cierre simulados, la secuencia final y el reinicio. Los puntos de control
y las capturas se crean en un perfil temporal.

### Menús

Los tres desplegables comparten la navegación, con un único propietario por lista.
Las pruebas de menú arrancan con un perfil temporal y el catálogo completo.

## Story routes · rutas de historia

Un perfil de P1 selecciona una clave de versión al empezar una partida.
La clave y el temporizador de presentación viajan en el estado del juego.
`mods/story_progression.c` activa la tarjeta al entrar en un área o en
el epílogo. `src/dd2_story_card.c` compone el panel sobre la presentación,
con el mismo buffer que usan la ventana y las capturas. La tecla Select
oculta el panel de texto. Las transiciones ilustradas de Abobo se componen en
`src/dd2_story_intro.c` y usan el bucle de espera de la escena nativa. La
presentación se recompone al cargar con la clave, el área y el tiempo restante.
[Reproductor, formato y pruebas](story-routes.md).

`mods/story_routes.c` valida el orden de las misiones y las decisiones de
escena por área. `mods/story_profiles.c` asocia cada identificador de personaje
con una ruta. `mods/story_progression.c` interviene en el avance natural y el
despacho de escenas. La inicialización del área y los puntos de control siguen
en el juego original. El manifiesto de desarrollo de `dd2.story` está activo
por defecto y los perfiles incluidos conservan el orden de las nueve misiones.
[Manifiesto](../mods/packages/dd2.story/1.0.0/manifest.toml).

El selector habilita la integración de rutas automáticamente. Se consulta
el ID guardado de P1 para la historia compartida y ambos perfiles para
liberar el recorrido. El [diseño de historias](story-routes.md) recoge los
límites, las fuentes y los pasos para añadir rutas y escenas propias.

## Presentación de combate · H11–H12

`mods/characters.c` distingue el lanzamiento ordinario del bastón y elige
poses nativas de Abobo según la fase. Durante el agarre de Burnov, el
renderizador usa la pose de daño de Abobo y evita la figura enlazada del
jugador original. La patada giratoria alterna poses del luchador en las
cuatro fases y refleja su dibujo cuando corresponde. Se conservan los tiempos
y las colisiones del motor. Las [pruebas de combate](character-select.md)
describen la cobertura de ambos puestos y sentidos.

## Character combat presentation · H14–H15

`mods/characters.c` replaces the selected player's presentation during
Burnov's live hold and ladder states. Combat coordinates and timings remain
in the native game. The saved sprite ranges carry pose flags so that DMA,
list reversal and save-state restoration retain the correct artwork.

`tools/draw_ladder_sprites.py` draws and encodes the original poses into
`mods/ladder_sprites.h`. Each opaque pixel stores a 4-bit index into the selected fighter's
cartridge palette. The renderer uses the same indices in its normal
and smoothed drawing paths. The PPU sprite list retains the native
positioning and size constraints. The [visual audit](combat-visual-audit.en.md)
records the test procedure, sprite budget fallback and remaining checks.
