# PROGRESS.md

Estado actual del repositorio. Observación: 2026-12-17. Protocolo de
continuidad incorporado el 2026-12-18 en el commit inmediatamente posterior a
`d7861c3`. Registro histórico de la migración: `MIGRATION_PROGRESS.md`.

## Propósito y estado actual

- Propósito: port nativo para PC de *Double Dragon II: The Revenge* (NES, USA
  Rev 1) mediante NESRecomp (recompilación estática 6502 y backend de ciclo) con
  una capa de presentación CRT (suavizado, glide, imágenes extra, recorte de
  bordes y shaders). La capa CRT no altera la lógica del juego. Windows x64 es
  el objetivo validado; licencia PolyForm Noncommercial 1.0.0; la ROM no está
  incluida.
- Git: el commit de continuidad se creó sobre `main` en `d7861c3` (`Use CRT
  effects GIF in README header`, 2026-12-11), que estaba sincronizado con
  `origin/main` (0/0 según Git local; la API de GitHub informaba `main` =
  `d7861c3`). El HEAD vigente debe comprobarse con `git log -1`.
- Árbol de trabajo: sin modificaciones rastreadas ni preparadas antes de esta
  tarea. `AGENTS.md` y `PROGRESS.md` se incorporan en el commit de continuidad;
  los archivos sin seguimiento preexistentes se preservan.
- Archivos sin seguimiento preexistentes que deben preservarse:
  `Launcher II.jpg`, `Menu Options.jpg`, `double dragon II.jpg` y `release/`.
- `dd2.nes` existe en la copia local y está ignorado por Git; `git ls-files
  '*.nes'` no devuelve nada. No se leyó ni modificó.
- Release publicada observada: `v2.1` (2026-12-08) con
  `Double.Dragon.II.CRT-Linux-x86_64.AppImage`,
  `Double.Dragon.II.CRT-Windows-x64.v2.1.zip` y `README-Linux.txt`; el tag
  `v2.1` apunta a `3ca2378`. También existe `v2.0` (2026-12-07). La carpeta
  local `release/` contiene artefactos `V2.0` sin seguimiento.

## Funcionalidades y fases

| Área | Estado | Evidencia |
|---|---|---|
| Recompilación y backend NESRecomp | Registrado como completado y validado en ejecuciones previas; no re-ejecutado en esta observación | `CMakeLists.txt`, submódulos fijados, `MIGRATION_PROGRESS.md` (etapas 1, 2 y 4) |
| Launcher y ajustes en `config.ini` | Registrado como completado y verificado en etapa previa; no re-ejecutado | `README.md`, `MIGRATION_PROGRESS.md` (etapa 3), `build_release/assets` y DLLs presentes |
| Presentación DD2 (suavizado de cámara, glide, imágenes/s, sin límite de sprites, línea HUD, recorte) | Implementado en fuentes; verificado en ejecuciones previas según registro; pendiente de reverificar | `src/dd2_extras.c`, `src/dd2_smooth.c`, `src/dd2_smooth.h`, `tools/smooth_sim.c`, `README.md`, `MIGRATION_PROGRESS.md` (etapa 4) |
| Shaders CRT | Implementado; presets presentes; verificado en ejecuciones previas según registro; no re-ejecutado | `assets/shaders/crt-{fast,soft,warm,sharp}.glslp`, `assets/shaders/_passes/`, `assets/shaders/README.md` |
| Guardado/rebobinado, 2P y controles | Documentado en `README.md`; 2P y pad virtual figuran en el registro de migración; no re-ejecutado | `README.md`, `MIGRATION_PROGRESS.md` (etapa 4) |
| Migración a NESRecomp oficial | Completada según registro histórico; no re-verificada | `MIGRATION_PROGRESS.md` (etapas 0–5) |
| CI de release | Workflow presente; últimas ejecuciones fallidas en Windows | `.github/workflows/release.yml`, API de GitHub (ver Problemas) |
| Artefactos locales | Presentes; no ejecutados en esta observación | `build/dd2recomp.exe`; `build_release/Double Dragon II CRT.exe` (12.550.656 bytes), DLLs y `assets/` |

## Trabajo en curso y próximas tareas

- En curso: ninguno en código. Esta tarea añadió la documentación de
  continuidad (`AGENTS.md` y `PROGRESS.md`).
- Próximas tareas propuestas, ninguna iniciada:
  1. Reconciliar `README.en.md` y `README.es.md` con `README.md`, o marcar
     oficialmente su estado obsoleto. Criterio de aceptación: ambos documentos
     coinciden con el contenido mantenido o queda registrada la decisión;
     requiere autorización por afectar documentación no solicitada.
  2. Investigar el fallo del job `windows` en el CI de release y decidir si se
     corrige en el proyecto. Criterio de aceptación: ejecución del workflow en
     verde con artefacto Windows, o bloqueo documentado con evidencia de logs;
     requiere autorización.
  3. Verificar la release `v2.1` publicada en un entorno limpio (descompresión,
     comprobación de que no incluye ROM, arranque). Criterio de aceptación:
     pasos y resultados registrados. No realizado aquí.
  4. Opcional (registrado en `MIGRATION_PROGRESS.md`): prueba de sesión con dos
     mandos físicos. Criterio de aceptación: ejecución documentada.

