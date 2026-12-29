# 3WW Mode

Mod experimental para partidas locales de Double Dragon II CRT. Se activa
en **Esc → Mods → Gameplay → 3WW Mode**. Si lo activas durante una partida,
se aplica al siguiente encuentro que cargue el juego. Empieza una partida
nueva para usarlo desde los primeros Williams.

## Hito 1 · Investigación

La PPU tiene 64 entradas de sprite y selecciona hasta ocho por línea. El
renderizador del port puede ampliar lo que se dibuja. Los actores de
combate tienen un límite independiente. La rutina de búsqueda de enemigo
libre en el banco $06 examina solo `$3E/$3F`. Los otros puestos nativos
pertenecen a jugadores, armas y objetos guionizados. La IA, el daño, los
agarres, la selección de blancos y el guion comparten esos índices.
[Evaluación de sprites de NESdev](https://www.nesdev.org/wiki/PPU_sprite_evaluation) · [Búsqueda de puesto y avance en el desensamblado](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_06.asm#L2131-L2184).

La recompilación conserva esa lógica y sus direcciones de RAM. Para seis
enemigos combatiendo simultáneamente haría falta ampliar el modelo de
actores y las rutinas que lo consultan. El prototipo usa dos refuerzos
por encuentro y reutiliza los puestos al quedar libres. Eso eleva el
total a tres veces el cupo original y mantiene el máximo simultáneo en dos.

El contador `$0425` indica las apariciones pendientes y `$0426` recorre
registros de longitud variable, con arma, estado, posición o vida según
sus indicadores. Multiplicar solo `$0425` haría que el cargador leyera
registros de la siguiente escena. La prueba debe verificar el recorrido
de `$0426` en los tres grupos y el avance al último despeje.
[Cargador y contador del cartucho](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_06.asm#L3480-L3659).

## Hito 2 · Primer encuentro

El primer grupo conserva la cuota efectiva que calcula el juego según los
jugadores presentes. Dos refuerzos repiten ese grupo. El siguiente queda
disponible cuanto antes, aunque aún siga vivo el otro enemigo. El
cargador original decide la entrada, el puesto, la salud, las armas
y el momento en que la cámara queda libre.

En la primera calle el piloto pasó de 3 a 9 Williams con un jugador y de
4 a 12 con dos jugadores. El primer enemigo entró en el mismo fotograma
que en Original. En una reproducción 2P en 16:9, Billy y Jimmy vencieron a
los 12 Williams con entradas de mando y conservaron sus cuatro vidas cada uno.

## Hito 3 · Integración

| Enganche USA Rev 1 | Papel |
| --- | --- |
| `$902E` | Lee la cuota efectiva después de la inicialización de la oleada. Guarda área, oleada, tamaño de grupo y refuerzos. |
| `$8885` | Repone la cuota y vuelve al primer registro `$0D` antes de que el guion normal procese el final de la oleada. |
| `$89FD` | Aplica el mismo mecanismo a las puertas. Su primer registro es `$0E`. El guion decide cuándo la puerta está dentro de cámara y cuándo abrirla y cerrarla. |

El mod guarda el estado en `$0493–$0496` y verifica la identidad del
encuentro antes de recargar su cuota. Con el mod apagado, los enganches
quedan desactivados. Si se carga una partida con el mod apagado, el grupo
en curso se resuelve con el contador normal del juego.

Los guiones de transición, sus objetos y las peleas singulares de los
dobles y del Shadow Warrior conservan su secuencia nativa. El jefe final
usa el estado de su único actor para cambiar de sala y activar el desenlace.
La cobertura es de 55 encuentros repetibles en diez áreas de las misiones
1 a 8, incluidas nueve oleadas con puertas. La misión 9 conserva su guion.
El mod es opcional, desactivado de inicio y limitado a juego local.
[Plugin](../mods/three_ww.c) · [Firmas](../game.toml).

## Hito 4 · Verificación reproducible

| Prueba | Resultado en Windows Release |
| --- | --- |
| Catálogo con 3WW apagado y regresión de ataques fijos | Coincide la referencia de 3.000 fotogramas de Original. Pasan los ataques y la carga con controles nativos y fijos. |
| Menú con perfil temporal | La opción empieza apagada. Se activa desde pausa y conserva el valor al reiniciar. |
| Primera oleada en Original y 16:9 | Salen los 9 y 12 Williams, respectivamente. Se abre el paso tras el último refuerzo. Hubo hasta dos enemigos activos. |
| Carga en mitad de una oleada | Coinciden la RAM y el avance de los refuerzos. Al cargar ese mismo guardado con 3WW apagado, concluye el grupo en curso y se libera la oleada. |
| Continue en la misión 6 | Tras un Game Over, el código original restaura la misión 6, a Abobo y cuatro vidas con 3WW activo. El recorrido termina antes del siguiente combate repetible. |
| Campaña preparada | Los 55 encuentros pasan por los tres grupos, con el mismo cursor en los límites de sus registros y avance tras el último. |

La reproducción inicial usa solo mando. La campaña automatizada monta
cada escena a partir de una entrada nativa y simula las bajas retirando
los actores. Para las puertas coloca la cámara donde el guion permite
que se abran. Quedan para una partida completa el equilibrio de los
refuerzos, los recorridos entre encuentros y el primer combate tras Continue.

```powershell
python tools/test_3ww_mode.py "ruta/Double Dragon II CRT.exe" --rom "ruta/dd2.nes" --campaign
python tools/test_fixed_attacks.py "ruta/Double Dragon II CRT.exe" --rom "ruta/dd2.nes"
```

La prueba usa la ROM USA Rev 1 del propietario y las dependencias
`nesrecomp` del proyecto. [Prueba](../tools/test_3ww_mode.py).

## Compilación experimental de Windows

Preview 1 es un ZIP portátil para Windows x64. Su perfil inicial activa
3WW, Widescreen 16:9, CRT Fast, pantalla completa sin bordes y la ruta de
Abobo. Player 2 queda en None hasta que se configure otro mando. En el
código fuente del mod, 3WW se mantiene apagado por defecto.

La receta aplica ese perfil a los manifiestos del ZIP. La distribución
incluye el ejecutable, DLL, recursos y licencias. Cada jugador aporta su
ROM USA Rev 1. El ZIP se genera sin ROM, partidas, cachés ni perfiles de
usuario. [Instrucciones y notas bilingües](../packaging/RELEASE_NOTES_3WW_PREVIEW.md).

En un checkout con los submódulos inicializados, configura CMake con
`NESRECOMP_GAME_VERSION=3ww-preview-1`, `NESRECOMP_BUILD_REVISION` con el
SHA del commit y `NESRECOMP_BUILD_INPUT_PATHS=OFF`. Compila `dd2recomp` en
Release y ejecuta el empaquetado. El resultado incluye el SHA-256 del ZIP.

```powershell
python -B tools/release/package_widescreen_preview.py build/Release dist --profile 3ww-preview-1
```

## Ampliación del cupo simultáneo

Una segunda implementación necesitaría dar a cada rival su propio estado,
posición, colisión, salud y animación. Primero habría que demostrar un
tercer actor real en la calle, capaz de perseguir, golpear, recibir daño,
caer y liberar su puesto. Después habría que adaptar las rutinas que
buscan blancos, gestionan agarres o armas y esperan el fin del combate.
El último paso sería comprobar seis actores con uno y dos jugadores,
guardado y retroceso, y mantener sus piezas dentro de Original y 16:9.
