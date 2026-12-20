# Investigación · pantallas de introducción e historias

## Resultado

El sistema H10 añade tarjetas de texto superpuestas y permite elegir secuencias
nativas por área intermedia. El perfil de Abobo combina la apertura nativa con
seis ilustraciones propias. Las listas arbitrarias de pantallas y el epílogo
quedan pendientes de implementación general mediante
`Dd2StoryRoute`. Los demás perfiles mantienen el prólogo original.

## Introducción de Abobo

Al iniciar una partida de la misión 1 con Abobo en P1, su perfil guarda la
versión 74. El primer tramo conserva la duración y el fotograma de la pantalla
nativa 3D. El compositor sustituye las dos líneas inferiores por
«BILLY AND JIMMY LEE...» y «THE DOUBLE DRAGONS !», muestreando el violeta
de la cartela en cada fotograma para acompañar el fundido.
Los seis tramos siguientes cargan el banco de caracteres de esa misma
cartela y muestran ilustraciones propias con los textos del guion. El último
muestra el almacén con cuatro líneas centradas y el rótulo «MISION 1 - LOVE HURTS»
al pie antes de entrar en el área 0. La línea más larga usa espaciado compacto
para conservar los glifos completos dentro del margen de pantalla. En el perfil de Abobo, ocupa el sexto tramo ilustrado
que correspondía a la pantalla nativa 4A.

La secuencia usa lecturas acotadas a los bytes originales del banco fijo USA
Rev 1 y las retira al acabar el prólogo. El juego conserva la música, el
temporizador, el avance con A/B y el salto con Start. El compositor obtiene
cada letra del banco CHR cargado. Aplica el color nativo hexadecimal 22 y el interlineado
de 16 píxeles. Las imágenes PNG de campaña se incorporan al ejecutable en la
compilación. El guardado conserva el perfil y el índice nativo, y la
restauración vuelve a aplicar la presentación de esa versión.

