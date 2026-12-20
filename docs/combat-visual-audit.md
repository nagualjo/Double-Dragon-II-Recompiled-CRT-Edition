# Auditoría visual de combate · H13–H15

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

**Pendiente.** Reproducir el agarre del primer jefe con cada personaje.
Identificar el objeto del jefe y la secuencia de levantar, sujetar, golpear
y soltar. Comparar la composición de Billy con cada cuerpo especial.
Diseñar las piezas y posiciones de mano, cabeza y torso para cada tamaño.
Comprobar ambos puestos, direcciones, recorte, paletas y liberación. No
suponer que la corrección H11 de Abobo cubre el resto.

## H15 · Subida de escaleras

**Pendiente.** Capturar la subida de Billy de espaldas y medir apoyo, altura,
centro y fases. Diseñar una pose posterior por personaje, con sus proporciones,
colores y silueta. Revisar si hacen falta varias fases para alternar manos y
pies. Probar subida, bajada, entrada, salida y ambos puestos sobre escaleras
reales. Mantener controles y colisiones.

## Criterio de cierre

Cada hito requiere reproducción del fallo, revisión visual de las poses y
pruebas de regresión. Registrar limitaciones y mantener la campaña original.


## Entrega local H13

El paquete `build-characters-dist/Double.Dragon.II.CRT-Windows-x64.H13-local.zip`
se verificó desde su extracción. `Jugar-H13-y-grabar.cmd` abre la copia y
registra una sesión local en `H13-partidas/`. La huella del paquete y del
ejecutable está en `H13-SHA256.txt`. La ROM se aporta por separado.

La compilación y las pruebas de controles, menú, Abobo y 2.104 comparaciones
gráficas pasaron. H14 y H15 siguen abiertos para su implementación.