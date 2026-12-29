# Continuidad y verificación

Andrés fija el comportamiento esperado y comprueba cómo se percibe durante la partida. El Builder convierte la observación en una reproducción breve, mide el fallo y verifica la corrección en una compilación identificable. Un caso queda listo para retomar cuando se conoce el último resultado, la evidencia que lo respalda y la siguiente comprobación. [Protocolo del repositorio](../../AGENTS.md#al-cerrar-un-bloque-de-trabajo) · [Reparto de pruebas de Widescreen](../widescreen-maestro.md#nueva-política-de-pruebas-para-este-proyecto).

## Caso real · La ventana se ensanchaba al bajar el volumen

Andrés pidió que la ventana siguiera el aspecto al activar Widescreen durante la partida. El primer candidato ajustaba la vista al pasar de Original a 16:9. En una revisión posterior, el Builder cambió el volumen y observó un segundo salto de tamaño. El host todavía tenía guardado el tamaño nominal de Original y volvía a aplicarlo al sincronizar los ajustes. El adaptador actualiza ese tamaño nominal al confirmar el nuevo lienzo y conserva el ajuste explícito de escala. [Adaptador y conexión con el host](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/blob/widescreen-xbox-update/src/dd2_window.c) · [Diseño del ajuste de ventana](../widescreen-maestro.md#ajuste-de-ventana-durante-la-partida).

La reproducción carga un guardado, avanza 48 fotogramas y fija el área cliente en 466 × 450. Activa Widescreen, avanza otros 12 fotogramas y baja el volumen de 100 a 95 desde el menú. El perfil de prueba usa recorte personalizado, escala 4× y el controlador de vídeo simulado de SDL. El arnés local `build-widescreen-mod-compat/test_window_volume_fixed.py` comprueba que el volumen cambie y que el área cliente conserve su tamaño. Para auditar un resultado histórico se coteja la huella del ejecutable del informe, ya que el arnés toma el binario de la carpeta de compilación incremental.

| Ejecutable, prefijo SHA-256 | Al activar 16:9 | Tras bajar el volumen | Informe local en `build-widescreen-mod-compat/` |
| --- | ---: | ---: | --- |
| `2c210225` | 801 × 450 | 1.024 × 575 | `widescreen-window-volume.json` |
| `d9bc6dc7` | 801 × 450 | 801 × 450 | `widescreen-window-volume-fixed.json` |

La medición comprueba el tamaño que reporta SDL en los pasos del caso. El registro archivó por separado la regresión del cambio de aspecto, la escala manual y la comprobación que requiere la pantalla real. En el CRT de Andrés todavía queda probar la conmutación en ambos sentidos con CRT Fast y bajar un paso el volumen en 16:9. [Prueba de ventana y alcance](../widescreen-maestro.md#ajuste-de-ventana-durante-la-partida).

## Qué permite concluir cada registro

| Registro | Qué responde |
| --- | --- |
| Traza nativa y entradas registradas | Si el estado del juego coincide en el mismo tramo y con los mismos mandos. Si una oleada cambia su posición inicial por diseño, la prueba identifica ese cambio y repite la comparación de paridad desde posiciones comunes. [2P y compatibilidad](widescreen-verificacion.md#qué-quedó-verificado-con-preview-1). |
| Captura antes del shader | Si el compositor conservó el HUD y dibujó el terreno y los sprites donde debían verse. Se indica la escala y qué zona o fotogramas se compararon. [Pruebas del piloto](widescreen-piloto.md#qué-cambió-tras-probar-la-calle). |
| Captura de Windows y prueba física | La captura comprueba la salida del shader en el entorno registrado. La prueba humana comprueba lo que se ve en el monitor durante la partida, incluida la cadencia y la respuesta de la ventana. [Cadencia con CRT Fast](widescreen-verificacion.md#cadencia-con-crt-fast). |

## Retomar el trabajo

El progreso señala el candidato y el estado de las pruebas. La guía maestra enlaza el caso, el método y los resultados. Si una sesión termina a mitad de un bloque, el registro local `build-widescreen-automation/checkpoint.md` conserva el punto de partida de la implementación. Para reproducir una observación, se anota la misión o el contexto del menú, el punto de inicio, la secuencia de acciones, el primer síntoma y el entorno. Quien recibe el caso puede repetirlo con el mismo ejecutable y contrastar su resultado con el criterio pendiente. Los guardados, perfiles temporales e informes detallados se conservan en el entorno de pruebas. [Estado y candidato](../../PROGRESS.md#widescreen-169--estado-actual) · [Resultados por versión](widescreen-verificacion.md).
