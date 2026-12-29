# Historias por personaje

[Índice de hitos](hitos/README.md) · [Cronología de Abobo in Love](hitos/abobo-in-love.md)

## Estado y alcance

Los perfiles distribuidos conservan el orden original de misiones. Abobo en P1
tiene su propia introducción y las transiciones de la misión 1 a la 2 y de la
2 a la 3. Los demás perfiles usan la presentación original. El formato también
permite reordenar misiones intermedias, reutilizar u omitir escenas nativas y
añadir tarjetas de texto. La ruta reordenada se probó en una compilación de
desarrollo. [Perfiles distribuidos](../mods/story_profiles.c) · [Perfil de prueba](../tools/fixtures/story_profiles_test.c).

**Esc → Mods → Character select** activa la integración de historias. La opción
independiente **Story routes** también puede activarla. En el manifiesto actual
de desarrollo aparece activada por defecto. El paquete Widescreen Preview 1
distribuye un perfil propio con Widescreen como único mod activo. Editar una ruta
requiere recompilar. [Manifiesto de Story Routes](../mods/packages/dd2.story/1.0.0/manifest.toml) · [Perfil de Preview 1](../packaging/RELEASE_NOTES_WIDESCREEN_PREVIEW_1.md#español).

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

## Cómo P1 determina la ruta

1. En una partida nueva, `$F47C` captura los dos luchadores que acaban de
   confirmarse. Es el mismo enganche que usa el selector de personajes. Ocurre
   antes de `$ED7C`, donde el selector de niveles puede marcar la entrada en una
   misión distinta. En ese momento, un **Continue** auténtico ya está marcado
   con `$40` en `$35` y conserva los datos de la partida anterior. [Selector de personajes](character-select.md#identidad-de-jugador-controles-y-origen-de-las-tablas) · [Selector de niveles](level-select.md#por-qué-el-enganche-está-en-ed7c).
2. El ID activo de P1 en `$0438` selecciona el perfil. La clave de la versión va
   a `$0444`. La elección de P2 en `$0439` se usa para su luchador y para la
   política de desbloqueo, mientras que el orden de misiones, las escenas y las
   tarjetas se resuelven con la clave de P1. Así los dos jugadores comparten
   una sola campaña. [Selección y registro del perfil](../mods/story_progression.c) · [Registro de perfiles](../mods/story_profiles.c).
3. Durante la partida y al cargar, el juego consulta la clave guardada. Abobo
   usa `74` en la distribución y el perfil experimental usa `73`. Si la clave
   es cero, falta en la compilación o su ruta no pasa la validación, se usa el
   orden común. Un especial en P1 o P2 habilita las nueve misiones sin cambiar
   la dificultad elegida. Los cortes nativos corresponden a las posiciones 3 y
   8 de una ruta personalizada que conserva la política de dificultad. [Validación de rutas y límites](../mods/story_routes.c) · [Perfil experimental](../tools/fixtures/story_profiles_test.c).

## Cómo se enlazan áreas y escenas

`Dd2StoryRoute` contiene los nueve números de misión exactamente una vez, con la
misión 1 al principio y la 9 al final. Dentro de una misión sigue el orden de
sus áreas. Al terminar la última área, el siguiente destino es la primera de la
siguiente misión de la ruta. Así, en el perfil experimental `1 → 3 → 4 → 2`,
la secuencia de áreas fue `0 → 2 → 3 → 4 → 1`. La misión 4 conserva juntas sus
áreas 3 y 4. Al terminar la campaña se usa `$0F` como fin de ruta. [Mapeo y prueba de misiones](level-select.md#misiones-y-áreas-del-desensamblado) · [Cálculo del destino](../mods/story_routes.c).

En `$94E7`, justo antes del incremento nativo, el mod escribe `destino − 1`
cuando la ruta pide un salto. La instrucción original alcanza el destino y la
rutina de carga prepara el área. Una vez allí, `scenes[área]` indica si se usa
la escena propia (`DD2_SCENE_NATIVE`, `$FF`), se omite (`DD2_SCENE_NONE`, `$FE`)
o se reproduce una escena nativa de otra área. En la omisión, el contador recibe
el índice del área 4, cuya lista está vacía. Al reutilizar, los dos enganches
toman la cantidad y el puntero del mismo origen, manteniendo el área de destino
en RAM. Los índices de escena de las áreas 0, 13 y 14 quedan nativos. El prólogo
ilustrado de Abobo se compone por separado. [Avance original](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_06.asm#L3838-L3864) · [Integración del avance y despacho](../mods/story_progression.c).

Los puntos de intervención se identifican por dirección de CPU y posición
física en PRG. `game.toml` conserva las firmas CRC32 de ocho bytes. El código
también comprueba la posición física antes de intervenir.

| Punto | CPU | PRG | Firma CRC32 |
|---|---|---|---|
| Avance natural | `$94E7` | `$194E7` | `9DF6292B` |
| Límite de dificultad | `$94D5` | `$194D5` | `BF051223` |
| Cantidad de escenas | `$FABB` | `$1FABB` | `042F6EC7` |
| Selección de escena | `$FB06` | `$1FB06` | `F0D7DDC4` |
| Temporización de la secuencia ilustrada | `$FB4D` | `$1FB4D` | `5698375D` |
| Cierre de la secuencia ilustrada | `$FB72` | `$1FB72` | `DE6B0FF9` |

Las seis firmas se cotejaron con el cartucho local. Las direcciones de la tabla
corresponden a USA Rev 1. [Declaración de enganches](../game.toml).

## Tarjetas de historia

El perfil puede incluir una tarjeta por área de destino y otra para el epílogo.
El modo de texto dibuja un panel sobre la imagen y deja transcurrir la escena.
**Select** lo oculta desde cualquiera de los mandos activos y la pausa congela
su contador. Las transiciones ilustradas de Abobo se preparan al salir del área
anterior y avanzan con el bucle de espera de la escena nativa. El compositor
elige el plano a partir del tiempo transcurrido. [Panel de texto](../src/dd2_story_card.c) · [Secuencias ilustradas](../src/dd2_story_intro.c).

`$0445` guarda el tiempo restante. En una tarjeta de texto, cada unidad es un
fotograma de juego. En las secuencias ilustradas es una unidad del bucle de
espera, cuyo ritmo depende de la transición. `$FE` marca una secuencia ilustrada
pendiente de entrar y `$FF` una tarjeta cerrada. Al cargar se reconstruye la
presentación con el perfil, el área y el contador guardados. El formato admite
de 1 a 240 unidades. Los paneles de texto tienen un título y hasta tres líneas
de 26 caracteres, incluidos acentos, ñ, ¿ y ¡. [Contrato del perfil](../mods/story_routes.h) · [Contadores y transición](../mods/story_progression.c).

### Añadir una historia durante el desarrollo

1. Define un `Dd2StoryRoute` en `mods/story_profiles.c`, o en un archivo
   configurable con `DD2_STORY_PROFILES`. Dale un identificador descriptivo.
2. Ordena las misiones intermedias y asigna las escenas. Mantén las áreas
   de cada misión juntas. La primera y la última misión conservan su
   posición y sus escenas nativas. Puedes añadir tarjetas al prólogo de
   misión y al epílogo sin sustituir estas secuencias.
3. Define un array de `DD2_STORY_END + 1` tarjetas. El índice 0 es la
   presentación inicial y el índice `DD2_STORY_END` es el epílogo.
   Deja en cero las entradas en las que no quieras texto.
4. Asigna al perfil una clave numérica libre del 1 al 255. Añádelo a la
   búsqueda por clave y devuélvelo desde `dd2_story_for_character` para el
   personaje que deba usarlo en partidas nuevas.
5. Si publicas cambios de ruta o texto, asigna una clave nueva y conserva
   la definición anterior para partidas guardadas. Comprueba el perfil
   nuevo, su presentación, la carga y el regreso al juego.

El [perfil experimental](../tools/fixtures/story_profiles_test.c) reúne cuatro
tarjetas de texto, un orden alternativo y escenas nativas reutilizadas u
omitidas. La [compilación habitual](../mods/story_profiles.c) incorpora el
perfil ilustrado de Abobo con el orden original.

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

### Qué se verificó al guardar y continuar

Los casos de H10 se ejecutaron en Windows con el perfil experimental `73`.
Se consultaron sus resultados registrados, el arnés y la [entrega H10](../PROGRESS.md#h10--presentación-y-versiones-de-historia-verificadas).
Los casos de transición preparan el indicador nativo de fin de área para aislar
el despacho. [Prueba de ejecución](../tools/test_story_runtime.py).

| Caso | Resultado registrado |
| --- | --- |
| Orden y escena | La ruta común dio `0 → 1 → 2 → 3 → 4` y la experimental `0 → 2 → 3 → 4 → 1`. En esta última, el área 2 reutiliza la escena del área 1, el área 3 omite la suya y el área 4 inserta la escena del área 2. Se verificaron los punteros de escena en RAM. |
| Elecciones de P1 y P2 | Linda en P1 y Burnov en P2 activaron la clave `73`. Al iniciar con los puestos intercambiados, se usó la ruta común. P2 pudo cerrar el panel con Select y el área de destino se conservó. |
| Guardar y cargar con la tarjeta visible | Se guardó en el fotograma 1270, se invirtieron las preferencias de los jugadores y se cargó el estado. En el 1280 coincidieron la RAM completa registrada y el PNG con la ejecución continua, incluido el tiempo restante. |
| Continue y partida nueva | Tras Game Over con Linda en la misión 6, se cambió el menú a Ninja y misión 8. Continue recuperó área 6, Linda y clave `73`. Desde el mismo Game Over, un inicio nuevo aplicó área 12, Ninja y clave `0`. |
| Estado de v2.4 y clave ausente | El arnés simuló clave `0` y clave `$FE` mediante RAM. Ambos casos tomaron el siguiente destino de la ruta común y conservaron el temporizador a cero. |
| Referencia común | Durante 10.500 fotogramas coincidieron las huellas con la ruta común activada, desactivada y con el perfil experimental desactivado. También pasó el epílogo del perfil experimental mediante un cierre preparado. |

Las pruebas anteriores cubren el perfil de texto y el contrato de guardado. La
recarga del prólogo de Abobo y de una cartela ilustrada se comprobó en pruebas
propias de la campaña. [Abobo in Love](hitos/abobo-in-love.md#pruebas-y-alcance).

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
4. Para definir una historia propia, registra su perfil y su versión y revisa
   el texto y el orden de las misiones con el autor.
5. Prueba los finales y la dificultad con controles normales. Registra en
   `PROGRESS.md` la primera divergencia y la forma de reproducirla.

## Investigación de introducciones

El [inventario de pantallas y diseño propuesto](story-intro-research.md)
explica cómo ampliar las historias con secuencias de imágenes propias.

## Guías narrativas

La [guía Six Paths of Revenge](Personajes%20Especiales/README.md) conecta las
seis campañas propuestas y la continuidad de Abobo con este sistema. Incluye
las equivalencias pendientes, los estados de aprobación y los hitos de adaptación.

La [dirección gráfica común](Personajes%20Especiales/DIRECCION_GRAFICA_CAMPANAS.md) fija el estilo, el marco y los criterios de revisión de las ilustraciones para las seis campañas.
