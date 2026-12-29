# Guía de trabajo · Six Paths of Revenge

Esta guía conecta la biblia narrativa con el sistema de historias del proyecto.
Las fuentes de esta carpeta sirven de referencia creativa para seis campañas
alternativas. Abobo in Love tiene integrada la introducción y las dos primeras
transiciones. La [cronología técnica de Abobo](../hitos/abobo-in-love.md) detalla
qué llegó a cada entrega y qué se verificó.

## Fuentes y prioridad

- [Biblia narrativa v0.2](Double_Dragon_II_Biblia_Narrativa_v02.md) define el universo, los seis protagonistas y los arcos generales. Sus títulos, recorridos y finales son provisionales. El original editable se conserva en [DOCX](Double_Dragon_II_Biblia_Narrativa_v02.docx).
- [Abobo in Love · continuidad v0.3](ABOBO_IN_LOVE_CONTINUIDAD.md) desarrolla la primera campaña. Sus decisiones expresamente aprobadas guían a Abobo. Los borradores y las opciones pendientes requieren revisión.
- [Dirección gráfica de las seis campañas](DIRECCION_GRAFICA_CAMPANAS.md) fija el retrato de Marian como referencia para la luz, la trama y el marco de las ilustraciones.
- [Prompt maestro de cartelas NES](PROMPT_MAESTRO_CARTELAS_NES.md) reúne el proceso de storyboard, generación, reducción y revisión para las seis campañas. Se puede entregar a otra IA junto con la Biblia y las referencias aprobadas.
- [Sistema de historias](../story-routes.md) describe lo que el código permite hoy.
- [Investigación de introducciones](../story-intro-research.md) recoge las posibilidades y límites de nuevas pantallas.
- [Guía de ilustraciones de introducción](GUIA_ILUSTRACIONES_INTRO.md) recoge el proceso de dibujo, reducción y verificación para las próximas campañas.

Las fuentes creativas describen intenciones. El código y las pruebas determinan
qué está implementado. Si dos propuestas creativas entran en conflicto, registrar
la diferencia y resolverla con el autor antes de producir el recurso afectado.

## Correspondencia con el selector

| ID estable | Nombre en el juego | Nombre narrativo | Campaña | Estado |
|---:|---|---|---|---|
| 1 | Linda | Linda | Queen of the Damned | Arco provisional |
| 2 | Chin Taimei | Roper | Undercover Cop | Correspondencia propuesta, por confirmar |
| 3 | Ninja Boss | Werewolf Ninja | Curse of the Red Moon | Correspondencia propuesta, por confirmar |
| 4 | Abobo | Abobo | Abobo in Love | Introducción y transiciones M1 → M2 y M2 → M3 integradas |
| 5 | Burnov | Burnov | The Mask of Truth | Arco y nueve títulos provisionales |
| 6 | Right Arm | Right Hand | The Perfect Fist | Correspondencia propuesta, por confirmar |

Los ID pertenecen al selector y se guardan en las partidas. Los nombres narrativos
pueden cambiar sin alterar esos ID. Confirmar especialmente las tres equivalencias
propuestas antes de asignar perfiles definitivos.

## Identidad de las campañas

- **Linda — Queen of the Damned.** Traición dentro de la organización. Recupera territorios y reclama el poder. Final provisional con Linda al mando.
- **Roper — Undercover Cop.** Un agente infiltrado pierde su identidad y sus pruebas. Busca exponer la corrupción. Final provisional con su desaparición.
- **Werewolf Ninja — Curse of the Red Moon.** Un superviviente lucha contra una transformación y un ritual. Final provisional con el pergamino destruido.
- **Abobo — Abobo in Love.** Confunde la bondad de Marian con amor. Quiere liberarla, recibe su rechazo y acepta su decisión. La hamburguesa y la flor sostienen los chistes visuales.
- **Burnov — The Mask of Truth.** Una máscara revela recuerdos de un futuro destruido. Descubre su responsabilidad y sacrifica su existencia. El origen del envío sigue abierto.
- **Right Hand — The Perfect Fist.** Busca superar al maestro y rechaza el poder sobrenatural. Final provisional con su viaje abierto.

El jefe puede expresar una amenaza distinta en cada relato. El universo común
es una posibilidad creativa. Las campañas pueden funcionar como alternativas
independientes.

## Abobo · decisiones para producción

La [sección 4 · Abobo in Love (The Power of Love)](ABOBO_IN_LOVE_EVOLUCION.md)
reúne la evolución visual de Marian y Abobo, desde los primeros bocetos
hasta el recuerdo de la ambulancia.

El [guion de Abobo in Love](ABOBO_IN_LOVE_GUION.md) reúne la introducción
aprobada, las transiciones de misión y una versión del desenlace para revisión.

