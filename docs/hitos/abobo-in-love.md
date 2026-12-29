# Abobo in Love · del guion a la partida

[Índice de hitos](README.md) · [Guion y textos de pantalla](../Personajes%20Especiales/ABOBO_IN_LOVE_GUION.md) · [Sistema de historias](../story-routes.md)

Abobo in Love fue la primera campaña alternativa llevada al juego. Marian ayuda a Abobo tras una pelea y él confunde ese gesto con amor. Al enterarse de su secuestro, decide enfrentarse a su propia banda. El guion cambió el punto de vista y las escenas que enmarcan la partida. Las misiones y su orden se conservaron. El contraste entre el narrador solemne y la hamburguesa que cae marcó el tono de las ilustraciones. [Continuidad aprobada](../Personajes%20Especiales/ABOBO_IN_LOVE_CONTINUIDAD.md) · [Guía de las seis campañas](../Personajes%20Especiales/README.md).

## Qué se integró en cada entrega

| Entrega | Momento y contenido | Evidencia del repositorio |
| --- | --- | --- |
| Windows v2.5 · Six Paths of Revenge | Al iniciar en la misión 1 con Abobo en P1 se conserva la cartela nativa de apertura y se muestran seis ilustraciones. El almacén cierra el prólogo y da paso a **Love Hurts**, área 0. | [Notas de estreno](../../packaging/RELEASE_NOTES_v2.5.md) · [Integración `2085d18`](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/commit/2085d18) |
| Windows v2.6 · Love Takes Flight | Al terminar la misión 1, el destino es el área 1. Se muestran la victoria en el garaje, la llamada, la dimisión y el título de la misión 2. Después comienza el helipuerto. | [Notas de v2.6](../../packaging/RELEASE_NOTES_v2.6.md#español) · [Integración `1dc2e25`](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/commit/1dc2e25) |
| Love Is in the Air · entrega posterior | Al terminar la misión 2, las cuatro cartelas presentan la carrera, el agarre al patín, el chiste del vuelo y el título de la misión 3. Después carga el área 2, el interior del helicóptero. | [Cartelas vigentes y pruebas](../../assets/story/abobo-in-love/transitions/love-is-in-the-air/README.md#integración-en-el-juego) · [Integración `eb58265`](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/commit/eb58265) |

## Por qué el arte se compone en el anfitrión

El prólogo de NES determina el momento de cada pantalla y procesa A, B y Start. El perfil de Abobo reutiliza esa secuencia con sustituciones temporales de lectura, acotadas a los bytes esperados de USA Rev 1. CMake integra los PNG propios y el compositor dibuja los glifos leyendo el banco CHR del cartucho del jugador. En la apertura se conservan el fotograma y el fundido nativos y se reemplazan sus dos últimas líneas. El mismo espaciado servía para casi todo el prólogo, pero en el almacén la última línea necesitó espaciado compacto para conservar los glifos completos. [Investigación del prólogo](../story-intro-research.md#introducción-de-abobo) · [Compositor](../../src/dd2_story_intro.c) · [Recursos de compilación](../../CMakeLists.txt).

Las ilustraciones se redujeron a un área de 156 × 112 dentro de la cartela de 256 × 240. El equipo revisó a 1× si se entendían el gesto, la silueta y los objetos, y a 4× si la reducción respetaba los contornos y la trama. Una lección fue usar una paleta coherente para todo el material de una figura. Cambiarla por bloques había dejado parches rectangulares en el abdomen de Abobo y en los guardias del almacén. En Love Is in the Air se eligió la reducción Box para mantener el rotor y el encuadre completo en P03. Se conservó el texto ya aprobado al cambiar los maestros de P01 y P03. [Guía de producción a resolución nativa](../Personajes%20Especiales/GUIA_ILUSTRACIONES_INTRO.md) · [Comparación de los maestros](../../assets/story/abobo-in-love/transitions/love-is-in-the-air/README.md#maestros-vigentes-de-p01-y-p03).

Las dos transiciones usan el mismo [contrato de Story Routes](../story-routes.md#tarjetas-de-historia). El avance prepara la secuencia, el despachador nativo la abre y el contador permite elegir la cartela. Así el destino sigue siendo un área válida del juego. La clave `74` se mantuvo desde v2.5 hasta la entrega de Love Is in the Air. Cada ejecutable resuelve esa clave con sus propios recursos. Las comparaciones de imagen tras cargar se hicieron dentro de la misma compilación. [Perfil y áreas de destino](../../mods/story_profiles.c) · [Bucle de temporización](../../mods/story_progression.c).

## Pruebas y alcance

| Caso | Qué quedó comprobado |
| --- | --- |
| Prólogo y Love Hurts | La prueba contrastó la apertura y los glifos con la imagen nativa, comprobó que aparecieran las seis ilustraciones y verificó la llegada al área 0. Pasaron el avance con A/B, la reproducción automática y el salto con Start. Al guardar en el fotograma 1200 y repetir hasta el 1210, coincidió el PNG. Abobo solo en P2 conservó el prólogo de P1 y empezar directamente en misión 2 abrió el helipuerto. [Prueba del prólogo](../../tools/test_abobo_intro.py). |
| Love Takes Flight | Con el evento de fin de misión 1 preparado, las cuatro imágenes a 1× coincidieron con los PNG y el juego entró al helipuerto. El registro incluye las pruebas de Start, de inicio directo en el nivel y de Abobo solo en P2. [Resultados de la entrega](../../PROGRESS.md#abobo-in-love--guion-de-campaña). |
| Love Is in the Air | Con el evento de fin de misión 2 preparado, las capturas de los fotogramas 1395, 1575, 1710 y 1845 coincidieron con P01 a P04. Una ejecución con el renderizador de Windows y CRT Fast comprobó el orden y la lectura de las cartelas. Tras guardar dentro de P01, los 200 fotogramas de RAM registrados a continuación coincidieron con la reproducción continua. La prueba de Start avanzó la secuencia y el juego cargó la misión 3. [Verificación de la secuencia](../../assets/story/abobo-in-love/transitions/love-is-in-the-air/README.md#integración-en-el-juego). |
| Presentación con Widescreen | Preview 1 repitió el prólogo, una recarga y ambas transiciones. Las cartelas quedaron centradas y se comprobó el encuadre que correspondía al regresar al juego en las misiones 2 y 3. [Matriz de compatibilidad](../widescreen-maestro.md#compatibilidad-de-169-con-otros-mods). |

En Love Is in the Air se amplió el tiempo de lectura. El bucle nativo cuenta una espera cada tres interrupciones de vídeo. El ajuste hace que el contador de la cartela baje cada dos esperas, y conserva la fase en el contador de la escena para reconstruirla al cargar. A 60 imágenes de máquina por segundo, las duraciones observadas cambiaron así. [Implementación del contador](../../mods/story_progression.c) · [Registro de temporización](../../assets/story/abobo-in-love/transitions/love-is-in-the-air/README.md#integración-en-el-juego).

| Plano | Fotogramas anteriores | Fotogramas después del ajuste |
| --- | ---: | ---: |
| P01 | 166 | 334 |
| P02 | 135 | 270 |
| P03 | 168 | 336 |
| P04 | 134 | 266 |

El [guion de campaña](../Personajes%20Especiales/ABOBO_IN_LOVE_GUION.md#desenlace-y-epílogo) conserva las ideas y textos para las misiones posteriores, el desenlace y el epílogo. El perfil integrado tiene cartelas para entrar en las áreas 1 y 2. La partida completa con las dos transiciones y la revisión de la imagen en el CRT físico siguen pendientes. [Perfil actual](../../mods/story_profiles.c) · [Estado de campaña](../../PROGRESS.md#abobo-in-love--guion-de-campaña).
