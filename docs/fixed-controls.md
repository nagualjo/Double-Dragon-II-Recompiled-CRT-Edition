# Fixed attack buttons for DD2

[English](#fixed-attack-buttons-for-dd2) · [Español](#botones-de-ataque-fijos-para-dd2)

## A. Goal

We want the optional **Fixed attack buttons** mod to make NES A the punch
and NES B the original back kick for both local players. The character still
faces the same way and kicks behind them. With the feature off, the original
directional controls remain the default.

## B. Evidence from the original game and host

We compared the [NES manual](https://www.digitpress.com/library/manuals/nes/Double%20Dragon%20II.pdf#page=5)
and the [annotated button routine](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/main/Double%20Dragon%20II/bank_06.asm#L1398-L1419)
with the local USA Rev 1 image, the generated bank 18 (hex) and frame logs.
The reference uses 16 KiB banks. Its bank 06 starts at PRG offset `0x18000`.
The host identifies this game as `double-dragon-2` and the cartridge payload
as CRC32 `8a640aef`. No ROM bytes, generated code or save files belong in Git.

We measured these transitions on the original Windows host using `--ram-init zeros`.
We pressed Start for ten frames at 600, 720, 840 and 1000. At each attack below
we held the button for six frames. The player walked left from 1110 to 1119.

| Input frame | Facing | NES button | Action frame | Action latch | State | Move |
|---|---|---|---|---|---|---|
| 1050 | Right | A | 1052 | 0x40 | 0x2D | Punch |
| 1080 | Right | B | 1082 | 0x80 | 0x33 | Back kick |
| 1130 | Left | A | 1132 | 0x80 | 0x33 | Back kick |
| 1160 | Left | B | 1162 | 0x40 | 0x2D | Punch |

- For player index X (0 or 1), the game reads facing at `$63+X`, new
  presses at `$E0+X` and held buttons at `$E2+X`. It writes a relative
  attack to `$042E+X`. The move is `$43+X & 0x7F`. Bit 7 of facing means left.
- To reproduce a jump, walk left or right at 1050, stop at 1060, press
  A+B at 1070 and release at 1076. The player enters state 0x06 at 1072
  and lands in 0x12 at 1112. We tried each new punch press from 1109
  through 1123. Only 1112–1117 produced the powerful uppercut (0x3B)
  on that route, with B facing left and A facing right. These are test
  frames, not a general timing constant. The [landing handler](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/main/Double%20Dragon%20II/bank_06.asm#L542-L564)
  checks the action latch, equipment and animation timer.
- To reproduce recovery from a knockdown, walk left at 1050, release at 1060
  and let enemies attack. In separate runs, A at 1314 facing right and B
  at 1550 facing left produced 0x3B at 1316 and 1552 respectively.
- To select two players, also hold Down from 785 to 790. We observed
  `$34 & 0x80` set, both players active, and independent action latches.
- We exercised the stock runtime menu provider through its local
  `mod_feature` command. Replay capture changed off, on and off in an
  isolated catalog. Its saved `state.toml` agreed at every step. This
  verifies the host path only.

## C. Acceptance criteria

1. A fresh profile starts with the mod off. Both the launcher and the
   runtime menu use the existing feature selection. The choice persists.
2. With the mod on, either local player gets 0x2D with A and 0x33 with B
   in unobstructed ground combat, including when they face opposite ways.
   Movement, facing, held buttons and menu input remain under game control.
3. A+B jumps. Staggered A+B also works in the original input buffer.
   A triggers 0x3B inside the existing recovery window. Late input must
   not extend the window. The game retains contextual moves and pickups.
4. With the mod off, the same inputs must reproduce the stock frame hashes.
   For `--ram-init zeros --input route.txt --frames 3000 --hash-out result.txt`,
   the local pre-existing build and our reference build produced identical
   output on all 3,000 frames. SHA-256 after normalizing CRLF to LF was
   `ebc9818de85fe6941fb62c98402a09ce47ab05b4efca2f950672c6c2c4dc34e6`.

## D. Implemented architecture

The game already swaps A and B when it faces right. It skips that swap
when it faces left. We placed a guarded hook at `$86FF` on the left branch
to swap the two upper bits of the accumulator just before the game masks
them. The following original instruction computes the flags. No change
is needed to the pad, previous inputs, direction or game clocks. A+B and
neither button are invariant under the swap. We restrict the hook to the
two player slots and the expected PRG mapping. The six-byte signature at PRG
offset `0x186FF` has CRC32 `0x2c53eb49` and occurs once in this payload.

## E. Reuse and dependencies

We used the pinned [NESRecomp package format](https://github.com/mstan/nesrecomp/blob/3bf283f01dbe0de40785bea89d59ab568af5386d/docs/MOD_PACKAGES.md)
and [cycle hooks](https://github.com/mstan/nesrecomp/blob/3bf283f01dbe0de40785bea89d59ab568af5386d/runner/cyc/cyc_hooks.h).
The launcher selects a feature from a manifest. Its trusted C plugin must
already be linked into the host, as in [Mega Man 2](https://github.com/mstan/MegaMan2NESRecomp/blob/master/CMakeLists.txt).
An archive alone cannot add the behavior to an older executable. We retained
the existing CMake, C11, SDL2 and recomp-ui dependencies and project license.

The [manifest](../mods/packages/dd2.controls/1.0.0/manifest.toml) binds
`dd2.controls/fixed-attacks` to the [plugin](../mods/fixed_attacks.c).
On each activation pass the host resets this hook, then enables it if selected.
The plugin holds no input history or timer that could get out of sync on load.
We registered it as local-only to avoid changing online input semantics.

## F. Decisions and risks

- Prefer a guarded, reversible hook over remapping the pad on every frame.
  The latter could generate a false press on a turn. Replacing the entire
  routine would duplicate the game's direction logic and change its timing.
- We included the bundled manifests in both packaging jobs. The Linux
  AppImage merges them into the writable directory alongside the executable.
  The packages carry no saved preferences.
- On the original tree, Visual Studio applied the C++ `system_error` include
  to C files in the persistence library, causing STL1003. The
  [Windows CI job](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/actions/runs/47953726118/job/147098194619)
  failed the same way. We verified the reference build by removing that
  forced include in a disposable generated project. We then scoped the
  workaround to `worker.cpp` in CMake and rebuilt from scratch. See the
  [CMake language expression limitations](https://cmake.org/cmake/help/latest/manual/cmake-generator-expressions.7.html#genex:COMPILE_LANGUAGE).

## Verification on Windows x64

We ran [the regression script](../tools/test_fixed_attacks.py) against the
executable extracted from the local ZIP. The script needs the USA Rev 1
image. It creates isolated profiles without changing the player's settings.

```powershell
python tools/test_fixed_attacks.py "build-fixed-mod/Release/Double Dragon II CRT.exe" --rom dd2.nes
```

| Test | Observed result |
|---|---|
| Fresh profile and explicit Off | Both matched all 3,000 baseline frames |
| P1 and P2 together, opposite directions, then reversed | All 16 player/button/facing/mode outcomes matched |
| Turning during a press or while holding A | Correct attack on turn, no extra press on hold |
| Jumping | Simultaneous and staggered A+B, moving jump and air attack passed |
| Landing from a saved jump | All 60 timing cases matched. A produced 0x3B only at 1112–1117 in each direction. B never did |
| Getting up after a hit | A produced 0x3B in both directions |

Separately, we drove the SDL runtime menu in a hidden window using the
host's loopback diagnostics, with a disposable copy of the package. We
opened Mods, selected **Fixed attack buttons**, changed it to On, quit,
restarted, turned it Off and restarted again. The hook was inactive, active
and inactive respectively on the three starts. For input checks we loaded
the same left-facing state before each case. The default keyboard Z and X
and virtual controller A and X produced the expected attacks in both modes.

We checked the launcher provider in source. We did not interact with the
pre-game launcher, test physical controllers or run Linux or online sessions.
We did not test every weapon, grapple or stage.

---

## Botones de ataque fijos para DD2

### A. Objetivo

El MOD opcional **Fixed attack buttons** asigna el puñetazo al botón A de NES
y la patada hacia atrás original al botón B para ambos jugadores locales.
El personaje conserva su orientación y patea hacia atrás. Con el MOD
desactivado, los controles direccionales originales siguen siendo los
predeterminados.

### B. Evidencia del juego original y del entorno de ejecución

Comparamos el [manual de NES](https://www.digitpress.com/library/manuals/nes/Double%20Dragon%20II.pdf#page=5)
y la [rutina de botones comentada](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/main/Double%20Dragon%20II/bank_06.asm#L1398-L1419)
con la imagen local USA Rev 1, el banco 18 en hexadecimal generado y los
registros de fotogramas. La referencia usa bancos de 16 KiB. El banco 06
empieza en el desplazamiento PRG `0x18000`. El entorno identifica el juego
como `double-dragon-2` y los datos del cartucho mediante el CRC32
`8a640aef`. Git debe quedar libre de bytes de la ROM, código generado y
partidas guardadas.

Medimos estas transiciones en el ejecutable original de Windows con
`--ram-init zeros`. Pulsamos Start durante diez fotogramas en 600, 720,
840 y 1000. En cada ataque mantuvimos el botón durante seis fotogramas.
El jugador caminó hacia la izquierda entre los fotogramas 1110 y 1119.

| Fotograma de entrada | Orientación | Botón NES | Fotograma de acción | Valor de acción | Estado | Movimiento |
|---|---|---|---|---|---|---|
| 1050 | Derecha | A | 1052 | 0x40 | 0x2D | Puñetazo |
| 1080 | Derecha | B | 1082 | 0x80 | 0x33 | Patada hacia atrás |
| 1130 | Izquierda | A | 1132 | 0x80 | 0x33 | Patada hacia atrás |
| 1160 | Izquierda | B | 1162 | 0x40 | 0x2D | Puñetazo |

- Para el índice de jugador X (0 o 1), el juego lee la orientación en
  `$63+X`, las pulsaciones nuevas en `$E0+X` y los botones mantenidos en
  `$E2+X`. Escribe el ataque relativo a la orientación en `$042E+X`.
  El movimiento se obtiene con `$43+X & 0x7F`. El bit 7 de la orientación
  indica que el personaje mira a la izquierda.
- Para reproducir un salto, camina a izquierda o derecha en el fotograma
  1050, detente en 1060, pulsa A+B en 1070 y suelta en 1076. El jugador entra
  en el estado 0x06 en 1072 y aterriza en 0x12 en 1112. Probamos cada
  pulsación nueva de puñetazo entre 1109 y 1123. En ese recorrido, solo
  1112–1117 produjeron el uppercut potente (0x3B), con B al mirar a la
  izquierda y A al mirar a la derecha. Son fotogramas de prueba y no
  constantes generales. La [rutina de aterrizaje](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/main/Double%20Dragon%20II/bank_06.asm#L542-L564)
  comprueba el valor de acción, el equipo y el temporizador de animación.
- Para reproducir la recuperación tras un derribo, camina a la izquierda
  en 1050, suelta en 1060 y deja que los enemigos ataquen. En ejecuciones
  separadas, A en 1314 mirando a la derecha y B en 1550 mirando a la
  izquierda produjeron 0x3B en 1316 y 1552, respectivamente.
- Para seleccionar dos jugadores, mantén también Abajo entre 785 y 790.
  Observamos `$34 & 0x80` activo, ambos jugadores en juego y valores de
  acción independientes.
- Probamos el proveedor del menú en juego original mediante su comando
  local `mod_feature`. La captura de repeticiones pasó de desactivada a
  activada y de nuevo a desactivada en un catálogo aislado. El archivo
  `state.toml` guardado reflejó cada cambio. Esta prueba verifica solo el
  funcionamiento del proveedor.

### C. Criterios de aceptación

1. Un perfil nuevo inicia con el MOD desactivado. El launcher y el menú en
   juego usan la selección de función existente. La elección se conserva.
2. Con el MOD activo, ambos jugadores locales obtienen 0x2D con A y 0x33
   con B en combate terrestre sin obstáculos, incluso cuando miran en
   sentidos opuestos. El juego sigue controlando el movimiento, la
   orientación, los botones mantenidos y la entrada de los menús.
3. A+B permite saltar. Las pulsaciones escalonadas de A+B también funcionan
   dentro del margen de entrada original. A activa 0x3B dentro de la
   ventana de recuperación existente. Una pulsación tardía no debe ampliar
   esa ventana. Se conservan los movimientos contextuales y la recogida
   de objetos.
4. Con el MOD desactivado, las mismas entradas deben reproducir los hashes
   por fotograma del juego original. Con
   `--ram-init zeros --input route.txt --frames 3000 --hash-out result.txt`,
   la compilación local previa y nuestra compilación de referencia
   produjeron resultados idénticos en los 3.000 fotogramas. El SHA-256 tras
   normalizar CRLF a LF fue
   `ebc9818de85fe6941fb62c98402a09ce47ab05b4efca2f950672c6c2c4dc34e6`.

### D. Arquitectura implementada

El juego ya intercambia A y B cuando el personaje mira a la derecha.
Omite ese intercambio cuando mira a la izquierda. Añadimos un punto de
intervención protegido en `$86FF` en la rama izquierda para intercambiar
los dos bits superiores del acumulador justo antes de que el juego aplique
la máscara. La siguiente instrucción original calcula los indicadores.
El mando, las entradas anteriores, la orientación y los ciclos del juego
se mantienen intactos. A+B y la ausencia de ambos botones permanecen iguales
tras el intercambio. Limitamos la intervención a los dos jugadores y al
mapeo PRG esperado. La firma de seis bytes en el desplazamiento PRG
`0x186FF` tiene CRC32 `0x2c53eb49` y aparece una sola vez en estos datos.

### E. Reutilización y dependencias

Usamos el [formato de paquetes de NESRecomp](https://github.com/mstan/nesrecomp/blob/3bf283f01dbe0de40785bea89d59ab568af5386d/docs/MOD_PACKAGES.md)
y los [puntos de intervención por ciclo](https://github.com/mstan/nesrecomp/blob/3bf283f01dbe0de40785bea89d59ab568af5386d/runner/cyc/cyc_hooks.h)
de la versión fijada. El launcher selecciona una función desde un manifiesto.
Su complemento de confianza en C debe estar ya integrado en el ejecutable,
como en [Mega Man 2](https://github.com/mstan/MegaMan2NESRecomp/blob/master/CMakeLists.txt).
Un archivo de paquete por sí solo no añade el comportamiento a un
ejecutable antiguo. Conservamos las dependencias existentes de CMake, C11,
SDL2 y recomp-ui, así como la licencia del proyecto.

El [manifiesto](../mods/packages/dd2.controls/1.0.0/manifest.toml) vincula
`dd2.controls/fixed-attacks` con el [complemento](../mods/fixed_attacks.c).
En cada activación, el entorno restablece este punto de intervención y lo
habilita si está seleccionado. El complemento no guarda un historial de
entradas ni un temporizador que pueda desincronizarse al cargar una partida.
Lo registramos para juego local con el fin de preservar la semántica de
entrada en línea.

### F. Decisiones y riesgos

- Preferimos una intervención protegida y reversible a reasignar el mando
  en cada fotograma. La reasignación continua podría generar una pulsación
  falsa al girar. Sustituir toda la rutina duplicaría la lógica de dirección
  del juego y cambiaría su temporización.
- Incluimos los manifiestos en ambos procesos de empaquetado. El AppImage
  de Linux los combina con los de la carpeta de escritura situada junto al
  ejecutable. Los paquetes no contienen preferencias guardadas.
- En el árbol original, Visual Studio aplicaba la inclusión de
  `system_error` de C++ a archivos C de la biblioteca de persistencia y
  provocaba STL1003. El [trabajo de CI de Windows](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/actions/runs/47953726118/job/147098194619)
  falló de la misma forma. Verificamos la compilación de referencia al quitar
  esa inclusión forzada en un proyecto generado desechable. Después limitamos
  la solución a `worker.cpp` en CMake y recompilamos desde cero. Consulta las
  [limitaciones de las expresiones de lenguaje de CMake](https://cmake.org/cmake/help/latest/manual/cmake-generator-expressions.7.html#genex:COMPILE_LANGUAGE).

### Verificación en Windows x64

Ejecutamos el [script de regresión](../tools/test_fixed_attacks.py) con el
ejecutable extraído del ZIP local. El script necesita la imagen USA Rev 1.
Crea perfiles aislados sin cambiar los ajustes del jugador.

```powershell
python tools/test_fixed_attacks.py "build-fixed-mod/Release/Double Dragon II CRT.exe" --rom dd2.nes
```

| Prueba | Resultado observado |
|---|---|
| Perfil nuevo y MOD explícitamente en Off | Ambos coincidieron con los 3.000 fotogramas de referencia |
| P1 y P2 a la vez, en sentidos opuestos y luego invertidos | Coincidieron las 16 combinaciones de jugador, botón, orientación y modo |
| Giro al pulsar o al mantener A | Ataque correcto al girar, sin pulsaciones adicionales al mantener el botón |
| Saltos | Pasaron el A+B simultáneo y escalonado, el salto en movimiento y el ataque aéreo |
| Aterrizaje desde una partida guardada | Coincidieron los 60 casos de tiempo. A produjo 0x3B solo en 1112–1117 en cada sentido. B nunca lo produjo |
| Levantarse tras un golpe | A produjo 0x3B en ambos sentidos |

Por separado, manejamos el menú SDL en una ventana oculta mediante los
diagnósticos locales del entorno, con una copia desechable del paquete.
Abrimos Mods, seleccionamos **Fixed attack buttons**, lo pusimos en On,
cerramos el juego, lo abrimos de nuevo, lo pusimos en Off y reiniciamos.
El punto de intervención estuvo inactivo, activo e inactivo en los tres
arranques, respectivamente. Para comprobar las entradas cargamos el mismo
estado con el personaje mirando a la izquierda en cada caso. Las teclas
predeterminadas Z y X y los botones A y X del mando virtual produjeron los
ataques esperados en ambos modos.

Revisamos en el código el proveedor del launcher. Quedaron pendientes la
prueba interactiva del launcher previo al juego, las pruebas con mandos
físicos y las sesiones de Linux o en línea. Quedaron movimientos con armas,
agarres y etapas por probar.
