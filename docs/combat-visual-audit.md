# Auditoría visual de combate · H13–H15

[Español](combat-visual-audit.md) | [English](combat-visual-audit.en.md)

## Ninja · carrera agachada

El desplazamiento en suelo (estado `$01`) solicita las poses `$00`, `$01`,
`$02` y `$01`. En la tabla nativa del Ninja, `$02` es la postura erguida.
El MOD usa `$00` en ese fotograma para alternar las dos zancadas agachadas
originales. La postura erguida vuelve al entrar en reposo. El cambio ocurre
al dibujar el sprite y conserva el ritmo y la velocidad del movimiento.

`tools/test_character_frames.py --fighter 3` compara los fotogramas visibles
con el Ninja enemigo del cartucho USA Rev 1. Antes de la corrección detectó
la pose erguida mientras P1 seguía pulsando Derecha, en el fotograma 1056
de la ruta. La compilación corregida pasó 1.116 comprobaciones de carrera
y 198 de reposo en P1 y P2. El recorrido cubre las ocho direcciones y un
cambio de sentido sin pasar por reposo entre ambas direcciones.

## Ninja · velocidad de carrera

En USA Rev 1, Billy y Jimmy usan el valor `$04` para caminar. El Ninja
enemigo (objeto `$0F`, estado de carrera `$02`) usa `$08`. En un tramo
horizontal libre, eso equivale a `510/256` y `1020/256` píxeles por
actualización de movimiento, respectivamente. La medición del enemigo
usa su IA en la misión 8, con la oleada adelantada para preparar la prueba.
El [desensamblado japonés del banco 02](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/main/Double%20Dragon%20II/bank_02.asm#L402-L419)
sirvió para localizar el código que se comprobó en el cartucho USA Rev 1.

El MOD toma el valor nativo de `$826C` y lo aplica en `$9E6A` al cálculo de
desplazamiento en suelo del Ninja seleccionado. El jugador sigue en el
estado `$01`, con la carrera agachada, la proyección de diagonales y las
colisiones originales. El valor persistente en `$0316` conserva la
desaceleración de reposo y los parámetros de las demás acciones.

`python -B tools/test_ninja_speed.py "build-characters/Release/Double Dragon II CRT.exe"`
mide las coordenadas del mundo, incluidas las fracciones de píxel. La
prueba usa las ocho direcciones en ambos puestos, un compañero clásico,
la frenada, la recarga durante una carrera y los límites de la misión 1.
Antes del cambio, la prueba midió `510/256` en el Ninja jugable donde
esperaba `1020/256`.

## Ninja · lanzamiento de estrella

### 1. Investigación del Ninja enemigo

La versión anterior usaba el lanzamiento del jugador `$42` para ambos
botones y soltaba desde tierra una estrella en estado aéreo `$78`. Su caída
terminaba el vuelo antes de cubrir una distancia media. La guía de mecánicas
describe un tiro de suelo y otro descendente desde el salto alto. La traza de
la oleada 16 de la misión 8 identifica ambos en USA Rev 1. El tiro de suelo
avanza a Z=16 con velocidad interna `$10`. La estrella aérea sale cerca del
punto más alto, en la pose `$21` y alrededor de Z=98. Los símbolos enlazados
pertenecen al desensamblado de la revisión japonesa. Las direcciones de la
tabla se verificaron contra la ROM USA Rev 1 del proyecto. [Guía de mecánicas](https://gamefaqs.gamespot.com/nes/587237-double-dragon-ii-the-revenge/faqs/63042) · [Rutina de tierra](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_02.asm#L3588-L3646) · [Salto alto](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_02.asm#L773-L861).

### 2. Adaptación al control de P1 y P2

El enganche `$84AF` del banco `$06` conserva la prioridad de las acciones
contextuales y lee el botón recién pulsado en `$E0/$E1`. Esto hace que los
dos especiales mantengan su asignación con ataques fijos o direccionales.
Las rutinas reutilizan el proyectil `$19`, los tiempos, las poses y las
reacciones nativas. El juego aplica sus reglas de fuego amigo según el modo.

| Entrada | Estados | Enganches en el banco `$02` |
| --- | --- | --- |
| **Arriba + A** | `$4D` prepara desde tierra y `$68` vuela en horizontal | `$92D7` comprueba la pose de salida `$11`. `$92EF` asigna la estrella a P1 o P2, ya que la rutina de la IA usa el puesto 2 para este lanzamiento. La salida está a 16 px del cuerpo y a 16 px de altura. |
| **Arriba + B** | `$0C` ejecuta el salto alto hacia atrás y `$78` lanza en descenso | `$84CE` reserva la estrella al terminar la pose `$21`. `$8510` y `$853A` eligen el objetivo y la velocidad. `$9D62` entrega al vuelo nativo el objetivo guardado en la ranura de la estrella. |

El salto busca al enemigo vivo más próximo delante, dentro de los 255 px que
admite el cálculo nativo de distancia. En una calle vacía la estrella sale
hacia el frente con velocidad interna `$06`. La elección se guarda en RAM del
juego, lo que permite reproducir un salto o un disparo en curso al cargar la
partida. Si las dos ranuras de armas están ocupadas, el Ninja completa la
animación y las armas conservan sus puestos. [Plugin](../mods/characters.c) · [Firmas de los enganches](../game.toml).

### 3. Extremos de X y verificación

El descarte nativo interpreta X negativo como una posición muy lejana a la
derecha. `$A2E3` conserva una estrella activa del Ninja jugable dentro de los
96 px de tolerancia del lado izquierdo. El compositor 16:9 recoge sus piezas
en el mismo pase que el sprite nativo y las extiende a los márgenes visibles
en la arena. El jugador conserva el límite de
movimiento del escenario. [Captura de sprites](../src/dd2_wide_sprites.c) · [Composición](../src/dd2_world_view.c).

`tools/test_ninja_star.py` reproduce los dos ataques enemigos en la misión 8
y comprueba entradas, trayectoria y recuperación para P1 y P2. También cubre
ambos sentidos en los límites de X y los píxeles del proyectil en los dos
márgenes de la arena de los Roper con cámara fija. Cubre además
impactos, fuego amigo, ranuras ocupadas y guardado durante la preparación y el
vuelo. [Prueba reproducible](../tools/test_ninja_star.py).

### 4. Gráficos del proyectil al cambiar de oleada

Tras los primeros Williams de la misión 1, los Roper cargan `$42` en
`$0499`, donde la oleada anterior había dejado `$4E`. El objeto `$19` sigue
en vuelo y el proyector sigue emitiendo los mismos índices OAM. En la
primera oleada de Roper, el índice `$FC` tomaba un mosaico de 55 píxeles
opacos. El `$FC` del Ninja enemigo tiene ocho. Las dos fases aéreas usan
`$FF` y `$FE`, sujetos al mismo cambio de banco. [Animaciones del objeto $19](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_01.asm#L1514-L1587) · [Carga del banco de enemigos](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_06.asm#L3009-L3024).

El mod marca las piezas OAM de cada estrella del Ninja jugable al acabar
su proyección. Los rangos de construcción y de pantalla se guardan en
`$05B3–$05BA` con la misma publicación y reversión que los de P1 y P2.
El cuadro original y los márgenes consultan el CHR `$56` y la paleta del
Ninja desde el cartucho cargado. La estrella enemiga, las armas y los
sprites de la oleada conservan el banco del juego. El objetivo aéreo de
cada estrella del jugador pasa a `$0462/$0463`. El array nativo `$0454`
tiene cuatro entradas de actor y sus índices 4 y 5 invadían dos bytes de
IA de los enemigos.

El barrido cargó las 66 entradas de aparición o preparación enemiga de las
nueve misiones con el guion USA Rev 1. En 198 comparaciones en el cuadro
nativo, `$FC`, `$FF` y `$FE` coincidieron en forma y color con la estrella
del Ninja enemigo de la misión 8. El ensayo coloca el proyectil y los actores
en pantalla para comparar el dibujo. También pasaron dos tiros por mando,
uno en Williams y otro en Roper, además de ambos márgenes de la arena en
16:9 y la recuperación del dibujo al cargar en pleno vuelo. [Prueba de encuentros](../tools/test_ninja_encounter_sprites.py) · [Prueba de los especiales](../tools/test_ninja_star.py).

## H13 · Lanzamiento de objetos

**Implementado y verificado localmente.** Los seis luchadores muestran una
preparación, una extensión y una recuperación al lanzar la barra. Se usan
poses completas de sus tablas nativas. El lanzamiento de cuchillo comparte
la selección de poses. El motor conserva la trayectoria y los tiempos.

El fallo se reprodujo con H12 en Chin y los demás personajes. El estado
de lanzamiento de barra es 5C y usa los índices 12, 13, 11 y 14 en
hexadecimal. El lanzamiento ordinario usa 42 y los índices 10 y 11.
La presentación puede mostrar la lista OAM anterior durante la transición
entre fotogramas. La prueba espera observar cada pose durante su fase y
rechaza cuerpos ajenos a las referencias nativas permitidas.

`tools/test_throw_poses.py` reproduce las acciones con botones, en ambos
puestos y sentidos, para barra y cuchillo. Compara piezas, atributos y
posiciones relativas con el enemigo nativo y comprueba la salida del objeto.
Se revisaron visualmente hojas de poses originales y capturas antes y después.
Las hojas de diagnóstico permanecen en `build-h13-analysis/`, fuera de Git.

## H14 · Rival agarrado y levantado

**Redibujado y revisado localmente.** Burnov, jefe de la primera misión,
conserva su animación y sus tiempos. El MOD dibuja al personaje seleccionado
de perfil, con un brazo caído y las piernas flexionadas. Cada luchador tiene dos fases.
La figura se coloca respecto a la mano de Burnov y cambia de lado con él.
Al soltar al jugador, vuelve la presentación normal.

El enlace nativo dibuja a Billy o Jimmy mientras oculta al jugador. El MOD
suprime ese dibujo únicamente cuando Burnov mantiene un enlace válido con
un personaje especial. La posición visual se ajusta sin modificar las
coordenadas de combate.

`tools/test_held_ladder.py` prepara el contacto con Burnov y deja avanzar
el agarre y el golpe al motor. Comprueba seis personajes, ambos puestos,
ambos sentidos, todas las piezas visibles y la recuperación desde una partida
guardada. `tools/test_abobo_interactions.py` repite la interacción anterior
de Abobo. El contacto inicial de estas pruebas se prepara mediante memoria.

## H15 · Subida de escaleras

**Redibujado y revisado localmente.** Cada personaje tiene dos poses
posteriores originales con manos y pies alternados. Se conservan las
proporciones, prendas, casco o cabello y las paletas del cartucho local.
El dibujo se activa en los estados de subida, reposo y bajada. El motor
mantiene el movimiento, las colisiones y la entrada a la escalera.

Los dibujos se editan en `tools/draw_ladder_sprites.py` y se convierten en
piezas de 8 × 8 en `mods/ladder_sprites.h`. Se ejecuta el generador con
`python -B tools/draw_ladder_sprites.py` después de editarlos. Las referencias
de color se contrastan con las cuatro paletas nativas de cada personaje.
El renderizador utiliza los colores del cartucho cargado.

`tools/test_real_ladders.py` recorre la primera misión con botones, entra
en una escalera real y prueba subida, reposo y bajada. El recorrido despeja
enemigos periódicamente para alcanzar la escalera. Se verificaron ambos
puestos y las dos fases con los seis personajes. La prueba complementaria
`tools/test_held_ladder.py` cubre estados y recargas controlados.

El dibujo requiere espacio en la lista de sprites. Si una escena excepcional
agota ese espacio, se conserva la pose nativa completa para evitar mostrar
un cuerpo cortado. Queda pendiente la validación con mandos físicos y una
campaña completa sin ayudas.

## Criterio de cierre

Cada hito requiere reproducción del fallo, revisión visual de las poses y
pruebas de regresión. Registrar limitaciones y mantener la campaña original.


## Entrega local H13

El paquete `build-characters-dist/Double.Dragon.II.CRT-Windows-x64.H13-local.zip`
se verificó desde su extracción. `Jugar-H13-y-grabar.cmd` abre la copia y
registra una sesión local en `H13-partidas/`. La huella del paquete y del
ejecutable está en `H13-SHA256.txt`. La ROM se aporta por separado.

La compilación y las pruebas de controles, menú, Abobo y 2.104 comparaciones
gráficas pasaron. H14 y H15 se documentan arriba. La entrega H13 conserva su estado histórico.

## Revisión H14–H15

La primera revisión detectó piezas desordenadas en la escalera. El PPU utiliza
sprites de 8 × 8 y elimina los bits de atributo no utilizados. Se corrigieron
el orden de las piezas y el seguimiento de poses mediante los rangos guardados.
La revisión del agarre ajustó la altura de la figura respecto a la mano.

Pasaron las pruebas específicas, los controles con 3.000 fotogramas de
referencia, los menús, las paletas, 2.104 comparaciones de poses y las pruebas
de parejas. La prueba de parejas inicialmente conservaba la referencia de
lanzamiento anterior a H13. Se actualizó a las fases de H13 y se repitió con
éxito. Las capturas de diagnóstico quedan en `build-h14-analysis/`, fuera
de Git.


## Entrega del prototipo H15

El paquete Windows se extrajo en `build-characters-dist/validated-H15/`.
`build-characters-dist/Jugar-H15-y-grabar.cmd` inicia la copia y guarda
grabaciones locales. La ROM USA Rev 1 se aporta por separado.

ZIP SHA-256: `c5ada2123501ca4bacd460ac2f85ac756922c17dea88f38f87f09c86e88c61cf`.

Se verificaron desde la extracción H14, H15, la escalera real, los controles
y el menú. La lámina `build-characters-dist/H15-escaleras.png` contiene
recortes de capturas reales de los seis personajes. El respaldo local de
fuentes se guarda en `build-characters-dist/H15-fuentes.zip`.


## Rechazo del prototipo en la auditoría visual

La lámina H15 no cumple el nivel de acabado solicitado. Las poses comparten
una estructura demasiado uniforme, los brazos se extienden hacia fuera de la
escalera y faltan detalles de volumen, anatomía y prendas. La referencia de
Billy muestra una silueta más compacta y manos próximas a los peldaños.

H14 también requiere revisión artística del contacto entre la mano de Burnov
y la cabeza de cada personaje. Las pruebas de piezas, paletas y estados
confirman integración técnica y dejan abierta la calidad del dibujo.

El paquete H15 de esa prueba quedó como prototipo. Se conservaron su
compilación y sus capturas para comparar la revisión siguiente.

## Revisión de H14 y H15

Se prepararon seis espaldas distintas y seis composiciones suspendidas, cada
una con dos fases. El agarre sigue las poses nativas 03, 04 y 10 de Burnov y
usa una separación ajustada por luchador. El personaje conserva su animación
normal al soltarse. En escalera, el movimiento alterna manos y rodillas dentro
del ancho de los peldaños. Las siluetas se revisaron en capturas a la misma
escala con Billy y los oponentes originales como referencia.

El prototipo reducía cada pieza a tres colores mediante una aproximación RGB.
La revisión almacena un índice de paleta por píxel. El renderizador usa la
máscara de opacidad de la pieza y lee el color exacto de la paleta nativa del
luchador. El negro del contorno y la transparencia son valores distintos.
La animación del jefe, las colisiones y los estados de escalera siguen en el
motor original.

| Criterio | Evidencia en Windows x64 |
|---|---|
| H14. Figura visible durante agarre e impacto, contacto con el jefe y vuelta tras soltar | 24 casos con seis personajes, dos puestos y dos sentidos. Se prepara el contacto por memoria y el motor ejecuta la secuencia. Se comprobaron ambas poses y la recarga. |
| H15. Espalda reconocible, alternancia de manos y piernas, entrada, subida, reposo y bajada | 12 recorridos por la escalera original de la misión 1. Se despejan los enemigos para aislar la prueba. Los botones activan la escalera. Se revisaron ambas poses en capturas. |
| Colores exactos y dibujo completo | 25.388 píxeles opacos comparados con el RGB esperado para sus índices nativos. En H14 se excluyen solapes con otros sprites. Para H15 se comprueban poses completas con y sin suavizado. |
| Estado del producto | Paquete Windows extraído y menú comprobado. Autorrevisión visual. Pendientes mandos físicos, campaña completa y revisión visual independiente. |

Durante la autorrevisión se corrigió la separación entre la mano de Burnov y
el cuerpo de la víctima. Se repitieron las tomas en ambos sentidos. La primera
prueba de color llegaba hasta el área inferior reservada al marcador. Se movió
su escena de diagnóstico al área jugable y se repitió con la misma exigencia
de igualdad. La comparativa se volvió a recortar al detectar que la segunda
fase de Billy perdía el borde superior de la cabeza.

### Reproducir las comprobaciones

```powershell
$exe = "build-characters/Release/Double Dragon II CRT.exe"
python -B tools/draw_ladder_sprites.py --check
python -B tools/test_held_ladder.py $exe
python -B tools/test_real_ladders.py $exe
```

En el ZIP extraído, las dos pruebas específicas y el menú pasaron de nuevo.
La prueba adicional `build-h15-rework/ladder-exit-both.py` verificó que Abobo
(P1) y Linda (P2) recuperan la pose normal al salir por arriba. En la prueba
de dos jugadores, P2 se detuvo a media altura si P1 seguía abajo. El mismo
comportamiento se reprodujo con Jimmy. Al llevar también a P1 a la escalera,
P2 completó la subida.

Las comparativas `H14-comparativa.png` y `H15-comparativa.png` están en
`build-h15-rework/`. El paquete `Double.Dragon.II.CRT-Windows-x64.H15-revision-visual.zip`
está en `build-characters-dist/`. La ROM USA Rev 1 se aporta por separado.
La huella se guarda en `H15-revision-visual-SHA256.txt`.

## H15 · Escalera de Chin

El método aprobado se conserva en la [guía de modificación de sprites](guia-modificacion-sprites.md).

Tras el rechazo del redibujo general se acotó el trabajo a un personaje.
Andrés eligió conservar la silueta y los dos fotogramas de Billy. El MOD
usa en tiempo de juego las piezas de escalera del jugador original y toma
los colores del Chin nativo del cartucho local.

Se usan verde oscuro y verde claro en la ropa, negro y verde oscuro en
las botas, y los tonos nativos rojizos y claros en cabello y piel. La
primera revisión detectó que el verde funcionaba en P1 y salía naranja
en P2. El juego asigna los grupos de color de modo distinto a cada
jugador. Se corrigió la elección por pieza y se revisaron los dos puestos.

`tools/test_chin_ladder.py` contrasta los atributos y coordenadas originales
de las diez piezas por fase y verifica los colores de 1.784 píxeles en las
capturas de P1 y P2. Incluye dibujo normal y suavizado. La comparativa
`build-chin-ladder/Chin-escalera-comparativa.png` muestra al Chin nativo,
las dos referencias azules y sus dos versiones verdes a la misma escala.
También pasaron la escalera real, el menú, las paletas fuera de la
escalera y los controles con su referencia original de 3.000 fotogramas.

```powershell
$exe = "build-characters/Release/Double Dragon II CRT.exe"
python -B tools/test_chin_ladder.py $exe
python -B tools/test_real_ladders.py $exe
```

El alcance de este paso es la escalera de Chin. El resto de H14 y H15
queda como borrador para la revisión posterior.

## H15 · Escalera del Ninja

La compilación local usa como fuente las dos fases que editó Andrés en GIMP.
Los [PNG fuente](../assets/sprites/ninja-ladder/) se copiaron byte a byte y
conservan el lienzo de 32 × 48 y la transparencia. La fase 1 corresponde
a la animación 03 y la fase 2 a la 04. `tools/ninja_ladder_sprite.py`
convierte los cinco colores opacos a sus índices exactos de la paleta nativa.

El anclaje vertical conserva el origen de las poses en que se basaron las
plantillas. Se midió con ambos jugadores y ambas fases. La variación afecta
solo a la presentación del Ninja en escalera.

En la edición anterior, la captura de la escalera de la misión 1 coincidió
con 525 píxeles opacos por fase. La edición nueva de Andrés tiene 446
píxeles opacos por fase y usa los mismos cinco colores nativos. Se
verificaron los PNG fuente y la regeneración de la tabla de sprites.
Andrés confirmó en una prueba manual que la escalada con esta edición
funciona correctamente.
`tools/test_held_ladder.py` comprueba las poses y su color en ambos puestos.
`tools/test_real_ladders.py` reproduce la entrada, la subida y la bajada.

## H15 · Escalera de Right Arm

Se incorporaron sin cambios los [dos PNG editados por Andrés](../assets/sprites/right-arm-ladder/).
La fase 1 corresponde a la animación 03 y la fase 2 a la 04. Conservan el
torso descubierto, los detalles grises y la silueta de su plantilla de
32 × 48 píxeles.

`tools/ladder_sprite_source.py` reutiliza la lectura de PNG RGBA para generar
la geometría y traducir los seis colores opacos a sus índices nativos.
Se conserva el mismo anclaje de la plantilla de escalera. La captura de la
misión 1 coincidió con los **446 píxeles opacos de cada fase**. La comparativa
se encuentra en `build-right-arm-ladder/edicion-andres/Right-Arm-edicion-Andres-en-juego.png`.
Las pruebas de `test_held_ladder.py` y `test_real_ladders.py` cubren ambos
puestos, las fases y las transiciones de escalera.

## H15 · Recuperación de las poses nativas de Linda y Right Arm

Tras la observación de Andrés se reprodujo la escalera de la misión 1 en
H13. Las poses 03 y 04 están presentes en las tablas del cartucho de Linda
y Right Arm. El ensayo que aísla a cada enemigo nativo confirmó que H13
muestra las mismas piezas, coordenadas y colores en ambos puestos.

La compilación actual deja pasar esas dos poses por la ruta nativa del
personaje durante subida, reposo y bajada. El reemplazo con la silueta
modificada se reserva para los personajes que tienen una variante activa.
Los PNG de Right Arm y las vistas previas de Linda se conservan como
referencia de diseño.

`tools/test_real_ladders.py` comprueba ambas fases contra el enemigo
original en P1 y P2. Después exige encontrar las dos fases nativas en
la escalera de la misión 1. Los controles del resto de H15 mantienen
sus casos propios.

Las cuatro capturas de la escalera real, dos por luchador, coincidieron
píxel por píxel con H13 en los mismos fotogramas. La comparativa está en
`build-ladder-natives/Linda-y-Right-Arm-escaleras-originales.png`.

## H15 · Escalera de Abobo

Las dos fases de escalera usan los [PNG finales editados por Andrés](../assets/sprites/abobo-ladder/). Las fuentes se guardaron byte a byte, en un lienzo transparente de 32 × 48. La fase 1 corresponde a la animación 03 y la fase 2 a la 04. El generador lee la piel, la sombra, el cian, el blanco y el contorno directamente de esos PNG.

Tras comparar el tamaño con la guardia, las fases `*-alta.png` añaden ocho filas encima del lienzo anterior. El juego desplaza el origen del dibujo ocho píxeles hacia arriba. Los PNG altos se sustituyeron por la versión final de Andrés, copiada byte a byte. Incluyen la paleta oscura y pequeños retoques en el pantalón y las botas dentro del mismo anclaje.

La captura de la escalera de la misión 1 verificó 913 y 904 píxeles opacos para las dos fases en P1 y P2. En la fase 1, la coronilla queda en la fila 61 y la franja azul en la 62. La fase 2 fotografiada cinco píxeles antes en la subida queda en la fila 66. La lámina local está en `build-abobo-intro/verification-abobo-paleta-final/Abobo-escalera-paleta-final.png`.

## H14 · Abobo en el agarre de Burnov

La [sujeción A](../assets/sprites/abobo-held/Abobo-agarre.png) usa la guardia de Abobo, el rostro de daño y una rodilla visible. El [impacto C](../assets/sprites/abobo-held/Abobo-impacto.png) usa el retroceso recortado. En el impacto, el dibujo se desplaza cuatro píxeles en sentido opuesto a Burnov para dejar visible el torso. El punto de choque y la lógica del agarre conservan sus coordenadas.

`tools/test_abobo_interactions.py` verifica contacto entre los píxeles del hombro y el guante en la sujeción y en el impacto, para P1 y P2 y en ambos sentidos. La captura de las cuatro vistas está en `build-abobo-intro/verification-abobo-burnov-contacto/Abobo-agarre-Burnov-en-juego.png`.

## H14 · Agarres enemigos en Abobo in Love

| Enemigo | Hallazgo | Comprobación local |
| --- | --- | --- |
| Burnov (`07`) | Agarra y golpea en las misiones 1 y 7. | Las fases A y C conservan contacto entre el guante y Abobo, con el enemigo a ambos lados del jugador. |
| Bolo (`06`) | Sujeta y lanza por encima de la cabeza. Las tablas de oleadas de las misiones 3, 4, 5 y 8 incluyen este objeto. | La misión 3 permite comparar el lanzamiento completo de Billy y de Abobo en P1 en ambos sentidos. |
| Abore (`08`) | Su tabla de ataques contiene golpes y acometida. Los estados de agarre enlazado pertenecen a Bolo y Burnov. | Auditoría de estados, tabla de ataques y código de sprites enlazados. |

El parche reconoce un enlace activo del enemigo con P1. Durante el ataque `53` de Bolo, Abobo usa su pose nativa de retroceso al ser sujeto y su pose de caída cuando lo levantan. Se recolocan las piezas del sprite según la mano y el sentido de Bolo. En el mismo enlace se omite el dibujo de Billy. Al soltarlo, el motor retoma el estado nativo `1E`. El cambio de dibujo funciona por objeto y estado, independientemente de la misión o el número de oleada.

Referencias del desensamblado NES para [los estados de agarre](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/main/Double%20Dragon%20II/bank_02.asm#L4018), [la tabla de ataques](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/main/Double%20Dragon%20II/bank_04.asm#L12283) y [las tablas de aparición](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/main/Double%20Dragon%20II/bank_06.asm#L4654).

```powershell
python tools/test_abobo_enemy_grabs.py "build-abobo-intro/Release/Double Dragon II CRT.exe" --gallery build-abobo-intro/verification-abobo-enemy-grabs
```

La prueba prepara una oleada y el ataque elegido. El motor ejecuta la sujeción, la elevación y la liberación. Comprueba las piezas visibles de Abobo y la ausencia de la figura enlazada de Billy. La comparación con Billy conserva los 8 puntos de daño, las coordenadas y la duración del lanzamiento. Para Burnov de la misión 7, la prueba abre la segunda sala y comprueba las dos poses y el contacto del guante en ambos sentidos. La versión anterior falla esta prueba por el Billy enlazado de Bolo.

Las láminas de la misión 3 y de la misión 7 están en `build-abobo-intro/verification-abobo-enemy-grabs/`. Las pruebas cubren encuentros controlados y la auditoría de las demás apariciones. Queda pendiente una partida manual completa de la campaña.
