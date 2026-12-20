# Dirección gráfica de Six Paths of Revenge

El retrato de Marian en *El secuestro*, aprobado por Andrés, es la referencia visual común para las seis campañas de **Linda, Chin Taimei, Ninja Boss, Abobo, Burnov y Right Arm**. Se aplica a portadas de campaña, ilustraciones de introducción, transiciones de misión, desenlaces y epílogos. La [guía narrativa](README.md#correspondencia-con-el-selector) recoge los nombres y los arcos de cada historia.

[Ilustración aprobada](../../assets/story/abobo-in-love/intro/01-el-secuestro-direccion-v2.png) · [Prueba en el marco NES](../../assets/story/abobo-in-love/intro/01-el-secuestro-v2-nes-256x240.png) · [Ficha técnica de la muestra](ABOBO_IN_LOVE_DIRECCION_GRAFICA.md).

## Dibujo, luz y trama

- Encuadrar una acción legible. Construir primero la silueta y los planos del rostro, las manos o el objeto que cuenta la escena. Mantener proporciones humanas y elegir una fuente dominante de luz.
- Modelar la luz con grupos de píxeles cuadrados y bordes escalonados. Alternar dos colores a escala de un píxel en bandas que sigan el volumen. Mantener áreas de color continuo en el centro de cada plano. Reservar el negro para sombras profundas y para las zonas que se pierden en el fondo.
- Ajustar el color al personaje, al material y a la luz de la escena. En Marian, el ámbar y la crema modelan las zonas iluminadas y el rojo tostado y el negro marcan la sombra bajo la mandíbula. Trasladar el método de sombreado a la anatomía, al vestuario y a la paleta que correspondan a cada protagonista. Concentrar la trama de tela y metal en pliegues, reflejos y bordes.
- Comprobar el diseño del personaje con sus referencias aprobadas. Registrar los rasgos y colores que lo identifican cuando se dibuje por primera vez para su campaña.

## Marco y revisión

El formato de producción validado usa un área ilustrada de **156 × 112** dentro de **256 × 240**. El texto se dibuja por separado. El detalle del encuadre, las pruebas de reducción y la captura en el juego está en la [guía de ilustraciones de introducción](GUIA_ILUSTRACIONES_INTRO.md).

1. Usar el marco y los márgenes del compositor que presenta la escena. En la introducción de Abobo, el arte empieza en la columna 50 y la fila 40. Comprobar el recorte aplicado por la configuración de pantalla.
2. Revisar a tamaño real y a escala entera con vecino más cercano. Comprobar que el gesto y la acción se leen a 1× y que la trama sigue la anatomía y los materiales en la revisión ampliada.
3. En una conversión para la PPU, comprobar las subpaletas de fondo y el presupuesto de patrones de la pantalla. El compositor de PC emplea PNG con una paleta por escena. [Paletas de la PPU](https://www.nesdev.org/wiki/PPU_palettes) · [Referencia para programadores](https://www.nesdev.org/wiki/PPU_programmer_reference).
4. Guardar una prueba con el texto de la escena y registrar su aprobación visual. Una vez integrada, revisar el encuadre y la legibilidad con el CRT del port.
