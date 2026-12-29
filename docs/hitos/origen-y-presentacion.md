# De la primera partida recompilada a la presentación suave

[Índice de hitos](README.md)

El punto de partida de CRT Edition es DD2Recomp, el proyecto original de `gabbycat4`. En el primer commit del historial, del 11 de noviembre de 2026, la ruta comprobada arrancaba la ROM USA Rev 1 y llegaba a la apertura de la misión 1 con ejecución nativa en ese tramo. El proyecto conservó el guion de entrada y los puntos de arranque para que la comparación pudiera repetirse. [DD2Recomp original](https://github.com/gabbycat4/DD2Recomp) · [Primer commit `d01a255`](https://github.com/gabbycat4/DD2Recomp/commit/d01a2559cff3d36e77d688f8b6c462a65d0c72f5).

El programa 6502 del cartucho se traduce a código nativo al compilar. NESRecomp aporta el modelo de CPU, vídeo, audio, memoria del cartucho y mandos. `HOST_EXTRAS` da a DD2 un punto de integración para observar la imagen y componer la presentación en PC. Los cambios de suavizado se aplican a esa composición. El ritmo de las pulsaciones, los golpes y la simulación sigue siendo el de la máquina. [Integración inicial `bbee868`](https://github.com/gabbycat4/DD2Recomp/commit/bbee868a0c2f3d2973006e05bcbd224b56b16154) · [Arquitectura actual](../architecture.md).

## Lo que reveló la cámara

El proyecto comparó la misma revisión del cartucho en Mesen y en el recompilado. La nota inicial observó que Billy caminaba con actualizaciones de posición a unos 30 Hz, aunque la NES dibujaba aproximadamente a 60 Hz. También detectó una cadencia irregular de cámara. El registro del recompilado aclaró que los números del patrón eran **tiempos entre pasos**. La distancia de cada paso permanecía estable durante la marcha observada. [Mediciones originales en el commit `bbee868`](https://github.com/gabbycat4/DD2Recomp/blob/bbee868a0c2f3d2973006e05bcbd224b56b16154/notes.txt).

| Movimiento observado en la misión 1 | Distancia de cada paso | Fotogramas de NES entre pasos | Velocidad media de cámara |
| --- | --- | --- | --- |
| Caminar | 2 px | 2, 2, 3, 1 | 1 px por fotograma |
| Correr | 3 px | 3, 1, 2 | 1,5 px por fotograma |

Los ciclos completos duran ocho y seis fotogramas. La ventana de 24 fotogramas del suavizador abarca un número entero de ambos. El código estima la velocidad con los pasos recientes y acota la corrección visual al margen de recorte. Cuando la imagen se corta o la cámara se desplaza de golpe, reinicia el historial con la posición real. El log registra el desplazamiento circular de la PPU. El analizador calcula los pasos aunque la coordenada vuelva de 255 a 0. [Suavizador](../../src/dd2_smooth.c) · [Ventana y límites](../../src/dd2_smooth.h) · [Analizador](../../tools/scroll_pattern.py) · [Simulador de cámara](../../tools/smooth_sim.c).

## Del plano de NES a la ventana del PC

| Problema | Decisión de presentación | Evidencia de origen |
| --- | --- | --- |
| El fondo y el HUD cambian de desplazamiento en mitad del cuadro | Detectar la transición en el raster y limitar el suavizado al área de juego. Estabilizar el borde del HUD cuando oscila unas líneas | [Cámara y HUD `72d1d45`](https://github.com/gabbycat4/DD2Recomp/commit/72d1d45a1e62476da29d4cbdd2e72bc568ee3d1b) |
| El límite de ocho sprites por línea y la inversión alterna de OAM producen parpadeo en los solapamientos | Reconstruir las piezas visibles siguiendo las prioridades frente al fondo y ofrecer un dibujo sin ese límite con orden estable | [Orden de sprites `6351fe0`](https://github.com/gabbycat4/DD2Recomp/commit/6351fe0ac092e304058d7af03c9654bdd14c1b25) |
| Los combatientes avanzan por saltos visibles de posición | Emparejar las piezas consecutivas y mostrar el movimiento con el retraso de una actualización como máximo. Si las piezas no admiten un desplazamiento común, se dibujan en su posición nativa | [Character glide `7f2e65e`](https://github.com/gabbycat4/DD2Recomp/commit/7f2e65e5cb947e3e9d9975da69cfc9d92e88b383) |
| Los monitores rápidos pueden mostrar más imágenes que las que genera la NES | Añadir fases de presentación y usar píxeles fraccionarios en la composición. En la configuración inicial a 4×, variar la cadencia conservaba el tamaño de imagen | [Presentación a 240 Hz `e75a974`](https://github.com/gabbycat4/DD2Recomp/commit/e75a97480bb2ace463601344678a075b4934a9fc) · [Escala de presentación `c8746f0`](https://github.com/gabbycat4/DD2Recomp/commit/c8746f0f0bc8fc2d5650bc65a5700becfe1b9bd6) |

El análisis de sprites usa las piezas, su transparencia y la prioridad del fondo. Comparar solo colores sería ambiguo cuando un personaje y el escenario comparten un color. La composición principal y los modos modernos de recorte y escala pueden seguirse en el mismo archivo de integración. [Compositor de DD2](../../src/dd2_extras.c).

## Alcance de las pruebas originales

Las primeras notas registraron tres mediciones de la marcha de Billy en Mesen y una ejecución en ventana del recompilado con audio y mando. El guion archivado `route.txt` no supera la primera oleada. Con la cámara fijada por esa oleada, el guion sirve para repetir el arranque, pero la prueba de desplazamiento necesita un recorrido que libere la cámara. Los resultados de `play.log` quedaron resumidos en las notas históricas. [Notas de medición](https://github.com/gabbycat4/DD2Recomp/blob/bbee868a0c2f3d2973006e05bcbd224b56b16154/notes.txt) · [Ruta de arranque](../../route.txt).

Para estudiar otro recorrido, el ejecutable puede guardar `--scroll-log` y el analizador agrupa las distancias y los intervalos. El simulador permite contrastar la salida del mismo suavizador sobre ese registro. Para saber qué se volvió a comprobar tras cambiar de motor y añadir shaders, véase el [hito de migración](migracion-nesrecomp.md#verificación-de-la-migración).
