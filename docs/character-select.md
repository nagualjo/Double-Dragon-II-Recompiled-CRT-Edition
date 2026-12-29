# Selector de personajes para DD2

[Índice de hitos](hitos/README.md) · [Release notes in English](../packaging/RELEASE_NOTES_v2.4.md) · [English player guide](../README.md#character-select)

![Los seis personajes con las paletas originales](../assets/images/character-select.png)

## Cómo jugar

En **Esc → Mods → Character select**, abre **Player 1 character** o **Player 2
character** antes de confirmar la partida. Enter guarda la elección y Esc cancela
la lista. El segundo puesto se usa en partidas de dos jugadores y puede repetir
personaje. En v2.4 el selector arrancaba activo con Billy y Jimmy. El manifiesto
actual de desarrollo elige Abobo para P1 y Jimmy para P2. Widescreen Preview 1
lleva un perfil propio que empieza con Billy y el selector apagado. Si el selector
está activo, la dificultad inicial es extrema. [Manifiesto de v2.4](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/blob/v2.4/mods/packages/dd2.characters/1.0.0/manifest.toml) · [Manifiesto actual](../mods/packages/dd2.characters/1.0.0/manifest.toml) · [Perfil de Preview 1](../packaging/RELEASE_NOTES_WIDESCREEN_PREVIEW_1.md#español).

Con **Fixed attack buttons**, A ejecuta el primer ataque y B el segundo. Sin esa
opción se mantienen los botones direccionales del juego. Pulsa Arriba con un
único ataque para el especial. A+B salta. El juego conserva las reglas del modo
elegido para golpear al compañero, incluido el daño en 2P B.

| ID y personaje | Objeto / banco CHR / conjunto de paleta | Primer ataque y estado | Segundo ataque y estado | Especial y estado |
| --- | --- | --- | --- | --- |
| 1 · Linda | `$04 / $44 / $02` | Puño `$2D` | Patada `$31` | Codazo `$3C` |
| 2 · Chin Taimei | `$09 / $4C / $07` | Golpe con arma `$3E` | Patada baja `$34` | Voltereta con cambio de línea `$48` |
| 3 · Ninja Boss | `$0F / $56 / $0D` | Puño `$2D` | Patada `$31` | Arriba + A · Estrella horizontal `$4D`. Arriba + B · Salto alto con estrella `$0C`. |
| 4 · Abobo | `$06 / $46 / $04` | Puño `$2D` | Patada en avance `$47` | Puño fuerte `$3D` |
| 5 · Burnov | `$07 / $50 / $05` | Puño `$2D` | Puño fuerte `$3D` | Embestida `$47` |
| 6 · Right Arm | `$0A / $54 / $08` | Puño `$2D` | Segundo golpe `$32` | Embestida `$47` |

Los identificadores de objeto, los bancos CHR y los conjuntos de paleta corresponden
al cartucho. Los ataques de cada perfil son la asignación del mod al control
humano. La prueba común pulsó A, B y Arriba+A desde posiciones preparadas y comprobó
el estado, el daño y la recuperación. La ruta compartida corresponde a P1. Un personaje
especial en cualquier puesto abre las nueve misiones, incluso al bajar la
dificultad. En la entrega v2.4, los seis compartían la historia original. La
campaña de Abobo se añadió después. [Tabla del plugin](../mods/characters.c) · [Prueba de ataques](../tools/test_characters.py) · [Story Routes](story-routes.md).

El Ninja corre agachado al mantener una dirección. Su velocidad en suelo es
la del Ninja enemigo y duplica la de Billy y Jimmy. Consulta la
[medición y las pruebas](combat-visual-audit.md#ninja--velocidad-de-carrera).
Con **Arriba + A**, el Ninja desarmado lanza una estrella recta por su carril.
Con **Arriba + B**, salta hacia atrás y lanza una estrella descendente desde
el aire. Los botones mantienen esta asignación al girar, con cualquiera de
los dos esquemas de ataque. Cada estrella usa una de las dos ranuras que el
juego comparte con las armas. [Auditoría de los dos lanzamientos](combat-visual-audit.md#ninja--lanzamiento-de-estrella).

## Integración

### Identidad de jugador, controles y origen de las tablas

La primera prueba usó a Linda. El experimento con la elección en `$07F4`
perdía el valor durante la inicialización del sonido. Cambiar el identificador
del objeto humano también habría cambiado las ramas de IA, daño y armas que
usan ese dato. El diseño final conserva a Billy y Jimmy como objetos de
control en `$BF/$C0` y usa un perfil separado para decidir qué animación y
qué contacto corresponden al luchador seleccionado. [Investigación H0 y decisiones](character-select-research.md#decisiones-comprobadas).

| Punto | Qué resuelve | Referencia |
| --- | --- | --- |
| `$F47C` en el banco fijo | Al salir de la selección, captura P1 y P2 para una partida nueva. Ocurre antes de `$ED7C`, donde el selector de niveles puede activar el bit `$40`. Un Continue real conserva los perfiles de la partida anterior. | [Salida de la selección nativa](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_FF.asm#L8779-L8795) · [Enganche del selector de niveles](level-select.md#por-qué-el-enganche-está-en-ed7c) |
| `$84AF` en el banco 06 | En la escritura del estado, el mod sustituye solo el puño `$2D` y la patada `$33` de un actor especial. El juego ya ha resuelto las acciones contextuales. Las dos asignaciones de botones llegan a este punto, y Arriba selecciona el especial del perfil. | [Escritura de estado nativa](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_06.asm#L906-L936) · [Ataques fijos](fixed-controls.md#botones-de-ataque-fijos-para-dd2) |
| `$B3FA` en el banco 02 | Para los ataques adaptados, selecciona la zona de contacto usando la pose y el objeto del perfil. La tabla de punteros está en `$B4D2`. Otros enganches separan la animación del golpe fuerte y el resultado de derribo. | [Tabla de zonas de impacto](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_02.asm#L9285) · [Firmas](../game.toml) |
| `$9430` en el banco 06 y `$E360` en el banco fijo | El primer índice asigna a cada objeto su conjunto de paleta. Los punteros del segundo localizan los 16 valores organizados en cuatro grupos. El código usa los desplazamientos PRG `0x19430` y `0x1E360`. Los seis índices de conjunto y sus punteros coinciden con la ROM local USA Rev 1. | [Índices de conjunto](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_06.asm#L3689-L3707) · [Punteros de paleta](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_FF.asm#L6207-L6230) |

La correspondencia visual de Abobo se verificó frente a Bolo `$06`, con banco
CHR `$46` y conjunto `$04`, tal como aparece en la misión 3. Durante la marcha
los pies usan el grupo 3 y la suela de la pierna elevada usa el grupo 1 en la
pose `$15`. Esa diferencia se perdería si todo el cuerpo compartiera un solo
grupo de colores. Los gráficos se leen del cartucho local y el atributo de
cada pieza conserva su paleta. [Comparación con el enemigo original](character-select-research.md#decisiones-comprobadas).

### Qué se guarda y cómo se recupera

| RAM | Contenido |
| --- | --- |
| `$0436–$0439` | Firma `D2 2D` y los dos identificadores activos. Los estados sin firma se resuelven como Billy y Jimmy. |
| `$043A–$0441` | Intervalos OAM de cada jugador, separados entre la lista en construcción y la última visible. |
| `$0442–$0443` | Identidad e inicio del actor que se estaba dibujando al guardar. |

La OAM contiene las piezas que se transfieren a la PPU. Un solapamiento de los
dos jugadores hace ambiguo asignar esas piezas por coordenadas de pantalla.
El mod sigue cada intervalo durante el dibujo, la inversión de orden y la
transferencia DMA. En H6, una interrupción de vídeo podía publicar una lista
a medio construir. H7 repite la última lista completa cuando esto ocurre y
reanuda el trabajo anterior al salir de la interrupción. Al cargar se reconstruyen
tanto la lista visible como la pieza del actor en curso. [Arquitectura de OAM y guardado](architecture.md#selector-de-personajes) · [Diagnóstico de H7](../PROGRESS.md#hito-h7--paletas-por-movimiento-y-estabilidad-en-2p--19-de-diciembre-de-2026).

| Caso de selección o persistencia | Qué se observó en la prueba registrada |
| --- | --- |
| Dos puestos y ajustes independientes | Seis combinaciones de perfiles, ataque de P2 y listados OAM disjuntos. El menú verifica cancelación y confirmación de cada elección. |
| Cargar tras cambiar las preferencias | Se guarda la pareja, se invierten las elecciones de menú y se carga el estado. Los dos identificadores activos siguen siendo los del guardado. |
| Continue frente a partida nueva | Tras Game Over en la misión 6 con Abobo, se seleccionan Burnov y misión 8. Continue recupera Abobo en la misión 6. Iniciar de nuevo aplica Burnov y el área de la misión 8. |
| Valor inválido y partida individual | El valor `42` de P1 se resuelve como Billy. Una selección especial en la preferencia de P2 se ignora al empezar en 1P. |

[Prueba de selección, combate y guardado](../tools/test_characters.py) · [Prueba de menú](../tools/test_character_menu.py) · [Entrega Windows v2.4](../PROGRESS.md#windows-v24--selector-de-personajes--19-de-diciembre-de-2026).

## H8 · armas, agarres y partidas en pareja

Los seis luchadores pueden recoger y usar cuchillo, granada, cadena,
granada incendiaria, bastón y bumerán. Acércate al arma en el suelo
y pulsa un botón de ataque. Para agarrar a un rival compatible, camina
hacia él cuando esté aturdido. Durante el agarre prueba un rodillazo,
una proyección, una patada ascendente o un codazo.

El rival y el arma conservan las piezas, los colores y las coordenadas
que usa el juego original. La postura del luchador se adapta con dibujos
de su propio repertorio. Las proporciones varían entre personajes y la
mano puede quedar separada del objeto o del rival en algunas poses.
No se han retocado los sprites ni la detección de golpes.

### Qué se ha comprobado

- **240 secuencias de combate.** Seis personajes por dos puestos, dos
  orientaciones y diez acciones. La prueba coloca un arma o un rival
  aturdido y ejecuta la acción con el mando. Comprueba el inventario,
  el lanzamiento o la conservación del arma, el daño y la liberación del
  rival, la recuperación y la separación de las piezas de los dos jugadores.
- **24 recargas durante la acción.** Se guarda una vez con la cadena
  y otra durante un agarre por personaje y puesto. Se comparan los 110
  fotogramas siguientes con la partida sin interrumpir.
- **768 comparaciones de la segunda figura.** Se aísla la contribución
  de una referencia activa comparándola con la misma pose sin referencia.
  Se contrasta con Billy o Jimmy en los dos sentidos. Incluye cinco
  variantes gráficas del rival y el instante en que el bumerán deja la mano.
- **456 comparaciones del luchador.** Se prueban 19 combinaciones de
  estado y pose adicionales por personaje en ambos puestos y sentidos.
  Se comparan las piezas, sus atributos y el PNG del cuerpo aislado con
  la pose correspondiente del enemigo original.
- **Seis recorridos de progresión.** Linda y Chin, Chin y Ninja, Ninja y
  Abobo, Abobo y Burnov, Burnov y Right Arm, Right Arm y Linda. Cada uno
  ocupa ambos puestos a lo largo del conjunto. Se cubren los modos 2P A
  y 2P B y las tres dificultades. La prueba activa el cierre de cada área
  y mantiene las vidas durante los peligros. El juego decide el destino,
  carga el escenario y ejecuta las escenas. Se comprueban las 15 áreas,
  los créditos, la pantalla final y la vuelta al título con Start.

Queda pendiente completar campañas con controles normales, sin adelantar
el cierre de áreas ni mantener las vidas. Conviene revisar especialmente
las plataformas, puertas y agarres junto a los bordes de pantalla.

## H7 · verificación de animaciones y paletas

La referencia es el enemigo que genera el juego en las misiones 1, 3 u 8
de NES USA Rev 1. Se conservan los tonos de piel, la ropa y el calzado
de cada pieza. Para Abobo se comprueban también los grupos de la bota al
caminar y de la suela elevada. La prueba H6 de 21 poses sigue disponible.

| Personaje | Entradas con dibujo | Pares de estado y pose observados | Comparaciones con el enemigo |
|---|---:|---:|---:|
| Linda | 26 | 62 | 352 |
| Chin Taimei | 19 | 65 | 336 |
| Ninja Boss | 31 | 62 | 372 |
| Abobo (Bolo $06) | 25 | 62 | 348 |
| Burnov | 17 | 62 | 316 |
| Right Arm | 35 | 60 | 380 |
| **Total** | **153** | **373** | **2.104** |

1. **Tablas del cartucho.** De 162 entradas, 153 contienen un puntero
   válido. Algunas comparten dibujo. Hay 127 punteros distintos sumados
   por personaje. Se fuerzan incluso imágenes exclusivas de la IA en una
   escena estable con suavizado activado. Los nueve huecos se validan
   por separado. En hexadecimal son Linda `14`, Chin `0C`, Ninja
   `12/13/15/19` y Right Arm `1E/1F/20`.
2. **Controles.** En 2P B se preparan posiciones y se usan ambos mandos en
   las dos direcciones. Se registran reposo, marcha, cambios de línea,
   ataques desde parado y en movimiento, especial, saltos, ataques aéreos,
   golpes recibidos, caída y recuperación. En 32.328 observaciones de
   jugador por fotograma se contrasta el cuerpo completo con las piezas
   nativas, descontando únicamente la posición en pantalla y el orden
   de la lista. Un mismo fotograma puede aportar dos observaciones.
3. **Imagen.** Las 373 combinaciones de estado y pose observadas se recrean
   sin suavizado. Tanto estas como las 153 entradas de tabla se comparan en
   P1 y P2 mirando a ambos lados. El enemigo y el jugador ocupan la misma
   posición por turnos. Se exige igualdad de las piezas OAM en orden, incluidos
   atributos, volteo y coordenadas, y del PNG completo a escala 1. Se cambia
   el banco y la paleta global del rival al dibujar al jugador. Doce controles
   negativos cambian solo la paleta del enemigo y comprueban que el PNG
   cambia aunque las piezas sigan iguales.
4. **Guardado y carga.** Se reanuda en mitad de la preparación de la lista
   de sprites, dentro de Abobo y después de los jugadores con Chin. Los 52
   fotogramas posteriores coinciden con la ejecución continua en RAM, OAM
   y paleta de sprites. Los perfiles y capturas se crean en carpetas temporales.

### Poses sin correspondencia directa

Las 373 combinaciones incluyen 287 referencias directas y 86 adaptaciones.
Los identificadores siguientes están en hexadecimal. El informe registra
cada par `estado/pose`, la imagen de destino y el motivo del cambio.

- **54 poses de acciones propias de los jugadores.** Los estados `35`,
  `39`, `3A` y `3B` con gráficos altos emplean `0D` en Chin y `0F` en
  los demás. El resultado se compara con esa imagen nativa de sustitución.
- **25 transiciones.** Al abandonar un ataque se puede conservar un índice
  alto de la acción anterior. Se usa `02`.
- **Cuatro avances.** El par `47/10` elige `14` en Ninja, `15` en Abobo,
  `0D` en Burnov y `25` en Right Arm.
- **Tres casos de Ninja.** En reposo `00/00` y `00/01` se dibujan como
  `02`. La preparación de patada `31/15` también usa `02` porque su
  puntero original está vacío.

El recuento de comparaciones incluye repeticiones en distintos estados,
puestos y direcciones. Las acciones adaptadas conservan el dibujo original
de la pose elegida. H8 amplía estas pruebas a los objetos,
los agarres y el recorrido hasta los créditos.

### Corrección de cuerpos incompletos en 2P

Al coincidir varios actores grandes, la interrupción de vídeo podía llegar
mientras se preparaba la lista de sprites. Copiarla e invertirla en ese
instante mezclaba piezas de diferentes actores. Ahora el juego vuelve a
mostrar la última lista completa durante ese refresco y reanuda la que
estaba preparando al salir de la interrupción. Se conservan los tiempos de
la transferencia original y los colores del cartucho.

## Reproducir en Windows

Con la ROM verificada y el árbol de compilación configurado, ejecutar desde la raíz.

```powershell
cmake --build build-characters --config Release --target dd2recomp dd2_story_tests --parallel 6
$exe = "build-characters/Release/Double Dragon II CRT.exe"
& "build-characters/Release/dd2_story_tests.exe"
python -B tools/test_characters.py $exe --gallery build-characters/verified.png
python -B tools/test_abobo_interactions.py $exe
python -B tools/test_character_palettes.py $exe
python -B tools/test_character_frames.py $exe --report build-characters/H7-cobertura.json
python -B tools/test_character_pairs.py $exe --campaigns --report build-characters/H8-parejas.json
python -B tools/test_character_menu.py $exe
python -B tools/test_fixed_attacks.py $exe
python -B tools/test_level_select.py $exe
python -B tools/test_level_menu.py $exe
python -B tools/test_story_menu.py $exe
```

La opción de diagnóstico `--character-gallery` dibuja seis columnas durante una
secuencia controlada en la primera calle. La prueba escribe el PNG solo cuando
se indica `--gallery`. Para investigar un solo personaje,
añade `--fighter 4` al comando de H7 para Abobo o usa otro ID del 1 al 6.
En H8, `--p1 4` limita la prueba a la pareja de Abobo y Burnov. Sin
`--campaigns` se ejecutan solo los casos de combate y presentación.
Usa un nombre de informe distinto al limitar la prueba. El informe completo
contiene cifras y referencias de poses. Los datos gráficos proceden de la
ROM privada indicada con `--rom` o de `dd2.nes` en la raíz.

### Lanzamientos, agarre de Burnov y patada giratoria · H11–H12

En H11, Abobo muestra una pose de alcance al soltar objetos. El bastón usa
una preparación, un alcance y una recuperación propios. Al ser agarrado por
Burnov se muestra la pose de daño de Abobo y se evita dibujar la figura
enlazada de Billy o Jimmy. El cambio afecta a la presentación.

En H12, los seis personajes alternan poses recogidas y extendidas durante
la patada giratoria. Salta y pulsa ataque cerca del punto más alto del salto.
El motor mantiene sus tiempos y colisiones. Las poses proceden de las tablas
nativas de cada luchador y se reflejan según el sentido de movimiento.

`tools/test_abobo_interactions.py` comprueba el lanzamiento de cuchillo y
bastón y el agarre de Burnov en ambos puestos y sentidos. La prueba de
fotogramas comprueba las cuatro fases de la patada desde los botones del
mando y compara las piezas y sus atributos con las poses nativas. La
validación de parejas incluye bordes, armas y agarres. Las campañas largas
de esa suite simulan cierres de área y mantienen las vidas. Sigue pendiente
una campaña completa con mandos reales sin esas ayudas.

### De H13 a las poses de agarre y escalera

Las pruebas mostraron que una pose podía pasar el cotejo de estados y paleta y
seguir viéndose mal. El primer prototipo de escalera usaba siluetas demasiado
uniformes y separaba los brazos de los peldaños. Se reelaboraron las poses por
personaje y se sustituyó la aproximación de colores por índices de paleta con
una máscara de opacidad. Así, el negro del contorno conserva su color y la
transparencia sigue dejando ver el fondo. La auditoría describe las poses
rechazadas y las aceptadas, los agarres de Burnov y las revisiones particulares
de escalera. [Auditoría visual H13–H15](combat-visual-audit.md) · [Método de edición de sprites](guia-modificacion-sprites.md).
