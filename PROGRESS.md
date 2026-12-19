# PROGRESS.md

Checkpoint del 18 de diciembre de 2026. Consulta `AGENTS.md` antes de editar.
El historial de migración sigue en `MIGRATION_PROGRESS.md`.

## Estado de la rama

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
