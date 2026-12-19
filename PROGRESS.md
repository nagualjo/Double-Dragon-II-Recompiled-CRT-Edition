# PROGRESS.md

## Windows v2.4 · selector de personajes · 19 de diciembre de 2026

La entrega de H8 se integra sobre `9a9bacd` de `main`, conservando las
mejoras de la portada y la guía bilingüe de controles. El respaldo de
desarrollo está en `2daf0bd` de `feat/mod-fixed-punch-kick`. Los apartados
anteriores describen el estado local al cerrar cada hito.

- [Notas e instalación de v2.4](packaging/RELEASE_NOTES_v2.4.md) y
  [movimientos en español](README.md#selector-de-personajes).
- [Matriz de validación y comandos](docs/character-select.md).
  Las pruebas de progresión activan el cierre de las áreas y mantienen
  las vidas. Queda pendiente jugar las campañas completas sin ayudas.
- La referencia para retomar el trabajo es la etiqueta `v2.4` y sus
  submódulos fijados. La ROM USA Rev 1 se obtiene por separado. Los ZIP
  de respaldo y los perfiles temporales citados en los hitos son locales.
- Próximo hito de pruebas. Revisar agarres y armas en bordes y plataformas
  con parejas mixtas, y registrar las desviaciones de contacto antes de
  ajustar nuevas poses. Los seis personajes comparten todavía la historia
  original. Mantener las historias alternativas para una fase posterior.

## Hito H8 · armas, agarres y progresión en pareja · 19 de diciembre de 2026

**Aceptado con observaciones.** Compilación local de Windows x64 en
`feat/mod-fixed-punch-kick` sobre `21afc51`. Se mantienen los respaldos H6 y
H7. Sin commit, push ni publicación. [Guía y pruebas](docs/character-select.md)
y [arquitectura](docs/architecture.md).

- **Hallazgo y corrección.** En una acción compartida el juego oculta el
  segundo objeto y lo dibuja desde la animación del jugador. Al sustituir
  el cuerpo se podían perder el arma y el rival agarrado. Además, Linda
  podía quedarse sin ejecutar el lanzamiento al recoger un cuchillo o una
  granada. `mods/characters.c` y `game.toml` conservan las piezas del segundo
  objeto desde las tablas de jugador de USA Rev 1, fuera del intervalo de
  color especial. Las nuevas fases de combate usan poses nativas del
  luchador. Las paletas del cartucho, las colisiones y el formato de
  guardado se mantienen.
- **Control comparativo.** En H7 se reprodujeron 62 diferencias en 64
  casos de referencias gráficas de Abobo en P1 y los tres fallos de
  lanzamiento de Linda (objetos `12`, `14`, `16` en hexadecimal). En H8
  se repitieron esos casos sin diferencias ni fallos.
- **Comprobado desde el ZIP extraído.** `tools/test_character_pairs.py`
  pasó 240 secuencias con seis armas y cuatro acciones de agarre,
  768 comparaciones de la segunda figura, 456 comparaciones del cuerpo
  con su pose original y 24 recargas durante una acción. La opción
  `--campaigns` comprobó las 15 áreas, los créditos y el reinicio con
  Start en seis parejas mixtas. Se simularon los cierres de área y se
  mantuvieron las vidas. La validación Windows previa al empaquetado
  incorpora la prueba de parejas sin los recorridos largos.
- **Regresión.** Se repitieron las 2.104 comparaciones y 32.328 observaciones
  de H7, las 21 poses de H6 y los 18 ataques. La galería coincide con el
  README. Pasaron también los controles, los tres menús, niveles, rutas,
  Continuar y las referencias de 3.000 y 10.500 fotogramas.
- **Recuperación.** En `build-characters-dist/` están
  `Double.Dragon.II.CRT-Windows-x64.H8-local.zip`,
  `H8-personajes-fuentes.zip`, `H8-resultados.json` y `H8-SHA256.txt`.
  La ROM queda fuera. Verificar los SHA-256 y, si hace falta recuperar
  el trabajo, superponer las fuentes a una copia limpia de la base
  indicada con sus submódulos. Para probar el paquete extraído se usó
  `build-characters-dist/verify-H8/Double Dragon II CRT/Double Dragon II CRT.exe`.
- **Siguiente paso.** Completar partidas con mandos normales, sin adelantar
  áreas ni mantener las vidas. Revisar los puntos de contacto en armas y
  agarres, sobre todo junto a bordes y desniveles. Las piezas se sitúan
  como en Billy y Jimmy y puede quedar una separación visual con la mano
  de un personaje de otra talla. Pendiente validar otros sistemas.

## Hito H7 · paletas por movimiento y estabilidad en 2P · 19 de diciembre de 2026

**Aceptado con observaciones.** Windows x64, rama local
`feat/mod-fixed-punch-kick` sobre `21afc51`. Se conserva H6 íntegro. Sin
commit, push ni publicación. El selector y los archivos previos siguen en
el árbol de trabajo. Consultar [guía y pruebas](docs/character-select.md)
y [arquitectura](docs/architecture.md).

- **Diagnóstico.** Las poses aisladas ya respetaban los colores de NES
  USA Rev 1. En las rutas de combate de H6 hubo 105 observaciones de
  cuerpos incompletos o mezclados y 88 sin intervalo visible del jugador.
  La interrupción de vídeo podía copiar e invertir una lista a medio hacer.
- **Corrección.** `mods/characters.c` y las firmas de `game.toml` protegen
  la lista durante la transferencia. Si se agota el tiempo de dibujo se
  mantiene un refresco la última lista completa y se retoma la siguiente.
  `$0442–43` identifican el trabajo pendiente al guardar y cargar. Se
  mantienen los colores originales, incluida la suela azul de Abobo.
- **Verificación visual.** `tools/test_character_frames.py` comprobó las
  153 entradas válidas y 373 pares de estado y pose, en P1 y P2 y en
  ambos sentidos. Pasaron 2.104 comparaciones de piezas, atributos y
  PNG, 12 controles negativos y 52 fotogramas tras recargar. De los 373
  pares, 86 reutilizan una pose compatible. La guía detalla las excepciones.
  Se añadió esta prueba a la validación Windows previa al empaquetado.
- **Comparación con H6.** Las mismas rutas de mando en ambos ejecutables
  dieron 32.328 observaciones de jugador en H7 sin cuerpos incompletos ni
  intervalos ausentes. Los bytes de estado, movimiento, vida e identidad
  comparados (`$003C–EF` y `$041E–0439`) coincidieron en 19.314 fotogramas
  de las rutas, incluidos los puntos de partida. Informe local por personaje
  en `build-characters-dist/H7-comparacion.json`.
- **Regresión.** Compilación Release y verificación desde el ZIP extraído.
  Pasaron las 21 comparaciones H6, los 18 ataques, la galería idéntica al
  README, guardado, Continuar, controles, misiones, menús e historias.
  Se conservaron las referencias de 3.000 y 10.500 fotogramas. La prueba de
  historia usa también el ejecutable de prueba separado indicado en H6.
- **Respaldo.** En `build-characters-dist/` se guardan
  `Double.Dragon.II.CRT-Windows-x64.H7-local.zip`,
  `H7-personajes-fuentes.zip`, `H7-cobertura.json`, el informe comparativo
  y `H7-SHA256.txt`. Sin ROM ni perfiles personales. Para recuperar H7,
  comprobar los SHA-256 y superponer el ZIP de fuentes a una copia limpia
  de `21afc51` con sus submódulos. Conservar aparte la ROM privada. El ZIP
  v2.4-local y las fuentes de H6 se mantienen para volver al hito anterior.
- **Siguiente paso.** Recorrer las campañas completas con parejas mixtas,
  incluyendo armas, agarres, transiciones y finales. La verificación cubre
  todas las entradas gráficas de los seis perfiles y las acciones ensayadas.
  Quedan pendientes esas partidas completas y otros sistemas operativos.

## Hito H6 · seis personajes y paletas originales · 19 de diciembre de 2026

**Guardado local** en `feat/mod-fixed-punch-kick` sobre `21afc51`. La versión
publicada v2.3 ya incluye niveles. El nuevo selector queda en el árbol de trabajo,
sin commit, push ni publicación. Conservar los archivos sin seguimiento del
usuario. No cambiar los submódulos.

- **Implementado** Seis perfiles, elecciones independientes en Esc → Mods,
  dificultad inicial extrema, tres acciones por personaje, guardado, Continuar
  y perfiles de historia. Cualquier personaje especial abre todas las misiones.
  [Guía técnica](docs/character-select.md) y [rutas](docs/story-routes.md).
- **Decisión final del usuario** Igualar exactamente al enemigo que aparece en
  NES USA Rev 1 en los seis casos. Leer colores de la ROM y respetar los grupos
  de cada pieza. Abobo es Bolo $06, con botas blancas y celestes y suela azul
  al extender la pierna. Se descartaron las variantes dorada y marrón.
  La captura válida es `assets/images/character-select.png`. Las imágenes
  anteriores de investigación pueden mostrar paletas descartadas.
- **Resuelto** La identidad se borraba en $07F4 al reiniciar el sonido.
  Ahora se guarda en $0436–39 al confirmar jugadores en $F47C. La rutina
  $4A de Ninja dependía de la IA. Se reemplazó por el estado finito $47.
- **Comprobado** Pruebas de Windows x64, dos jugadores, daño y recuperación
  de 18 ataques, cambios de misión simulados, guardado, límites de dificultad,
  menú completo, controles y selector de niveles. Trazas de 3000 fotogramas
  sin selector y 10500 con la ruta de prueba. Las pruebas de color comparan
  el fotograma completo del enemigo y del jugador en la misma posición.
- **Cierre H6** El ZIP Windows se extrajo y pasó las pruebas de los seis
  jugadores, los tres desplegables y 21 comparaciones de poses contra el
  enemigo original. La captura del paquete coincide byte por byte con el README.
  Respaldo de cambios locales en `build-characters-dist/H6-personajes-fuentes.zip`.
  Para recuperar, usar una copia limpia de la base indicada y superponer allí
  los archivos del respaldo. Mantener el árbol actual para continuar normalmente.
- **Recuperación** Usar `build-characters/Release/Double Dragon II CRT.exe`.
  El perfil de pruebas de historia está separado en `build-story/Release/DD2-characters-fixture.exe`.
  El paquete local y el respaldo del hito están bajo `build-characters-dist/`.
  La ROM privada y los archivos personales quedan fuera de ambos.
- **Pendiente** Partidas completas con controles normales y finales. La trama
  actual es común. El orden intermedio y las escenas nativas se pueden adaptar
  por perfil. Falta crear diálogos o ilustraciones nuevos cuando se definan
  las tramas. No se validaron otros sistemas operativos.

Consultar `AGENTS.md` antes de editar. El historial de migración sigue en
`MIGRATION_PROGRESS.md`.

## Historial de la rama antes del selector de personajes

- Rama de trabajo `feat/mod-fixed-punch-kick`, basada en `main` en
  `288e6c8`. Entrega Windows x64 [v2.3](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/releases/tag/v2.3)
  con el selector de niveles.
- Submódulos sin cambios, `nesrecomp` en `3bf283f` y `recomp-ui` en `93e1bf6`.
- Preservar los archivos sin seguimiento anteriores `Launcher II.jpg`,
  `Menu Options.jpg`, `double dragon II.jpg` y `release/`.
- La ROM local `dd2.nes` sigue ignorada y sin cambios. Se comprobó el mismo
  SHA-256 antes y después. Ninguna ROM rastreada ni en el ZIP.

## Selector de niveles · entrega local

- Base `288e6c8` en la rama de desarrollo. El selector se prepara para
  Windows v2.3. El acuerdo es elegir cualquiera de las
  nueve misiones en ESC → Mods antes de iniciar una partida, conservando las
  partidas en curso, la carga y la opción de continuar.
- Implementado en `mods/level_select.c`, `game.toml`, paquete `dd2.levels`,
  `src/dd2_level_menu.cpp` y CMake. Los dos submódulos siguen intactos.
  [Uso](README.md#selector-de-niveles) y [diseño y pruebas](docs/level-select.md).
- Compilación Windows x64 local en Visual Studio 2026 con MSVC 19.52.
  La entrega v2.3 se construyó en `build-level-select/Release`. El ZIP
  `build-v23-dist/Double.Dragon.II.CRT-Windows-x64.v2.3.zip` tiene SHA-256
  `86b77c4c0cfacb1ae891f53128222466a015dc80561c1fc3899a75d8c4b3395e`.
  Contiene los tres manifiestos, licencias y manual. Excluye ROM, preferencias,
  diagnósticos y partidas. El ejecutable extraído coincide con la compilación
  de SHA-256 `6980671d6d8a2e48198ae33a8af8c59a9224a81cb40a3bb9940f18562d7461d2`.

```powershell
cmake -S . -B build-level-select -G "Visual Studio 18 2026" -A x64 "-DNESRECOMP_GAME_VERSION=v2.3" "-DNESRECOMP_BUILD_REVISION=v2.3" -DNESRECOMP_BUILD_INPUT_PATHS=OFF "-DCMAKE_EXE_LINKER_FLAGS=/PDBALTPATH:%_PDB%"
cmake --build build-level-select --config Release --target dd2recomp --parallel 6
```

**Dictamen de autorrevisión · aceptado con observaciones.** Pasaron los tres
scripts de la guía en la compilación v2.3. Los perfiles nuevo, desactivado con misión 9 y activado
con misión 1 reprodujeron la referencia de 3.000 fotogramas. Se verificaron
las nueve áreas, dos jugadores con ataques fijos, carga, Game Over en la 6,
continuar en la 6 o empezar en la 8 y transición de 2 a 3 con el indicador
de fin de misión simulado. Se corrigió la primera lista que recortaba la última
opción y la escala duplicada en pantallas grandes. La prueba de teclado usa
dos ciclos por pulsación porque el anfitrión descuenta uno antes de leer ESC.
Pasó dos veces desde un perfil temporal. Evidencia local ignorada en
`build-level-checks/` (keylist.png, keysel.png, keymission.png y registros
missions.log y combat.log).

La lista se revisó con el controlador SDL de vídeo simulado. Las nueve opciones
caben en 769×720 y 1280×960. En 512×480 la lista se desplaza. A 320×300 el
menú base deja poco espacio y recorta la fila detrás del desplegable.
No se probaron ratón físico, mando físico, launcher interactivo, juego en
red, Linux ni CI remota. Si se prepara otra distribución, repetir las pruebas
sobre el paquete limpio, sin ROM, perfiles, partidas ni diagnósticos.

## Producto y decisiones de v2.2

Port nativo de Double Dragon II para NES USA Rev 1 con NESRecomp y presentación
CRT para Windows x64. Licencia PolyForm Noncommercial 1.0.0. La capa CRT
permanece separada del nuevo MOD de controles.

| Área | Estado | Evidencia |
|---|---|---|
| Fixed attack buttons | IMPLEMENTADO y VERIFICADO en Windows x64 | `game.toml`, `mods/fixed_attacks.c`, `mods/packages/dd2.controls/1.0.0/manifest.toml`, `tools/test_fixed_attacks.py` |
| Menú de pausa y persistencia | VERIFICADO | Escape → Mods, [captura](assets/images/fixed-attack-buttons.png) y tres arranques de v2.2 extraída del ZIP |
| Launcher previo a PLAY | Integración revisada en código, PENDIENTE DE VERIFICAR visualmente | `cyc_ui_launcher.c` recibe el mismo proveedor de MODs. No se navegó por esa pantalla |
| Compilación con Visual Studio | VERIFICADO en local | Se reprodujo STL1003 del [job Windows](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/actions/runs/47953726118/job/147098194619). CMake ahora limita la inclusión de `system_error` a `worker.cpp` |
| ZIP local Windows | VERIFICADO | Ejecución y pruebas en una extracción temporal con PATH limitado al sistema. Incluye los dos manifiestos y 25 archivos de licencias y avisos |
| CI y Linux | IMPLEMENTADO, PENDIENTE DE VERIFICAR en destino | `.github/workflows/release.yml` incluye los paquetes y prueba Windows. `packaging/linux/AppRun` pasó la comprobación de sintaxis con Bash. No se ejecutó Actions ni AppImage |
| CRT, shaders, suavizado y rewind | Validaciones históricas, sin repetir en este hito | `MIGRATION_PROGRESS.md`, `src/dd2_extras.c`, `src/dd2_smooth.c` y `assets/shaders/` |

La [investigación, decisión y evidencia](docs/fixed-controls.md) explica el punto
`$86FF` y la prueba de identidad. El MOD es local, opcional y desactivado por
defecto. A da puñetazo y B patada hacia atrás. El juego conserva su elección de
acciones contextuales y su ventana del uppercut. Un manifiesto aislado no añade
la función a un ejecutable previo. Se necesita la compilación de esta rama.

## Reproducción del checkpoint anterior de v2.2

Desde la raíz de la revisión `288e6c8`, con la ROM local y Visual Studio 2026 Build Tools x64
(MSVC 19.52.37029.0 en la prueba).

```powershell
cmake -S . -B build-v22-windows -G "Visual Studio 18 2026" -A x64 -DNESRECOMP_GAME_VERSION=v2.2 -DNESRECOMP_BUILD_REVISION=v2.2 -DNESRECOMP_BUILD_INPUT_PATHS=OFF "-DCMAKE_EXE_LINKER_FLAGS=/PDBALTPATH:%_PDB%"
cmake --build build-v22-windows --config Release --target dd2recomp --parallel 4
python tools/test_fixed_attacks.py "build-v22-windows/Release/Double Dragon II CRT.exe"
```

- El ejecutable previo de `build_release/` y una compilación de referencia
  coincidieron en 3.000 fotogramas de `route.txt`. El perfil nuevo y el perfil
  explícitamente desactivado reprodujeron esa misma traza.
- Pasaron las combinaciones de dos jugadores, cambios de sentido, pulsación
  mantenida, salto simultáneo, escalonado y en movimiento, ataque aéreo, carga
  de partida, 60 casos de tiempo al aterrizar y uppercut tras dos derribos.
  La prueba de la ruta SDL usó teclado simulado y un mando virtual. No se
  probaron mandos físicos, netplay, todas las armas ni todos los agarres.
- El operador confirmó el funcionamiento con teclado. La suite se repitió
  correctamente sobre el ZIP de Windows v2.2 extraído en un directorio temporal.
- Activo de distribución `Double.Dragon.II.CRT-Windows-x64.v2.2.zip` en
  `build-v22-dist/`. SHA-256 del ZIP
  `f59ebeb84ba68ffcd8b6028f4d2aa5ab6b8b137973f4f23430d78a2f130bcd7e`.
  El paquete omite ROM, preferencias, diagnósticos y partidas. Los directorios
  `build-*` son locales e ignorados. No incluirlos en Git.

## Recuperación y pendientes

1. Comparar la huella del ZIP de GitHub con la anterior y verificar que
   `git log -1 v2.2` contiene los cambios del MOD. La etiqueta v2.2 se excluye
   del flujo automático de dos plataformas para no duplicar la publicación
   manual de Windows. La versión anterior de Linux se conserva en v2.1.
2. Si se cambia el código, repetir la suite. Pendientes para futuras versiones
   incluyen el launcher interactivo, mandos físicos, agarres, armas y las
   compilaciones remotas.
3. Se mantienen las tareas anteriores de reconciliar `README.en.md` y
   `README.es.md` con el `README.md` bilingüe mantenido y revisar por separado
   la release histórica v2.1 (`3ca2378`). No se modificaron esos dos README
   antiguos ni los artefactos publicados. `capture.txt` sigue ausente, por lo
   que el bloque copiado a RAM se ejecuta en el intérprete del motor.
