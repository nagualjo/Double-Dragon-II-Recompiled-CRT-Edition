# Migración a NESRecomp oficial y shaders CRT

[Índice de hitos](README.md)

La migración de diciembre de 2026 adoptó el motor oficial, conservó la presentación de DD2Recomp y añadió los cuatro presets CRT al lanzador. La decisión debía preservar los 240 Hz de presentación que ya tenía el proyecto, junto con los ajustes propios de cámara, personajes y recorte. [Commit de migración `ee7fa56`](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/commit/ee7fa5645c0d220a39b8207b5bde40147a179a62) · [Bitácora de migración](../../MIGRATION_PROGRESS.md).

## Qué se conservó y por qué

| Componente | Decisión | Motivo |
| --- | --- | --- |
| NESRecomp | Fijar el motor oficial en `3bf283f` en lugar de continuar con la rama `dd2-240hz` | Esa revisión ya incluía la integración de las fases intermedias y la cadencia de ventana del fork. El commit de integración `3f7421c` es ancestro de `3bf283f` en el historial local. |
| recomp-ui | Fijar `93e1bf6`, la revisión usada por la referencia de Super Mario Bros. | Proporcionaba el selector de presets de vídeo que necesitaba el lanzador. |
| Compositor de DD2 | Mantener `dd2_extras.c` y `dd2_smooth.c` junto con las interfaces `CycHostExtras` y `cyc_render.h` | Las interfaces seguían disponibles. Los ajustes de suavizado, HUD y recorte pudieron pasar al nuevo host con su comportamiento existente. |

El motor admite presentar una captura de la imagen mientras avanza el siguiente fotograma de máquina. El compositor de DD2 seguía consultando la PPU activa al generar cada fase intermedia. Activar `present_from_snapshot` en esas condiciones habría permitido mezclar muestras de dos momentos. La configuración conservó la presentación secuencial. Ese límite explica por qué subir la frecuencia de presentación depende tanto de lo que cuesta componer y entregar cada imagen. [Contrato del host fijado en el submódulo](https://github.com/mstan/nesrecomp/blob/3bf283f01dbe0de40785bea89d59ab568af5386d/runner/cyc/cyc_host_extras.h) · [Compositor](../../src/dd2_extras.c) · [Decisión registrada](../../MIGRATION_PROGRESS.md#decisions).

## Integración de los shaders

CMake indica al host dónde encontrar `assets/shaders` y lo prepara junto al ejecutable. El lanzador enumera los presets. La elección se guarda en `[Display] Shader` en `config.ini`. Los presets aplican una pasada GLSL a la imagen compuesta. CRT Fast usa líneas y máscara RGB con muestreo nearest, Soft suaviza el fósforo, Warm simula la mezcla de color del vídeo compuesto y Sharp conserva contornos duros. El selector incluye **None** y la salida SDL sigue disponible cuando falta un preset o el renderizador no admite la ruta GLSL. [Configuración de CMake](../../CMakeLists.txt) · [Presets y contrato de dibujo](../../assets/shaders/README.md).

La portabilidad de compilación añadió otra dificultad. El `worker.cpp` de persistencia usaba `std::system_error` sin incorporar su cabecera en el entorno de Clang. El proyecto introdujo la inclusión desde CMake. Más tarde, durante Ataques fijos, se detectó que Visual Studio extendía esa opción a archivos C. La corrección que quedó limita el ajuste al archivo C++ que lo requiere. [Caso de Visual Studio y verificación](../fixed-controls.md#f-decisiones-y-riesgos) · [Configuración actual](../../CMakeLists.txt).

## Verificación de la migración

| Caso histórico | Observación registrada |
| --- | --- |
| Compilación y shaders | Compilación limpia y prueba oculta de 120 fotogramas a 240 Hz. Los cuatro presets compilaron y se inspeccionaron capturas. La preferencia de shader se conservó en el lanzador. |
| Cadencia | Con VSync apagado se observaron tres fases adicionales por fotograma de máquina al solicitar 240 imágenes/s. También se observaron una a 120 y dos a 180. |
| Controles y audio | La misión 1 se alcanzó con teclado o mando virtual. Se comprobó movimiento independiente de P2 mediante entradas automatizadas. El audio se registró a 48 kHz sin interrupciones de búfer en esas ejecuciones. |
| Composición de DD2 | Los registros de raster y OAM mostraron que el HUD y el dibujo sin límite de sprites seguían activos. La ruta fijaba la cámara en la primera oleada, por lo que ese pase dejó pendiente volver a medir el suavizado en movimiento. |

Las cifras corresponden a las ejecuciones de migración y al perfil usado entonces. El detalle de las pruebas está en las etapas 2 a 4 del registro histórico. La medición de interpolación bajo Widescreen y con CRT Fast tiene su propio perfil y sus propios resultados. [Registro de la migración](../../MIGRATION_PROGRESS.md#stage-2---build-completed) · [Cadencia con Widescreen](../widescreen-maestro.md#presentación-y-cadencia-en-windows).
