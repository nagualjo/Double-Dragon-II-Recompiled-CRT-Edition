# AGENTS.md

Guía para agentes de IA que trabajen en este repositorio. Las instrucciones del
usuario en la conversación tienen prioridad; este archivo fija el mínimo común
para retomar el trabajo sin perder contexto ni cambios.

## Al iniciar una sesión

1. Lee `AGENTS.md` y `PROGRESS.md`. Consulta `README.md` (documento bilingüe
   mantenido) y, para el contexto histórico de la migración,
   `MIGRATION_PROGRESS.md`.
2. Comprueba el estado real antes de editar: rama, `git status`, `git diff`,
   `git diff --cached` y `git submodule status`. No supongas que coincide con
   `PROGRESS.md`; si difiere, actualízalo.
3. Distingue el código propio (`src/`, `assets/`, `packaging/`, `tools/`,
   `CMakeLists.txt`, `game.toml`, documentación) de los componentes de terceros
   fijados como submódulos (`nesrecomp/`, `recomp-ui/`). No modifiques los
   submódulos ni sus propios archivos de instrucciones salvo que la tarea lo
   pida explícitamente.
4. Si vas a trabajar dentro de un submódulo, lee también sus instrucciones
   locales; por ejemplo, `nesrecomp/AGENTS.md`.

## Reglas de trabajo

- Preserva el trabajo existente, incluidos los archivos sin seguimiento. No uses
  comandos destructivos (`git reset --hard`, `git clean`, `git checkout --`,
  `git restore` sobre cambios ajenos, borrados forzados) para limpiar o revertir.
- Trabaja en incrementos pequeños y comprobables. Distingue siempre entre
  implementado, verificado, pendiente, fallido y bloqueado. No afirmes que algo
  funciona solo porque lo diga la documentación o un commit: aporta evidencia
  (archivo, comando, salida o ejecución).
- No ejecutes commit, push, merge, rebase, tag ni despliegue sin autorización
  explícita del usuario.
- No añadas ni incluyas en cambios o commits: ROMs (`*.nes`), secretos, builds
  (`build*`, `release/`, etc.), cachés, capturas temporales ni archivos ajenos a
  la tarea. Respeta `.gitignore`.
- Los archivos sin seguimiento que ya estén en el árbol de trabajo son del
  usuario: no los borres, muevas ni añadas por iniciativa propia.
- Para cambios en controles o MODs, compila el host y ejecuta
  `python tools/test_fixed_attacks.py "build-fixed-mod/Release/Double Dragon II CRT.exe"`
  con la ruta de tu compilación y, si procede, `--rom <ruta>`. Consulta
  `docs/fixed-controls.md` y valida el menú con un perfil temporal. No sustituyas
  la referencia original de 3.000 fotogramas por el resultado de una prueba fallida.
  Si la tarea es documental, no compiles ni ejecutes el juego.
- Para widescreen, aplica el reparto de pruebas acordado en el
  [documento maestro](docs/widescreen-maestro.md#nueva-política-de-pruebas-para-este-proyecto).
  El Builder ejecuta la compilación incremental y el caso breve del cambio.
  Andrés realiza las partidas y las comprobaciones exhaustivas.
- Haz cambios mínimos y coherentes con el estilo existente. `README.md` es el
  documento mantenido; `README.en.md` y `README.es.md` pueden estar desfasados
  (ver `PROGRESS.md`).

## Configuración predeterminada de las compilaciones

- En perfiles nuevos, establecer **Controls → Player 2** en **None**.
- En **Settings → Display**, establecer **Fullscreen** en **Borderless** y **Shader** en **CRT Fast**.
- En **Mods**, activar **Character select** y **Story routes**, y dejar **Abobo** seleccionado para P1.
- Aplicar estos valores al preparar una compilación y respetar las preferencias ya guardadas.

## Mantenimiento de la continuidad

- Para preparar un storyboard o ilustrar una introducción, transición o
  desenlace de cualquiera de las seis campañas, lee primero el
  [prompt maestro de cartelas NES](docs/Personajes%20Especiales/PROMPT_MAESTRO_CARTELAS_NES.md).
  Consulta la [Biblia Narrativa](docs/Personajes%20Especiales/Double_Dragon_II_Biblia_Narrativa_v02.md),
  las decisiones aprobadas para la escena y las referencias visuales antes de
  generar. Aplica la revisión a 1× y conserva el original, el arte reducido y
  la cartela con el texto aprobado.
- Si la producción se delega a otra IA, entrégale el prompt maestro completo,
  la Biblia Narrativa y las referencias aprobadas que correspondan al encargo.
  La [guía de ilustraciones](docs/Personajes%20Especiales/GUIA_ILUSTRACIONES_INTRO.md)
  conserva los ejemplos técnicos de la introducción de Abobo.

- Actualiza `PROGRESS.md` en checkpoints útiles, sobre todo al completar o
  interrumpir una tarea. Refleja el estado actual, no un historial completo:
  cambios, evidencia, pendientes, bloqueos y siguiente acción.
- No dupliques el historial de migración: ese detalle vive en
  `MIGRATION_PROGRESS.md`.
- Si falta un dato o una comprobación, escribe «Desconocido» o «Pendiente de
  comprobar» en lugar de inventarlo.

## Al cerrar un bloque de trabajo

1. Revisa `git status` y `git diff` (y `git diff --check` si aplica).
2. Confirma que solo cambiaste los archivos autorizados.
3. Actualiza `PROGRESS.md` con lo verificado y lo que queda pendiente.
4. Informa qué cambió, qué se comprobó y qué falta; no hagas commit ni push sin
   autorización.

## Datos clave del proyecto

- Port nativo para PC de *Double Dragon II: The Revenge* (NES, USA Rev 1)
  basado en NESRecomp; la capa CRT es solo de presentación. Licencia PolyForm
  Noncommercial 1.0.0; los componentes de terceros conservan sus licencias.
- Objetivo validado: Windows x64. Linux y macOS no están validados para este
  port según el README.
- El MOD de ataques es opcional. Conserva juntos el ejecutable y los manifiestos
  de `mods/packages`. No distribuyas `mods/state.toml`, diagnósticos ni partidas.
  La lógica del MOD vive en `mods/fixed_attacks.c`, separada de la presentación CRT.
- La ROM es necesaria para configurar/compilar y para jugar, pero no está en el
  repositorio y nunca debe añadirse. En CI se restaura desde secretos, que no
  deben imprimirse ni copiarse a archivos del repositorio.
- Las releases se generan desde `.github/workflows/release.yml`; no publiques
  nada sin autorización.
