# PROGRESS.md

Checkpoint del 18 de diciembre de 2026. Consulta `AGENTS.md` antes de editar.
El historial de migración sigue en `MIGRATION_PROGRESS.md`.

## Estado de la rama

- Rama de desarrollo `feat/mod-fixed-punch-kick` creada desde `main` en
  `1834788`. Hito de publicación autorizado para Windows x64 v2.2.
  La referencia de distribución es la [versión en GitHub](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/releases/tag/v2.2).
  Consultar la etiqueta y el activo en GitHub para verificar el estado de publicación.
- Submódulos sin cambios, `nesrecomp` en `3bf283f` y `recomp-ui` en `93e1bf6`.
- Preservar los archivos sin seguimiento anteriores `Launcher II.jpg`,
  `Menu Options.jpg`, `double dragon II.jpg` y `release/`.
- La ROM local `dd2.nes` sigue ignorada y sin cambios. Se comprobó el mismo
  SHA-256 antes y después. Ninguna ROM rastreada ni en el ZIP.

## Producto y decisiones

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

## Reproducción del checkpoint

Desde la raíz, con la ROM local y Visual Studio 2026 Build Tools x64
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
