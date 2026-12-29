# Historia técnica de Double Dragon II CRT

La historia empieza con la primera ruta recompilada de la misión 1 y sigue hasta las campañas y Widescreen 16:9. Cada hito reúne la decisión, el problema técnico, la solución y las pruebas que permiten retomarlo. Los documentos técnicos de cada mod y sus tablas siguen siendo la referencia para modificarlo.

## Hitos en orden de trabajo

| Hito | Qué merece quedar documentado | Documento y estado |
| --- | --- | --- |
| Origen de DD2Recomp y presentación | Primera ruta nativa, medidas de cámara y HUD, orden de sprites e interpolación hasta 240 imágenes/s | [Origen y presentación](origen-y-presentacion.md) · Revisado |
| Migración a NESRecomp oficial y CRT Edition | Elección de los submódulos, integración de shaders, persistencia y alcance de las pruebas | [Migración y shaders CRT](migracion-nesrecomp.md) · Revisado |
| Compilación y distribución | Del primer ZIP y AppImage a los paquetes con manifiestos. Identidad del cartucho, compilación limpia y ajustes de CI | [Compilación y distribución](compilacion-y-distribucion.md) · Revisado |
| Ataques fijos · v2.2 | Qué lee la rutina de botones, por qué solo se ajusta la rama izquierda y cómo se verificó el uppercut | [Ataques fijos](../fixed-controls.md) · Revisado como referencia |
| Selector de niveles · v2.3 | Correspondencia de nueve misiones con quince áreas, punto de enganche y pruebas de partida nueva, Continue y carga | [Selector de niveles](../level-select.md#selector-de-niveles-para-dd2) · Revisado |
| Selector de personajes · v2.4 | Seis perfiles, correspondencia de botones, OAM, paletas, selección de ambos jugadores y estados guardados. Agarres, armas, lanzamiento y estrella del Ninja | [Selector de personajes](../character-select.md), [investigación](../character-select-research.md) y [auditoría de combate](../combat-visual-audit.md) · Revisado |
| Story Routes · v2.5 | Perfil de P1, desbloqueo en 2P, enlaces de áreas y escenas, claves guardadas, carga y Continue | [Story Routes](../story-routes.md) · Revisado |
| Abobo in Love · desde v2.5 | Del guion y storyboard a las cartelas del juego. Love Hurts, Love Takes Flight y Love Is in the Air, con pruebas y entregas identificadas | [Abobo in Love](abobo-in-love.md) · Revisado |
| Widescreen 16:9 · piloto y Preview 1 | Tablas del mapa, sincronización de cámara y sprites, entradas y lanzamientos en los márgenes, correcciones por escena y publicación | [Del piloto a Preview 1](widescreen-piloto.md), [guía maestra](../widescreen-maestro.md) y [caso de estudio](../portafolio-dd2-widescreen.md) · Revisado |
| Widescreen 16:9 · verificación y candidato local | 2P, compatibilidad, carga y Continue, cadencia, ventana, Ninja de la misión 8 y mando Xbox. Evidencia por compilación y pruebas físicas pendientes | [Verificación y candidato local](widescreen-verificacion.md) · Revisado |
| Continuidad y verificación | Del reporte a una reproducción breve, con resultados por ejecutable, alcance de las pruebas y punto de reanudación | [Continuidad y verificación](continuidad-y-verificacion.md) · Revisado |

## Cómo leer la evidencia

- El [README principal](../../README.md) explica cómo instalar, compilar y usar el proyecto. [PROGRESS.md](../../PROGRESS.md) indica el estado de trabajo. Las [notas de versión](../../packaging/) describen lo que llegó a cada paquete.
- Un commit acredita qué cambió. Un resultado registrado acredita qué se observó en el caso y entorno descritos. Las etiquetas públicas, las compilaciones locales y los cambios de la rama de trabajo se identifican por separado.
- En los mods que consultan el juego original, se enlaza la rutina del desensamblado y se indica su correspondencia con la versión USA Rev 1 utilizada por DD2 CRT. Las tablas recogen lo que se midió o lo que implementa el mod, con su fuente. [Ejemplo de botones, estados y ramas en Ataques fijos](../fixed-controls.md#botones-de-ataque-fijos-para-dd2).

**Revisión completa.** Quedan documentados los once hitos del índice. El estado de la implementación y sus comprobaciones pendientes se mantienen en [PROGRESS.md](../../PROGRESS.md) y la [guía maestra de Widescreen](../widescreen-maestro.md#trabajo-pendiente-y-orden-de-implementación).
