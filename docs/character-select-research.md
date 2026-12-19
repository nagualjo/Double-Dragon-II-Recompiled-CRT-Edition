# Selector de personajes · investigación y plan

## Resultado de la investigación

El [selector jugable](character-select.md) incorpora seis perfiles y dos
desplegables. Linda fue la primera prueba. Le siguieron Chin Taimei, Ninja Boss,
Abobo, Burnov y Right Arm. La [base de historias](story-routes.md) se preparó
primero para que la elección de personaje pueda determinar la trama sin
duplicar la lógica del juego.

La tabla de candidatos recoge las hipótesis iniciales. Para conocer los
movimientos disponibles y las decisiones finales, consulta la guía jugable.
## Qué encontramos

El port usa NESRecomp, con código de juego recompilado y un modelo de la máquina
NES. Los MODs existentes se enlazan desde `mods/` y se activan mediante
manifiestos. Una opción de menú por sí sola no cambia el juego. Véanse
[arquitectura](architecture.md), [selector de niveles](level-select.md) y
[controles](fixed-controls.md).

El [desensamblado público](https://github.com/cyneprepou4uk/NES-Games-Disassembly/tree/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II)
se examinó en la revisión `df2c8e55e7f13e5792482527db9e7c9e4a84c6e1`.

- [Banco 02, tabla de zonas de impacto](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_02.asm#L9285) relaciona identificadores con tablas de colisión.
- [Banco 04, movimientos](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_04.asm#L12218) y [tabla de IA](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_04.asm#L12359) contienen listas por tipo de objeto. Son listas usadas por la IA, sin controles de jugador asignados.
- [Banco 06, inicialización](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_06.asm#L3985) asigna los identificadores de Billy y Jimmy a los dos espacios de jugador. El mismo banco prepara los bancos gráficos de enemigos. Los gráficos se comparten a nivel de máquina y pueden cambiar al cargar una escena.
- [Banco fijo](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II/bank_FF.asm#L10428) escribe los bancos de sprites en el mapeador. El port y la referencia no coincidieron en todas las instrucciones examinadas. Cada punto de intervención requerirá su propia firma sobre la ROM USA Rev 1.

Cambiar el identificador de un jugador puede seleccionar otras colisiones y
rutinas de IA, y algunas rutinas distinguen jugadores por su espacio. Cambiar
un banco gráfico completo puede alterar también enemigos. Hay que conservar el
control humano y la identidad de cada espacio, y localizar los sprites de cada
actor antes de sustituirlos. Una apariencia distinta puede usar temporalmente
los movimientos de Billy. Los movimientos propios requieren estados, entradas,
ventanas de impacto y reglas de recuperación comprobados por separado.

## Candidatos

Los movimientos de esta tabla describen indicios de la IA original y de la guía
de personajes. La lista jugable se documenta por separado. Los nombres
de estados proceden del desensamblado y algunos estados carecen de nombre útil.
La [guía NES/Famicom](https://doubledragon.kontek.net/games/dd2/chardd2nes.html)
aporta contexto visual y de movimientos. La
[hoja de sprites](https://www.spriters-resource.com/nes/doubledragoniitherevenge/asset/52245/)
es una referencia visual externa con posibles errores de identificación.

| Personaje | Evidencia y posible repertorio | Dificultad estimada |
|---|---|---|
| Linda | Puñetazo y codo figuran en su lista de IA. Aspecto claramente distinto. Candidata recomendada para probar identidad y una acción propia. | Media |
| Williams | Corre y hace volteretas según la guía de enemigos. Comparte la lista de ataques de IA de Billy en la tabla examinada. Útil como primera prueba visual. | Baja a media |
| Roper | Puñetazo y otros estados de IA propios. La guía lo distingue de Williams por su movimiento. La variedad exacta requiere observar las animaciones. | Media |
| Bolo | Tiene estados de puñetazo y lanzamiento de agarre. Su tamaño obliga a revisar colisiones y plataformas. | Alta |
| Burnov | Puñetazo y agarre tienen estados identificados. Su reaparición exige decidir qué hacer al recibir daño o perder una vida. | Alta |
| Abore | Tiene puñetazo normal y fuerte. La guía describe una embestida de hombro. Su cuerpo grande requiere validación específica. | Alta |
| Chin Taimei | La guía describe volteretas y patadas rápidas. Sus estados de IA necesitan mapearse a controles humanos y comprobarse visualmente. | Alta |
| Ninja | La tabla incluye salto alto y puñetazo. Hay otros estados especiales que necesitarían diseño propio. | Alta |
| Doppelganger | Comparte la tabla de colisiones de Billy y tiene puñetazo, uppercut y un estado de desaparición en su IA. Su parecido limita la variedad visual. | Media a alta |
| Right Arm | Puñetazo y estados de ataque propios. Conviene identificar las poses antes de asignarles nombres o botones. | Media a alta |
| Shadow Warrior | Tiene una tabla de IA propia y estados especiales ligados al jefe final. Su comportamiento por fases encarece la adaptación. | Muy alta |

Las dificultades son estimaciones de ingeniería. Los identificadores y punteros
se pueden consultar con el auditor local. El informe de
[enemigos de la versión NES](https://strategywiki.org/wiki/Double_Dragon_II%3A_The_Revenge_%28NES%29/Enemies)
aporta contexto adicional sobre Williams y Roper.

Se encontraron demostraciones de un [hack con Abobo](https://www.youtube.com/watch?v=SpTEIZA9hXM)
y [otro con Chin Taimei](https://www.youtube.com/watch?v=wLI_KPycMak).
Son indicios visuales de modificaciones en la versión NES. No se verificaron su
código, licencia, región ni funcionamiento en este port. El hack
[Boss Edition](https://retrohackers.net/hack-details.php?id=3055) cambia enemigos
por jefes, con un fallo gráfico reportado. No demuestra selección jugable.
No se incorporaron parches, gráficos ni código de esos proyectos.

## Decisiones comprobadas

- Los identificadores de los jugadores en `$BF/$C0` se mantienen. Usar los
  identificadores de los enemigos como sustitución global también alteraría
  los manejadores de daño, la posesión de armas y la lógica de IA.
- El experimento inicial con `$07F4` perdió la identidad durante la
  inicialización del sonido. La elección persistente se registra en `$0436–39`
  al terminar la selección de jugadores. Los intervalos de la lista de sprites
  ocupan `$043A–41`. Se comprobó la recuperación desde una partida guardada.
- La posición de pantalla resulta ambigua al solaparse dos cuerpos. El código
  observa el generador de sprites del juego y su inversión antes de la
  transferencia. Los gráficos y las paletas se leen de la ROM verificada.
- El nombre «Abobo» se corresponde visualmente con el objeto Bolo `$06`.
  Se descartó Abore `$08` tras comparar la silueta y el vestuario. En la
  misión 3 el juego carga el banco `$46` y el conjunto `$04` para Bolo.
  Al caminar usa el grupo 3 en ambos pies. En la patada el pie elevado usa
  el grupo 1. La captura del enemigo permitió descartar las variantes dorada
  y marrón y conservar las diferencias originales de las dos poses.
- Ninja Boss corresponde al objeto Ninja `$0F`. El estado `$4A` podía
  repetirse sin la IA. La versión jugable usa el avance finito `$47`.
  Los resultados de los seis hitos, los límites de las pruebas y el proceso
  de reproducción están en [la guía técnica](character-select.md).

## Reproducir H0

Desde la raíz del proyecto, con Python y acceso a Internet para obtener las
referencias públicas fijadas. `--fetch` descarga solo archivos ausentes al caché
ignorado y verifica SHA-256. La ROM se lee localmente y no se sube.

```powershell
python -B tools/audit_character_research.py --fetch --rom dd2.nes
python -B tools/test_character_research.py
python -B tools/probe_character_slots.py "build-level-select/Release/Double Dragon II CRT.exe" --rom dd2.nes
```

El tercer comando requiere una compilación Windows existente. Usa un perfil
temporal y un registro de fotogramas. En la compilación local v2.3 se observaron
601 fotogramas, P1 con ID `00`, P2 con ID `01` y un objeto adicional con ID `02`.
La prueba no altera personajes ni demuestra que sean jugables.

La auditoría comparó 57 registros, incluidas 54 entradas de tablas y tres
instrucciones de inicialización. Se verificó también que una alteración en
memoria de un registro de la ROM y un archivo de referencia modificado se
rechazan. La descarga en un caché temporal pasó la comprobación de hashes.
El cotejo cubre esos registros concretos, sin certificar que toda la referencia
sea idéntica a la ROM. Las pruebas de selección, acciones, presentación y
persistencia se ejecutan por separado con el juego compilado.
