# Selector de personajes · H8

![Los seis personajes con las paletas originales](../assets/images/character-select.png)

## Cómo jugar

En **Esc → Mods → Character select**, abre **Player 1 character** o **Player 2
character** antes de confirmar la partida. Enter guarda la elección y Esc cancela
la lista. El segundo puesto se usa en partidas de dos jugadores. El selector
viene activo con Billy y Jimmy, con dificultad inicial extrema. Para usar los
ajustes originales desactívalo antes de empezar.

Con **Fixed attack buttons**, A ejecuta el primer ataque y B el segundo. Sin esa
opción se mantienen los botones direccionales del juego. Pulsa Arriba con un
único ataque para el especial. A+B salta. El juego conserva las reglas del modo
elegido para golpear al compañero, incluido el daño en 2P B.

| Hito | ID y personaje | Objeto / CHR / paleta en hexadecimal | Primer ataque | Segundo ataque | Especial |
|---|---|---|---|---|---|
| 1 | 1 Linda | 04 / 44 / 02 | Puño | Patada | Codazo |
| 2 | 2 Chin Taimei | 09 / 4C / 07 | Golpe con arma | Patada baja | Voltereta con cambio de línea |
| 3 | 3 Ninja Boss | 0F / 56 / 0D | Puño | Patada | Estrella ninja |
| 4 | 4 Abobo | 06 / 46 / 04 | Puño | Patada en avance | Puño fuerte |
| 5 | 5 Burnov | 07 / 50 / 05 | Puño | Puño fuerte | Embestida |
| 6 | 6 Right Arm | 0A / 54 / 08 | Puño | Segundo golpe | Embestida |

Cada hito se comprobó con los tres ataques, daño y recuperación en una prueba
controlada. La ruta compartida corresponde a P1. Un especial en cualquier puesto
abre las nueve misiones, incluso al bajar la dificultad. Cada partida conserva
sus personajes al guardar y continuar. Todos comparten la historia original.
Consulta [cómo preparar tramas distintas](story-routes.md).

El Ninja corre agachado al mantener una dirección. Su velocidad en suelo es
la del Ninja enemigo y duplica la de Billy y Jimmy. Consulta la
[medición y las pruebas](combat-visual-audit.md#ninja--velocidad-de-carrera).
Con **Arriba + A** o **Arriba + B**, el Ninja desarmado lanza una estrella
hacia donde mira. El ataque usa un hueco libre de los dos que el juego reserva
para armas y proyectiles. [Auditoría del lanzamiento](combat-visual-audit.md#ninja--lanzamiento-de-estrella).

## Integración

`mods/characters.c` mantiene los objetos humanos y adapta estados en $84AF.
La comprobación de contacto en $B3FA usa la tabla y la pose del personaje
durante sus ataques. $8F0E y $AE27 resuelven animación y derribo del golpe fuerte.
Los saltos, armas y agarres conservan la lógica de jugador. Si una acción del
jugador carece de pose propia se emplea una pose compatible. El repertorio
adaptado comprende tres acciones de suelo por perfil.

Las firmas de `game.toml` y las posiciones físicas de PRG identifican USA Rev 1.
La elección se guarda en $0438–39 con la firma D2 2D en $0436–37.
Los rangos OAM en construcción y visibles ocupan $043A–41. El generador marca
las piezas de cada actor, sigue la inversión de la lista y publica sus rangos
al transferirlos. El renderizador conserva la prioridad y la transparencia.
La carga de estado reconstruye la asociación. Sin firma se usan Billy y Jimmy.

La tabla de aparición en PRG $19430 selecciona un conjunto y los punteros de
$1E360 localizan sus dieciséis entradas. Se conservan los cuatro grupos de
colores, sin retoques locales. La pieza de cada pose determina el grupo.
Abobo usa el grupo 3 al caminar y el 1 en la suela elevada de la pose $15.
El Ninja del objeto $0F tiene tonos oliva y violeta en el combate original.
Los gráficos se leen del cartucho local. [Investigación y fuentes](character-select-research.md).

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
