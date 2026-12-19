# Historias por personaje

## Estado y alcance

El selector jugable asigna a los seis personajes la historia original.
La primera versión permite reordenar misiones intermedias, insertar una
secuencia del juego en otra área, sustituirla u omitirla. El prólogo, el
final, los textos y las ilustraciones se conservan.

**Esc → Mods → Character select** activa la integración de historias
automáticamente. La opción independiente **Story routes** empieza apagada y
permite probar rutas con el selector desactivado. Editar una ruta requiere
recompilar el juego.

## Investigación

La versión objetivo es NES USA Rev 1. El juego representa la progresión con el
área interna en `$0422`. Una misión visible puede abarcar varias áreas. El
avance natural incrementa ese valor y después ejecuta la inicialización original
de la siguiente área. Esa secuencia prepara el mapa, enemigos, música y puntos
de control. La continuación usa otra ruta de entrada y sus propios puntos de
control.

El [desensamblado del banco 06](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_06.asm#L3810)
ayuda a identificar esas rutinas. El
[banco fijo](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_FF.asm#L9565)
contiene el despacho de escenas. El desensamblado público presenta diferencias
con la ROM objetivo. Por eso se verificaron los bytes y las tablas directamente
en la copia local, y cada intervención comprueba su dirección física de PRG.
El [manual de Nintendo](https://www.nintendo.co.jp/clv/manuals/en/pdf/CLV-P-NACHE_en.pdf#page=6)
aporta contexto para las escenas del juego.

La compilación comprobada identificó la ROM local con SHA-256
`3e08783757936ddcf4a6ad3f8dd901dda227269e34a56608237172f480702752`.
El proyecto usa la identidad CRC32 `8a640aef` para el paquete. La ROM no se
distribuye ni se incorpora al repositorio.

| Misión visible | Áreas internas incluidas |
|---|---|
| 1 | 0 |
| 2 | 1 |
| 3 | 2 |
| 4 | 3, 4 |
| 5 | 5 |
| 6 | 6 |
| 7 | 7, 8, 9, 10, 11 |
| 8 | 12 |
| 9 | 13, 14 |

La tabla de escenas nativa contiene secuencias y cantidades por área. Algunas
áreas carecen de escenas. Al reutilizar una secuencia se conservan sus gráficos,
texto y tiempos originales. La música y la presentación de la misión siguen las
rutinas originales. Una historia con texto o imágenes propios necesita un
reproductor adicional y pruebas de memoria gráfica.

## Diseño

`mods/story_routes.h` define `Dd2StoryRoute` con un identificador, nueve misiones
ordenadas y una decisión de escena para cada una de las 15 áreas internas.
`mods/story_routes.c` valida las rutas y calcula el siguiente área. La ruta
incluye cada misión una vez y conserva juntas sus áreas. En esta primera base
la misión 1 permanece al principio y la 9 al final. Las escenas del inicio y
del final quedan a cargo del juego original.

Cada entrada de `scenes` admite `DD2_SCENE_NATIVE` para la escena propia del
área, `DD2_SCENE_NONE` para omitirla o un número de área que tenga una escena
nativa para reutilizarla. La decisión se aplica al área de destino. Una ruta
inválida deja actuar al juego original.

`mods/story_profiles.c` asigna los ID guardados a perfiles que combinan ruta
y dificultad. El perfil de P1 determina el orden y las escenas en cooperativo.
Si uno de los perfiles tiene `DD2_STORY_DIFFICULTY_UNLOCK_ALL`, se omiten los
cortes después de las misiones 3 y 8 conservando la dificultad de combate.
`mods/story_progression.c` conecta estos datos mediante cuatro puntos verificados
en `game.toml`. El juego conserva la inicialización de cada área.

```text
Selector jugable → identidad guardada → perfil de historia
                                      ↓
                       siguiente área y escena elegida
                                      ↓
                 inicialización y gráficos originales
```

Los puntos de intervención se identifican por dirección de CPU y posición
física en PRG. `game.toml` conserva las firmas CRC32 de ocho bytes. El código
también comprueba la posición física antes de intervenir.

| Punto | CPU | PRG | Firma CRC32 |
|---|---|---|---|
| Avance natural | `$94E7` | `$194E7` | `9DF6292B` |
| Límite de dificultad | `$94D5` | `$194D5` | `BF051223` |
| Cantidad de escenas | `$FABB` | `$1FABB` | `042F6EC7` |
| Selección de escena | `$FB06` | `$1FB06` | `F0D7DDC4` |

El avance ajusta el área justo antes del incremento nativo. La selección de
escenas reutiliza las tablas originales de cantidad y punteros. Una escena
omitida usa una entrada nativa sin secuencia. Se verificó este comportamiento
en la ROM objetivo mediante registros de RAM durante la ejecución.

El selector conserva los ID de P1 y P2 en `$0438` y `$0439`. Continuar y
cargar un estado mantienen los personajes. Los estados anteriores sin firma
usan los originales. La búsqueda de perfil ocurre en cada transición. Si en
el futuro se distribuyen varias versiones de una trama habrá que guardar su
versión junto al ID para que una actualización respete las partidas antiguas.

## Escenas y presentación propias

La base actual permite cambiar el orden y elegir qué secuencia original aparece
en cada área. El ejemplo experimental también inserta una secuencia original
en un área que no tenía ninguna. El texto, el arte y las duraciones de esas
secuencias pertenecen al juego y permanecen iguales.

Para una historia con diálogo o ilustraciones nuevos queda prevista una
ampliación del reproductor de escenas.

1. Definir escenas con identificadores estables y una lista ordenada de eventos
   de presentación, texto, sonido, espera y cierre. Asociar la escena a una
   transición del perfil. Mantener las escenas nativas como opción válida.
2. Preparar la entrada y salida desde el punto de transición. El juego debe
   conservar el área de destino, su música, sus enemigos y su inicialización.
   Definir cómo se confirma o se omite la escena con los controles de ambos
   jugadores y qué ocurre si se pausa o se carga una partida.
3. Elegir el método de dibujo después de medir el espacio gráfico disponible y
   revisar los recursos. Los recursos nuevos deberán tener licencia adecuada.
4. Probar una escena mínima, su cancelación, la carga de la siguiente área y
   los finales. Guardar identificadores de historia y versión antes de admitir
   perfiles distintos en partidas persistentes.

Estos pasos están diseñados para la siguiente etapa. Aún no existe un formato
ejecutable de diálogo o arte nuevo. Las escenas inicial y final conservan el
comportamiento original hasta validar esa ampliación.

## Añadir una ruta durante el desarrollo

1. Copiar `dd2_story_stock` como una constante nueva en `mods/story_profiles.c`
   y darle un identificador propio.
2. Ordenar las nueve misiones y elegir las escenas por área. Conservar los
   límites indicados arriba y validar la ruta con `dd2_story_valid`.
3. Devolver el perfil para la constante de personaje de `mods/characters.h`
   desde `dd2_story_for_character`, manteniendo la opción original como reserva.
4. Compilar y comprobar las transiciones y el final con los controles normales.

`tools/fixtures/story_profiles_test.c` contiene un ejemplo experimental con las
misiones 2, 3 y 4 reordenadas y escenas reutilizadas u omitidas. Es exclusivo de
pruebas. El archivo se puede elegir con `DD2_STORY_PROFILES` durante la
configuración de CMake. La compilación normal usa `mods/story_profiles.c`.

## Pruebas y recuperación

La prueba de rutas se construye sin ejecutar el juego.

```powershell
cmake --build build-story --config Release --target dd2_story_tests
./build-story/Release/dd2_story_tests.exe
```

Para compilar el host Windows se necesita la ROM local autorizada que ya utiliza
el proyecto. No se incorpora la ROM al repositorio.

```powershell
cmake -S . -B build-story -G "Visual Studio 18 2026" -A x64 -DNESRECOMP_BUILD_INPUT_PATHS=OFF
cmake --build build-story --config Release --target dd2recomp --parallel 6
```

Para probar el perfil experimental, compilarlo en otro directorio y ejecutar
las pruebas con ambos ejecutables.

```powershell
$fixture = (Resolve-Path tools/fixtures/story_profiles_test.c).Path
cmake -S . -B build-story-fixture -G "Visual Studio 18 2026" -A x64 "-DDD2_STORY_PROFILES=$fixture" -DNESRECOMP_BUILD_INPUT_PATHS=OFF
cmake --build build-story-fixture --config Release --target dd2recomp --parallel 6
python -B tools/test_story_runtime.py "build-story/Release/Double Dragon II CRT.exe" "build-story-fixture/Release/Double Dragon II CRT.exe"
python -B tools/test_story_menu.py "build-story/Release/Double Dragon II CRT.exe"
```

La prueba de ejecución fuerza la finalización de áreas para comprobar las
transiciones. No sustituye una partida completa con controles normales. No
distribuir el ejecutable experimental. Los puntos de control más recientes
se registran en [PROGRESS.md](../PROGRESS.md).

Para investigar una progresión que se detiene, el siguiente diagnóstico crea
un perfil temporal y registra área, paso, modo y banderas. Compara la historia
original con la experimental mediante las mismas entradas.

```powershell
python -B tools/probe_story_progression.py "build-story/Release/Double Dragon II CRT.exe" --stock --frames 22500 --log-from 16000
python -B tools/probe_story_progression.py "build-story-fixture/Release/Double Dragon II CRT.exe" --frames 22500 --log-from 16000
```

Las entradas fuerzan un indicador de modo a intervalos. Son útiles para
observar el flujo, pero pueden omitir condiciones de enemigos y eventos de
escenario. Una detención con estas entradas requiere una prueba jugada y un
análisis de los pasos nativos antes de atribuirle una causa.

En la comparación de 22.500 fotogramas, la ruta experimental llegó al área 8.
En el fotograma 19.859 quedó en la pantalla inicial con cero vidas y la bandera
`$20` activa. La ruta original llegó al área 9 con las mismas entradas. La
simulación dejó al jugador sin control durante largos intervalos. Este resultado
no demuestra el comportamiento de una partida completa. El diagnóstico admite
`--keep-lives` para conservar vidas durante una prueba asistida y ayudar a
separar la progresión de las muertes.

## Retomar en otra sesión

1. Leer `AGENTS.md`, [PROGRESS.md](../PROGRESS.md) y este documento. Revisar
   la rama, `git status`, `git diff`, `git diff --cached` y los submódulos.
2. Consultar `mods/story_profiles.c` para identificar la ruta activa y
   `tools/fixtures/story_profiles_test.c` para la ruta experimental. La ROM y
   las compilaciones son locales y quedan fuera del repositorio.
3. Ejecutar las pruebas de rutas, menú y ejecución indicadas arriba. Si cambió
   el código, reconstruir el host antes de interpretar los resultados.
4. Retomar primero la validación de finales y dificultad con controles normales.
   Registrar la primera divergencia y los datos del diagnóstico en `PROGRESS.md`.
5. Para definir una historia propia, conservar la asociación por ID estable,
   versionar la trama y probar los guardados y la continuación en cooperativo.
   Validar primero una escena con texto propio y su regreso al juego.
