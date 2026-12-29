# DD2 CRT en 16:9 · Caso de estudio de ingeniería con IA

**Rol de Andrés Pérez** · Dirección técnica, revisión de arquitectura y validación en juego, en colaboración con un agente de IA para investigación, implementación y verificación.

## El problema

Ampliar a 16:9 la vista de un juego de NES con un campo original de 256 × 240. El terreno debía seguir alineado durante el scroll, los enemigos debían entrar de forma continua y P1 debía poder ocupar la franja visible donde ya existía suelo jugable. El piloto quedó acotado a la primera zona de la misión 1 y se activa como opción experimental.

## Cómo investigamos

Partimos de una compilación Windows x64 que reprodujo la huella histórica de 3.000 fotogramas. Estudiamos revisiones fijadas de Super Mario Bros. NESRecomp y Mega Man 2 NESRecomp para entender cómo alineaban el terreno, anclaban la cámara y trataban a los enemigos. En DD2 trazamos el recorrido de los datos desde el cargador hasta las escrituras de tiles y paletas. Contrastamos el mapa reconstruido con la memoria de vídeo y con píxeles de la salida original. [Fuentes y revisiones](widescreen-maestro.md#b-investigación-y-evidencia) · [Compilación y trazas de referencia](widescreen-builder-ws01.md#5-resultado-del-builder--ws-01-verificado).

## Decisiones guiadas por evidencia

| Hallazgo | Decisión técnica | Comprobación |
| --- | --- | --- |
| Al mover la cámara, el desplazamiento de vídeo y la posición registrada en RAM podían diferir hasta dos píxeles en los fotogramas que provocaban el parpadeo. | Usar el desplazamiento capturado por el procesador de vídeo y la posición previa de RAM para ubicarlo en el mapa. Si el mapa o la escena fallan la validación, mostrar la imagen original centrada. | 208 fotogramas en cuatro clips, con el centro y la simulación idénticos a la referencia. Andrés confirmó la desaparición del parpadeo en juego. |
| El primer enemigo ya estaba activo antes de aparecer en pantalla. El juego recortaba sus sprites fuera del marco nativo. | Observar las piezas del sprite antes del recorte y dibujarlas con el mismo origen que el terreno. Conservar el instante de activación del juego. | Un clip de 26 fotogramas mostró la entrada desde el margen. El registro nativo de sprites y la simulación coincidieron con la compilación anterior. Andrés confirmó el cruce continuo en juego. |
| P1 y la cámara nativa llegaban a X=1006 y X=767, respectivamente, en el extremo derecho del tramo de 1.024 píxeles. | Anclar la cámara panorámica al terreno, con el HUD centrado. El cambio se limitó a la presentación y conserva las reglas de movimiento y colisión. | En una vista de 426 píxeles, P1 pasó de X=324 a X=408 en un recorrido controlado. El HUD y la traza nativa coincidieron con la referencia. También se comprobó la composición con los ajustes predeterminados a 1560 × 876. |

## Cómo integré la IA en el trabajo

Definí el alcance y los criterios de aceptación, aprobé la arquitectura y probé las compilaciones en juego continuo. El agente de IA inspeccionó los repositorios, preparó trazas, implementó el compositor en C y comparó compilaciones con pruebas en Python. Cada reporte de juego se convirtió en una hipótesis con un caso breve y una referencia. Los datos de vídeo ayudaron a detectar fallos de presentación. Las trazas permitieron comprobar la paridad de la simulación. Reservé las partidas largas para la validación humana y pedí pruebas automatizadas breves para iterar sobre cada fallo.

## Estado y cómo revisar el trabajo

El piloto llegó hasta WS-06 y cubrió un tipo de enemigo activo en el tramo estudiado. La corrección del parpadeo y la entrada del primer enemigo cuentan con confirmación humana. Andrés confirmó el anclaje desde el inicio y detectó que, durante las oleadas con cámara fija, P1 sigue limitado al marco nativo. Una traza de la primera oleada con enemigos activos localizó el tope en la lógica de movimiento. Se aplazó la ampliación del espacio jugable. [Cambios y pruebas posteriores hasta Preview 1](hitos/widescreen-piloto.md).

- Implementación del modo opcional, la proyección del terreno y la captura de sprites. [Compositor](../src/dd2_widescreen.c) · [Vista del mundo](../src/dd2_world_view.c) · [Sprites](../src/dd2_wide_sprites.c).
- Prueba breve de continuidad del scroll con `python -B tools/test_widescreen_pilot.py <ejecutable> --rom <ROM-local> --scroll-continuity`. [Prueba del piloto](../tools/test_widescreen_pilot.py) · [Evidencia por hito](widescreen-maestro.md#registro-de-implementación-y-verificación).

**Para el CV** · Dirigí el desarrollo asistido por IA de un mod 16:9 en C para un juego de NES recompilado. Convertí fallos reportados en juego en pruebas reproducibles de vídeo y estado, y validé junto con un agente de IA cambios de cámara y sprites contra una referencia determinista.
