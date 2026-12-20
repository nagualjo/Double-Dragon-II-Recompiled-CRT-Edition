# Guía para crear ilustraciones de introducción

Flujo reutilizable para las campañas de *Six Paths of Revenge*, probado con las seis ilustraciones de *Abobo in Love*. La [dirección gráfica común](DIRECCION_GRAFICA_CAMPANAS.md) fija el estilo. El [guion de Abobo](ABOBO_IN_LOVE_GUION.md#introducción) muestra cómo se documentan los originales, los redibujos y sus versiones jugables.

## 1. Preparar la escena

- Escribir en una frase qué pasa y qué emoción debe leerse. Elegir de uno a tres detalles visuales que cuenten la acción, como los dedos sobre una tirita o el pan separado de la carne.
- Reunir el original aprobado, las referencias de personaje y una captura anterior si se está corrigiendo una escena. Identificar qué aporta cada referencia. El original guía composición y narrativa. Una escena aprobada del mismo personaje sirve para igualar rostro, vestuario o luz.
- Registrar el número narrativo, el archivo y el texto correspondiente. En Abobo, la pantalla 1 es la apertura de texto y la pantalla 2 es la primera ilustración, cuyo nombre de archivo empieza por `01-`.

## 2. Dibujar para el tamaño del juego

| Parámetro | Formato validado en la introducción de Abobo |
|---|---|
| PNG que carga el juego | 256 × 240 píxeles |
| Área de ilustración | 156 × 112 píxeles, desde `x=50`, `y=40`. Relación 39:28 |
| Texto | El compositor dibuja los glifos por separado. La primera línea empieza en `y=156`, con 16 píxeles de interlineado |
| Revisión | Captura nativa a 1×, ampliación entera para inspeccionar los píxeles y revisión del recorte y el CRT durante la validación visual |

- Dar prioridad a los ojos, las cejas, la boca y al gesto de las manos. Usar grupos de píxeles de forma clara y dejar separación entre el rostro y los detalles de fondo.
- Distinguir los objetos por su silueta y contraste. En *La noticia*, el fondo oscuro separa las manos y los ingredientes de la hamburguesa. En *El recuerdo*, el parche claro separa la cruz roja de la manga y el contorno de la tirita la distingue de la frente.
- Concentrar el tramado alterno de un píxel en franjas que sigan mejillas, hombros, pliegues o metal. Dejar planos continuos dentro de esas franjas y bordes escalonados. Una expresión que se pierde al reducir necesita formas más sencillas o más espacio en el encuadre.
- Usar una paleta corta compartida por la escena. En Abobo funcionaron entre nueve y once colores en los redibujos. Adaptar la elección a cada acción, como verde para la lechuga o azul para la baliza de la ambulancia.
- Aplicar a cada material sus tonos a lo largo de toda la figura. Los cambios de subpaleta por bloque provocaron parches rectangulares en el abdomen de Abobo y en los guardias del almacén. Volver al original ayuda a localizar dónde se perdió la continuidad. El compositor de PC carga el PNG. El presupuesto de subpaletas y patrones corresponde a una eventual versión para la PPU.

### Instrucción reutilizable para ImageGen

> Redibuja la referencia aprobada como una ilustración horizontal 39:28. Conserva [personajes, lugar y acción]. Usa [segunda referencia] para la continuidad de [rostro, vestuario o luz]. Diseña para 156 × 112 píxeles, con contornos escalonados, planos de color y tramado selectivo de un píxel. Asegúrate de que [emoción] se lea en [ojos, cejas y boca] y de que [gesto y objeto] tengan siluetas distinguibles. Deja el texto fuera de la ilustración.

## 3. Reducir y guardar el material

Comparar a 1× el vecino más próximo y el promediado de área con la misma paleta. En los redibujos de Abobo se eligió el vecino más próximo porque conservaba los trazos finos de los ojos, los dedos y el tramado. Elegir de nuevo si en otra escena el muestreo rompe un detalle importante. La ampliación con píxeles cuadrados ayuda a identificar el motivo. La decisión se toma mirando el tamaño real.

Conservar el original aprobado y el redibujo a su resolución de origen. Guardar aparte el PNG jugable con el sufijo `-nes-256x240.png`. Registrar la referencia, la paleta y la decisión de reducción en la ficha de la escena.

El siguiente ejemplo reproduce la reducción de *El secuestro* desde PowerShell, en la raíz del proyecto. Escribe la salida en una carpeta de prueba.

```powershell
$muestra = "build-abobo-art/reduccion-secuestro"
New-Item -ItemType Directory -Path $muestra -Force | Out-Null
$arte = "assets/story/abobo-in-love/intro/01-el-secuestro-redibujo.png"
$paleta = "$muestra/paleta.png"
magick xc:'#000000' xc:'#3C206C' xc:'#54358C' xc:'#920D39' xc:'#AF4021' xc:'#F39611' xc:'#FFCD9E' xc:'#FFD66B' xc:'#FFF0B9' +append $paleta

magick $arte -sample "156x112!" +dither -remap $paleta "$muestra/muestreo.png"
magick $arte -filter Box -resize "156x112!" +dither -remap $paleta "$muestra/area.png"
magick -size 256x240 xc:black "$muestra/muestreo.png" -geometry +50+40 -compose Over -composite -type Palette "$muestra/cartela.png"
```

En estos comandos, `+dither` desactiva el tramado automático de ImageMagick. El patrón que se ve en la imagen procede del dibujo.

## 4. Integrar y verificar

1. Para reemplazar arte de Abobo, enlazar el PNG nuevo en `_dd2_intro_scenes` y conservar su posición en la secuencia. Verificar el texto en la tabla de paneles cuando el guion cambie. El compositor actual está conectado a la introducción de Abobo. Para otro perfil, comprobar el punto de integración antes de montar su secuencia. [Compilación de las ilustraciones](../../CMakeLists.txt) · [Compositor de introducción](../../src/dd2_story_intro.c) · [Estado de las rutas](../story-intro-research.md).
2. Compilar y capturar con `tools/test_abobo_intro.py`. El argumento `--evidence` usa una carpeta nueva y guarda los fotogramas a 1×. La prueba también comprueba el avance con A/B, el salto con Start, la carga, el tiempo automático y la entrada a la primera misión. Para otras campañas, adaptar la prueba a su perfil y a sus transiciones reales. [Prueba de la introducción](../../tools/test_abobo_intro.py).
3. Revisar el fotograma a tamaño real. Confirmar que expresión, gesto y objetos se identifican, que el texto y título están en su lugar y que el recorte no invade arte ni glifos. Comparar los píxeles del área ilustrada con el PNG y, cuando solo se reemplace una escena, comparar el texto y las demás pantallas con la referencia anterior.
4. Si falla una comprobación, localizar primero si el defecto está en el dibujo, la reducción, el color o el compositor. Corregir la etapa correspondiente y repetir la comprobación y las que pueda afectar. Registrar en `PROGRESS.md` el recurso, la captura, el resultado y cualquier revisión visual pendiente.

```powershell
cmake --build "build-abobo-intro" --config Release --target dd2recomp
python -B tools/test_abobo_intro.py "build-abobo-intro/Release/Double Dragon II CRT.exe" --evidence "build-abobo-intro/verification-nueva-cartela"
```

## Ejemplos de referencia

- **Expresión y agarre.** Ojos, boca y dedos de Marian sobre el marco violeta. [El secuestro](../../assets/story/abobo-in-love/intro/01-el-secuestro-redibujo-nes-256x240.png).
- **Acción con un objeto.** Abobo sobresaltado y los ingredientes de la hamburguesa contra el fondo oscuro. [La noticia](../../assets/story/abobo-in-love/intro/02-la-noticia-redibujo-nes-256x240.png).
- **Contacto entre personajes.** La mano de Marian, la tirita, el parche de la manga y la ambulancia. [El recuerdo](../../assets/story/abobo-in-love/intro/03-el-recuerdo-redibujo-nes-256x240.png).
- **Fantasía en segundo plano.** Las miradas quedan en primer plano y la casa y las campanas quedan separadas del cabello. [La confusión](../../assets/story/abobo-in-love/intro/04-la-confusion-redibujo-nes-256x240.png).
- **Sombras de piel y continuidad de paleta.** Sombras que siguen el abdomen y los hombros, y rasgos de los personajes secundarios con contornos limpios. [La decisión](../../assets/story/abobo-in-love/intro/05-la-decision-redibujo-nes-256x240.png) · [El almacén](../../assets/story/abobo-in-love/intro/07-la-puerta-redibujo-nes-256x240.png).