[Guion y arte de Abobo](Personajes%20Especiales/ABOBO_IN_LOVE_GUION.md#introducción).

## Qué se comprobó

Se leyó la ROM local USA Rev 1 verificada por SHA-256 y se contrastó el flujo
con el desensamblado público. La herramienta de consulta verifica la huella
antes de leer metadatos. No modifica ni exporta imágenes de la ROM.

En el banco fijo, `$FABB` consulta las cantidades por área, `$FB06`
selecciona el puntero de la secuencia y `$CD20` dibuja una pantalla estática.
El flujo distingue el prólogo mediante el bit `$02` de `$0035`. Las tablas
locales del prólogo empiezan en `$FBA7` (pantallas) y `$FBB1` (tiempos).
`$FF` en la tabla de pantallas termina la secuencia. Son direcciones de CPU
de la revisión local. El desensamblado público usa otras posiciones en parte
del código y los datos. Los puntos del MOD también verifican la posición PRG.

| Orden | Pantalla hexadecimal | Tiempo nativo en unidades | Paleta de fondo |
|---:|---|---:|---|
| 1 | 3D | 255 | 29 |
| 2 | 3E | 120 | 29 |
| 3 | 3F | 160 | 29 |
| 4 | 40 | 120 | 29 |
| 5 | 4B | 40 | 2B |
| 6 | 4C | 20 | 2B |
| 7 | 4D | 20 | 2A |
| 8 | 49 | 40 | 27 |
| 9 | 4A | 160 | 25 |

El bucle nativo cuenta unidades separadas por tres interrupciones de vídeo.
El tiempo visible depende de la entrada y de las transiciones de dibujo.
A/B avanzan una pantalla y Start permite salir del prólogo. Estas entradas se
deducen del flujo estático. Queda pendiente medir los tiempos reales y
etiquetar visualmente el contenido de cada pantalla en una captura controlada.

Las escenas de misión usan tablas diferentes en `$FBC6` y `$FBD6`.
Las áreas internas 0–14 contienen respectivamente 1, 1, 2, 1, 0, 1, 1, 2,
0, 0, 0, 0, 1, 2 y 2 pantallas. La pantalla 4A se comparte entre el final
del prólogo y la primera área. La escena final 46 tiene una variante según las
vidas de P1 y P2. Conviene conservar esa selección al reutilizarla.

## Cómo se construye una pantalla nativa

El identificador selecciona un descriptor de 10 bytes en la tabla fija
`$C9D8`. Los primeros dos bytes indican el origen del contenido comprimido,
el byte 4 selecciona la paleta y los bytes 5–8 seleccionan cuatro bancos CHR
de fondo. El byte 9 participa en la selección gráfica auxiliar. La rutina
`$CD20` desactiva temporalmente el dibujo, descomprime los datos de pantalla
y configura los bancos. El descriptor por sí solo no contiene una imagen.

En NES el fondo usa mosaicos y atributos, las formas gráficas proceden de
CHR y la paleta determina los colores. Las escrituras de vídeo y los cambios
de banco tienen restricciones temporales. Una imagen nueva de pantalla
completa exige definir mosaicos, mapa de atributos, paleta y almacenamiento
de datos, además de integrar la carga. La presentación del anfitrión puede
dibujar imágenes propias sin alterar la ROM, con un contrato separado de
guardado y reproducción.

## Opciones

| Objetivo | Solución | Estado y límites |
|---|---|---|
| Añadir texto sobre escenas existentes | Tarjetas H10 | Implementado. Título y hasta tres líneas, 26 caracteres por línea, 1–240 fotogramas. Select oculta la tarjeta. |
| Sustituir u omitir una escena intermedia | `Dd2StoryRoute.scenes` | Implementado por área. Reutiliza secuencias nativas completas. |
| Cambiar el orden de misiones | `Dd2StoryRoute.missions` | Implementado para misiones intermedias, con sus áreas agrupadas. |
| Reordenar o sustituir pantallas individuales del prólogo | Secuencia explícita de presentación | Diseño propuesto. Hoy el prólogo sigue la tabla nativa. |
| Añadir ilustraciones y nuevas pantallas | Presentación propia del anfitrión | Diseño propuesto. Requiere prototipo, recursos autorizados y pruebas de guardado y entrada. |
| Crear pantallas nuevas dentro de la máquina NES | Nuevos datos y rutina de carga | Mayor coste. Requiere estudiar espacio PRG/CHR, bancos, compresión y tiempos. No está implementado. |

## Diseño recomendado para el siguiente hito

Crear una lista de escenas por perfil de historia. Cada escena tendría un
identificador estable, tipo, duración, regla de avance y recurso opcional.
Los tipos iniciales serían pantalla nativa, ilustración propia y tarjeta de
texto. Permitir omitir o repetir una pantalla mediante entradas de la lista.
Separar la introducción, las transiciones y el epílogo. Mantener la ruta nativa
cuando el perfil no defina una lista o la versión guardada no esté disponible.

El renderizador de presentación existente `src/dd2_story_card.c` demuestra
una superposición de texto. Para pantalla completa se propone un componente
del anfitrión que dibuje en el mismo espacio de presentación y conserve
la relación de aspecto. No se debe confundir la superposición actual con
una pantalla nativa nueva. Antes de implementar, localizar un punto seguro
para suspender y reanudar el juego sin avanzar áreas, perder entradas ni
alterar el audio. Definir qué se pausa y qué ocurre al cerrar la ventana.

### Características posibles

- Ilustración pixel art a pantalla completa, encuadre y paleta definidos por
  el autor. Usar escalado entero cuando quepa y bandas cuando sea necesario.
- Texto, título, diálogos y créditos con saltos de línea y caracteres
  españoles. Probar legibilidad y márgenes a distintas escalas.
- Duración por escena, avance manual, omisión individual y salto del prólogo.
- Transiciones por corte o fundido. Animación por fotogramas y sonido quedan
  sujetos a un prototipo con límites de memoria y sincronización.
- Recursos separados por versión, con atribución y licencia. Una ilustración
  puede conservar el estilo NES aunque se presente desde el anfitrión.

### Ejemplo narrativo propuesto

Una historia de Linda podría mostrar un mapa original, una conversación y
una pantalla de objetivo antes de la primera misión. Una historia de Abobo
podría empezar con una ilustración distinta y continuar con la escena
nativa de la misión. Son ejemplos de diseño aún sin implementar.

## Contrato y recuperación propuestos

Guardar la clave de versión, sección, índice de escena y tiempo restante.
Reservar memoria solo tras auditar los usos existentes. Actualmente
`$0444` guarda la clave y `$0445` el temporizador de tarjetas. Las partidas
anteriores deben seguir cargando con la historia común. Conservar versiones
publicadas para que sus partidas mantengan la secuencia. En cooperativo,
P1 determina la historia según la regla actual. El menú y la pausa deben
funcionar sin consumir tiempo de escena. Validar recursos antes de iniciar
y recurrir a la secuencia nativa si faltan o están dañados.

## Plan de verificación

1. Inventariar y capturar el prólogo original, incluyendo A, B, Start y
   espera sin entrada. Comparar orden, duración y salida con la referencia.
2. Prototipar una lista con una pantalla nativa, una ilustración original y
   una tarjeta. Verificar sustitución, repetición, omisión y final de lista.
3. Probar pausa, cierre, recarga a mitad de escena, Continuar, reinicio,
   mandos de ambos jugadores y recursos ausentes.
4. Verificar que la historia común y los recorridos de misión no cambian.
   Comprobar imágenes, audio, escalado y que las entradas no ataquen al
   reanudar el juego. Registrar resultados y capturas locales.

## Reproducir el inventario

Desde la raíz, con la ROM local autorizada:

```powershell
python -B tools/inspect_story_intro.py --rom dd2.nes
```

El resultado incluye pantallas, tiempos, paletas, bancos de fondo y listas
por área. La herramienta rechaza otras revisiones. Esta comprobación es
estática y no sustituye las pruebas visuales o de ejecución.

### Ficha de una pantalla propuesta

| Propiedad | Propuesta inicial |
|---|---|
| Imagen | Pixel art original en lienzo de 256 × 240 píxeles, con margen seguro para texto y recorte. |
| Color | Paleta por escena. Para imitar NES, limitar colores por zona y comprobar la imagen a escala 1:1. El modo anfitrión puede admitir más colores si se acuerda. |
| Composición | Fondo, personajes, título, diálogo y objetivo en capas independientes. |
| Tiempo | Duración en fotogramas, avance manual opcional y salto de toda la introducción. |
| Movimiento | Imágenes estáticas primero. Animación de pocos fotogramas y fundidos sujetos a pruebas. |
| Audio | Música nativa como primera opción. Música nueva o efectos propios requieren revisar reproducción, licencia y sincronización. |
| Idioma | Texto por idioma, límites de línea y acentos comprobados. |

El tamaño propuesto corresponde a la imagen NES completa. La presentación
puede recortar bordes o escalarla. En una implementación nativa hay que
respetar bancos CHR, atributos y límites de sprites de la consola. En la
presentación del anfitrión las restricciones visuales serían decisiones de
diseño y se deberán comprobar con los filtros CRT activos.


## Fuentes

- [Desensamblado del banco fijo](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/main/Double%20Dragon%20II/bank_FF.asm), especialmente el despachador de escenas y el dibujado estático.
- [Referencia de la PPU](https://www.nesdev.org/wiki/PPU_programmer_reference).
- [Memoria gráfica y bancos CHR](https://www.nesdev.org/wiki/CHR-ROM_vs_CHR-RAM).
- [Sistema actual de historias](story-routes.md) y [arquitectura](architecture.md).