## Problemas, limitaciones e incertidumbres

- CI: las tres últimas ejecuciones de `Release builds` figuran como `failure`
  (2026-12-07, dos veces sobre `5fa762a`; 2026-12-08 sobre `3ca2378`). En la
  última, el job `windows` falló en el paso `Build`, `linux` terminó con éxito
  y `release` quedó omitido. La causa exacta del fallo de Windows está
  **Pendiente de comprobar** (no se consultaron los logs del paso en esta
  sesión). La release `v2.1` sí está publicada; cómo se generó y publicó es
  **Desconocido**.
- Documentación desfasada: `README.en.md` y `README.es.md` fueron tocados por
  última vez en `fd727c2` (2026-12-07) y difieren de `README.md`; por ejemplo,
  aún referencian `assets/images/dd2-cartucho.gif` y pasos anteriores del
  launcher. No se modificaron.
- Pruebas: no se detectó suite automatizada en la raíz (sin referencias a
  `add_test`/`ctest` en `CMakeLists.txt` ni en el workflow; sin directorio de
  pruebas propio). La validación observada es manual y de ejecución.
- Plataformas: Linux y macOS no están validados para este port según el README.
- Las verificaciones de runtime de `MIGRATION_PROGRESS.md` son evidencia previa
  y no se re-ejecutaron en esta observación. El segundo mando físico no estaba
  disponible en esa prueba.
- `capture.txt` no existe; sin él, el bloque de código que el juego copia a RAM
  usa el intérprete de NESRecomp (según README y `CMakeLists.txt`).
- El árbol contiene artefactos y archivos sin seguimiento del usuario; no deben
  incluirse en cambios ni commits.

## Verificaciones y comandos ejecutados (2026-12-17, antes del commit de continuidad)

| Comprobación | Resultado observado |
|---|---|
| `git rev-parse --show-toplevel` | `C:/DD2-MIGRATION/04-DD2-WORK` |
| `git status --short --branch` | `## main...origin/main`; sin cambios rastreados; sin seguimiento: los cuatro archivos preexistentes y los dos documentos nuevos (antes de prepararlos) |
| `git diff --stat` y `git diff --cached --stat` | Vacíos (sin cambios rastreados; los documentos nuevos no están rastreados) |
| `git log -1` | `d7861c3` — `Use CRT effects GIF in README header` — 2026-12-11 22:24:50 -0300 |
| `git log -1 -- MIGRATION_PROGRESS.md` | `ee7fa56` — `Migrate to official NESRecomp and add display shaders` — 2026-12-02 |
| `git rev-list --left-right --count origin/main...HEAD` | `0 0` |
| `git submodule status` | `3bf283f` `nesrecomp` (`v0.2.0-968-g3bf283f`) y `93e1bf6` `recomp-ui` (`coverage-20261018-252-g93e1bf6`), sin modificaciones |
| `git ls-files -- '*.md'` | Documentos rastreados: `README.md`, `README.en.md`, `README.es.md`, `MIGRATION_PROGRESS.md`, `assets/shaders/README.md`, `packaging/RELEASE_NOTES.md`; no existían `AGENTS.md` ni `PROGRESS.md` en la raíz |
| `git ls-files -- '*.nes'` | Vacío: ninguna ROM rastreada |
| Comprobación de archivos | Existen los 4 `.glslp`, `_passes/`, las imágenes y rutas de empaquetado citadas por el workflow; `build_release/Double Dragon II CRT.exe` y `build/dd2recomp.exe` presentes (solo existencia, no ejecutados) |
| API de GitHub (lectura) | Repo `main`; rama `main` en `d7861c3`; ejecuciones y releases descritas arriba |
| `git diff --check` | Sin errores en cambios rastreados; `AGENTS.md` y `PROGRESS.md` se revisaron aparte y no tienen espacios finales ni tabulaciones |

No se ejecutaron compilación, pruebas ni el juego/launcher. No se modificó
código, configuración, submódulos, shaders ni recursos.

## Último punto estable y primera acción recomendada

- Último punto estable previo a este commit: `main` en `d7861c3`, publicado en
  `origin/main`, con el árbol rastreado limpio y los cambios locales
  preexistentes preservados. La última validación de ejecución registrada en
  `MIGRATION_PROGRESS.md` (última edición `ee7fa56`, 2026-12-02) es anterior a
  los commits de documentación; no se re-ejecutó aquí.
- Primera acción recomendada: leer `AGENTS.md` y `PROGRESS.md`, comprobar
  `git status` y acordar con el usuario la siguiente tarea. Si se continúa con
  documentación, no compilar ni ejecutar el juego. Prioridad sugerida: aclarar
  el desfase de `README.en.md`/`README.es.md` o investigar el fallo Windows del
  CI.