La portada tiene concepto acordado y composición pendiente. La introducción
abre con la cartela nativa «IN 19XX…». Las seis escenas ilustradas se
mantienen en este orden

1. El secuestro.
2. El secreto y la hamburguesa que cae.
3. El recuerdo de Marian ayudando a Abobo.
4. La gran confusión entre amabilidad y amor.
5. La decisión de hablar con el jefe.
6. El almacén y la entrada a **Mission 1 - Love Hurts**.

La tabla distingue el estado de los títulos y textos del guion. La entrada a
la misión 3 ya tiene la transición ilustrada *Love Is in the Air*, con sus cuatro
textos aprobados para el montaje. La guía conserva también los borradores de
las misiones siguientes. [Montaje de la misión 3](../../assets/story/abobo-in-love/transitions/love-is-in-the-air/README.md#integración-en-el-juego).

| Misión | Título | Estado narrativo |
|---:|---|---|
| 1 | Love Hurts | Aprobada |
| 2 | Love Takes Flight | Aprobada |
| 3 | Love Is in the Air | Transición de cuatro cartelas integrada |
| 4 | Deep in Love | Borrador |
| 5 | A Flower for Marian | Borrador |
| 6 | Castle of Love | Borrador |
| 7 | Love Is Pain | Borrador |
| 8 | Love Triangle | Borrador, rival Billy sujeto a viabilidad |
| 9 | The Final Date | Borrador |

El desenlace de tres escenas tiene concepto aprobado y textos y montaje pendientes.
El epílogo de la hamburguesería tiene el remate de Linda aprobado como concepto.
Las variantes de texto, música, HUD y ataques especiales siguen siendo opcionales.
Además de la cartela nativa, el inventario reúne 20 piezas propias. Incluye la portada, seis
pantallas ilustradas de introducción, nueve tarjetas de misión, tres escenas
finales y un epílogo. El número puede cambiar.

## Contrato para adaptar las historias

Cada misión tendrá título, localización, objetivo, texto, imagen elegida y
acontecimiento que conduce a la siguiente. En la primera adaptación de Abobo,
las tarjetas de las misiones 2 a 9 sirven también como transición desde la
anterior. Evitar duplicarlas. Mantener el texto separado de la ilustración y
conservar las traducciones de referencia.

La ruta actual trabaja con nueve misiones y quince áreas internas. La primera
y la última misión conservan su posición en el sistema de rutas. Una misión
puede incluir varias áreas. Verificar la correspondencia antes de asignar una
tarjeta y conservar las transiciones de las áreas sin tarjeta propia.

El sistema H10 ofrece tarjetas superpuestas de texto, selección de secuencias
nativas intermedias y claves de versión guardadas. La introducción jugable de
Abobo incorpora seis ilustraciones con texto propio. Los demás perfiles mantienen
la apertura original. Las introducciones de los demás personajes y los desenlaces
propios requieren integración y pruebas por perfil. El selector de historias
externas sigue como propuesta. [Introducción de Abobo](../story-intro-research.md#introducción-de-abobo).

## Hitos de adaptación

1. **Inventario.** Capturar referencias locales de introducción, misiones y final.
   Registrar resolución efectiva, zonas de texto, paleta, evento, controles y
   procedencia. Comprobar la dificultad y las variantes de dos jugadores.
   El inventario estático existente ayuda a localizar pantallas y requiere
   completar la revisión visual.
2. **Diseño.** Medir una pantalla real y proponer formato y puntos de integración.
   Confirmar correspondencias de nombres y decisiones creativas pendientes.
3. **Prototipo.** Tras aprobación de implementación, probar una tarjeta con
   ilustración propia y texto separado. Comprobar CRT, controles, pausa, carga,
   continuación y conservación de la campaña original.
4. **Producción.** Tras aprobar el prototipo, ampliar a la introducción de Abobo,
   las tarjetas de misión, el desenlace y el epílogo con la dirección gráfica
   común. Revisar los borradores
   antes de producir sus ilustraciones.
5. **Otras campañas.** Aplicar la dirección gráfica común y el formato validado
   a las otras cinco historias.
   Registrar los criterios de aceptación y la evidencia por campaña.

## Conservación y revisión

No modificar la ROM ni distribuir recursos del juego sin autorización adecuada.
Conservar atribución y procedencia de las ilustraciones nuevas. Las capturas
originales de investigación permanecen locales. Cada versión publicada de una
historia debe conservar su clave y definición para las partidas existentes.

Huellas de los archivos recibidos originalmente

- Biblia Word, SHA-256 `3dbd830fb54ecfd3f7e6de12e5e4e5d0824318558c81d0e3039a7e32c2e734a1`.
- Continuidad de Abobo, SHA-256 `2b0bd1a3f093f6e51efa2424be309ce709a2298ca0964d24d0978bb2caec43de`.
