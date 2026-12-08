# Double Dragon II Recompiled – CRT Edition

<p align="center">
  <img src="assets/images/dd2-cartucho.gif" alt="Cartucho de Double Dragon II: The Revenge" width="391">
</p>

Un port nativo para PC de *Double Dragon II: The Revenge* (NES, USA Rev 1), creado con [NESRecomp](https://github.com/mstan/nesrecomp). El programa 6502 del juego se recompila estáticamente a C; el backend de NESRecomp, con precisión de ciclo, aporta el hardware de NES que lo rodea.

**Repositorio:** <https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition>

> **La ROM no está incluida.** Debes aportar una copia de *Double Dragon II: The Revenge* (USA, Rev 1).nes obtenida legalmente. Consulta [Requisito de ROM](#requisito-de-rom).

| Elemento | Detalle |
|---|---|
| Juego | *Double Dragon II: The Revenge* (NES, USA Rev 1) |
| Motor | NESRecomp: recompilación estática de 6502 con un modelo de hardware de NES con precisión de ciclo |
| Jugadores | 2, local |
| Frecuencia de la máquina | NTSC, 60,0988 Hz |
| Presentación | 120, 180 o 240 imágenes/s opcionales; suavizado; shaders CRT |
| Plataforma | Windows x64 (validado) |
| Licencia | PolyForm Noncommercial License 1.0.0 |
| ROM | Necesaria para compilar y jugar; no incluida |

## Qué es esto

*Double Dragon II Recompiled – CRT Edition* ejecuta en un PC el propio programa del juego de NES. En tiempo de compilación, NESRecomp traduce las instrucciones 6502 de la ROM a C nativo que reproduce la actividad del bus de cada ciclo de CPU. En tiempo de ejecución, el código de PPU, APU, mapper, DMA y entrada de NESRecomp, con precisión de ciclo, aporta el resto de la consola. Esto es recompilación estática, no un port del código fuente ni un emulador de ROM genérico.

CRT Edition añade una capa de presentación en el host: suavizado de cámara, character glide, imágenes adicionales entre fotogramas de la máquina, correcciones de sprites y HUD, recorte de bordes y shaders CRT GLSL. Estas funciones solo afectan a la imagen mostrada. No parchean la ROM ni modifican la lógica del juego.

La máquina NES sigue corriendo a su frecuencia NTSC nativa de 60,0988 fotogramas por segundo. **Pictures per second** es una frecuencia de presentación: a 240 imágenes/s, el host presenta unas tres imágenes adicionales entre fotogramas de la máquina. No hace que el juego vaya más rápido.

| Capa | Responsabilidad |
|---|---|
| Juego recompilado | Las instrucciones 6502 de la ROM, traducidas a C nativo |
| Hardware de NES | Modelos de PPU, APU, mapper, DMA y entrada con precisión de ciclo |
| Extras de presentación | Suavizado de cámara, character glide, imágenes adicionales, correcciones de sprites/HUD/recorte (solo presentación) |
| Shaders CRT | GLSL de una sola pasada aplicado después de componer la imagen de NES (solo presentación) |

## Requisito de ROM

No se incluye ninguna ROM. Para compilar y jugar, debes aportar una copia de *Double Dragon II: The Revenge* para NES, USA Rev 1, obtenida legalmente.

- La compilación requiere la ROM en el momento de configurar. La ruta predeterminada es `dd2.nes` en la raíz del repositorio; `-DDD2_ROM=/path/to/rom.nes` selecciona otro archivo.
- Se necesita la misma copia en tiempo de ejecución. El launcher verifica la imagen seleccionada y rechaza **PLAY** si no coincide con la compilación.
- Otras regiones y revisiones no son compatibles con este port.

## Características

### Movimiento suave

- **Camera smoothing** suaviza el escenario entre los pasos de cámara del juego. Los modos son **Off**, **Scenery only** (predeterminado) y **Scenery and characters**.
- **Character glide** mueve a Billy, Jimmy y los enemigos entre las posiciones de 30 Hz del juego. Nunca los dibuja por delante del juego y se queda como máximo una actualización de 30 Hz por detrás; los golpes y las poses aparecen cuando el juego los activa. Character glide también dibuja todos los sprites, así que elimina el parpadeo por sí solo.
- **Pictures per second** ofrece 60 (off), 120, 180 o 240 imágenes por segundo del host. Las imágenes adicionales mueven la cámara y los personajes por fracciones de píxel. Esto es solo presentación; la frecuencia de la máquina NES no cambia.

### Imagen más limpia

- **No sprite flicker** dibuja todos los sprites en cada fotograma en un orden fijo, en lugar del límite de ocho por línea de la NES. La fila se fuerza a On y queda deshabilitada mientras Character glide está activado.
- **Steady HUD line** evita que la muesca negra sobre el HUD tiemble.
- **Edge crop** oculta los bordes de pantalla donde la NES dibuja basura de scroll. Los presets son **Off**, **Standard** (8 px arriba y a los lados, 10 px abajo; predeterminado), **More** (12 px) y **Custom** mediante `config.ini`.

### Shaders CRT

La fila **Settings → Display → Shader** del launcher lista cuatro presets GLSL de una sola pasada copiados desde `assets/shaders`:

<p align="center">
  <img src="assets/images/launcher-display.jpg" alt="Launcher de Double Dragon II CRT, página de ajustes Display" width="900">
</p>

*La página **Settings → Display** del launcher elige el shader, el modo de pantalla completa, la escala entera y VSync. Los cuatro presets de la tabla se aplican sobre la imagen del juego.*

| Etiqueta del launcher | Archivo | Aspecto |
|---|---|---|
| Crt Fast | `crt-fast.glslp` | Scanlines rápidas, máscara RGB y un poco de brillo; muestreo nearest del origen |
| Crt Soft | `crt-soft.glslp` | Desenfoque de fósforo más amplio, scanlines suaves y un tono cálido |
| Crt Warm | `crt-warm.glslp` | Sangrado de croma estilo composite con un punto blanco cálido |
| Crt Sharp | `crt-sharp.glslp` | Píxeles duros, scanlines finas de alto contraste y una máscara fina |

La selección se guarda en `config.ini` bajo `[Display] Shader` y se restaura en arranques posteriores. **None** (el valor predeterminado) usa la ruta de presentación SDL normal. Si falta un preset, o el renderizador no tiene OpenGL 3.3 de escritorio, se usa la salida SDL. Las capturas y las superposiciones del menú no se filtran.

### Calidad de vida

- Navegador de save states de doce ranuras (**F7**) y navegador de rewind (**F8**).
- Dos jugadores locales; las asignaciones de teclado y mando se configuran en el launcher.
- Pantalla completa, escala entera, VSync y control de volumen.
- Menú en juego para los ajustes de presentación de DD2, además de las secciones Graphics, Audio, Controls y System de NESRecomp.

## Primer arranque

1. Inicia el ejecutable:

   ```powershell
   & ".\Double Dragon II CRT.exe"
   ```

2. El launcher se abre en el Dashboard. Si no hay ninguna ROM en caché, selecciona tu copia USA Rev 1. El launcher verifica la imagen y rechaza **PLAY** si no coincide.
3. Abre **Settings → Display** y elige un **Shader**. **None** es el valor predeterminado; los presets incluidos se listan en [Shaders CRT](#shaders-crt). **Browse** selecciona un archivo `.glsl` o `.glslp` personalizado, **Folder** abre `assets/shaders` y **Clear** vuelve a **None**.
4. Pulsa **PLAY**.

La selección de shader se guarda en `config.ini` bajo `[Display] Shader` y se restaura en arranques posteriores. No está disponible en el menú en juego.

Los ajustes se guardan en `config.ini` junto al ejecutable. Los save states se guardan en `saves` junto al ejecutable, y los presets de shaders se copian a `assets/shaders` a su lado.

## Ajustes en juego

Abre el menú en juego con **Escape** o el botón de hombro derecho del mando (**RB**). Las filas de DD2 aparecen en **Smooth scrolling** y **Picture**; NESRecomp añade **Graphics**, **Audio**, **Controls** y **System**.

<p align="center">
  <img src="assets/images/runtime-menu.jpg" alt="Menú en juego de Double Dragon II CRT, página Smooth scrolling" width="900">
</p>

*El menú en juego se abre con **Escape** o **RB**. Su página **Smooth scrolling** contiene Camera smoothing, Character glide y Pictures per second; la captura muestra 240 imágenes/s.*

| Sección | Fila | Predeterminado | Opciones y efecto |
|---|---|---|---|
| Smooth scrolling | Camera smoothing | Scenery only | Off, Scenery only, Scenery and characters |
| Smooth scrolling | Character glide | On | Desliza los personajes entre las posiciones de 30 Hz; también dibuja todos los sprites |
| Smooth scrolling | Pictures per second | 60 (off) | 60, 120, 180 o 240 imágenes por segundo del host |
| Picture | No sprite flicker | On | Dibuja todos los sprites en un orden fijo; se fuerza a On mientras Character glide está activado |
| Picture | Steady HUD line | On | Evita que la muesca negra sobre el HUD tiemble |
| Picture | Edge crop | Standard | Off, Standard, More, Custom (config.ini) |

Los cambios se aplican al instante y se guardan bajo `[Game]` en `config.ini`. Para un recorte personalizado, define `OverscanTop`, `OverscanBottom`, `OverscanLeft` y `OverscanRight`.

## Controles

Estos son los valores predeterminados. Reasígnalos en la página **Controller** del launcher.

| Acción | Teclado | Mando |
|---|---|---|
| Mover | Flechas | D-pad o stick izquierdo |
| A | Z | A |
| B | X | X |
| Select | `\` | Back |
| Start | Enter | Start |
| Menú en juego | Escape | RB |
| Navegador de save state | F7 | Back + L3 |
| Navegador de rewind | F8 | Back + R3 |
| Avance rápido (mantener) | Tab | RT |
| Pantalla completa | F11 | — |
| Captura | F12 | — |

El jugador 2 no tiene teclas asignadas por defecto. Conecta un segundo mando o asigna teclas en el launcher. El modo para 2 jugadores de la pantalla de título usa la entrada asignada al segundo jugador.

## Opciones de línea de comandos

Puedes pasar una ruta de ROM como primer argumento que no sea una opción; sin ella, el launcher usa su ruta en caché o seleccionas una imagen en el Dashboard. La imagen se verifica antes de jugar. Estas opciones se aplican a una sola ejecución y no se escriben de vuelta en `config.ini`:

| Opción | Efecto |
|---|---|
| `--smooth <0-2>` | Suavizado de cámara: 0 off, 1 scenery only, 2 scenery and characters |
| `--char-smooth <0-1>` | Character glide |
| `--present-rate <N>` | Imágenes por segundo del host; 0 presenta una por fotograma de la máquina |
| `--present-scale <K>` | Escala interna de la imagen, 1–6 (predeterminado 4) |
| `--no-sprite-limit <0-1>` | Dibuja los sprites que descarta el límite de ocho por línea |
| `--hud-split-fix <0-1>` | Línea HUD estable |
| `--overscan <T,B,L,R>` | Recorta píxeles arriba, abajo, izquierda y derecha |
| `--smooth-margin <N>` | Margen de suavizado en píxeles, 1–12 (predeterminado 3) |
| `--smooth-ease <0-1>` | Suaviza la entrada y salida de velocidad de la cámara |
| `--scroll-log <FILE>` | Registro de diagnóstico del scroll del escenario y la extensión de los sprites |
| `--oam-log <FILE>` | Registro de diagnóstico de las 64 entradas de sprites del fotograma |
| `--scroll-line <N>` | Línea del escenario muestreada por el registro de scroll (predeterminado 100) |

## Compilar desde el código fuente

Compila el juego desde el código fuente como se describe a continuación.

### Requisitos previos

| Requisito | Notas |
|---|---|
| Git | Un clon con soporte de submódulos |
| CMake | 3.20 o posterior |
| Python | 3.11 o posterior; lo usan los scripts del recompilador en tiempo de compilación |
| Compilador | C11 y C++17; validado con llvm-mingw Clang 23.1.4 (x64, UCRT) |
| Herramienta de compilación | Ninja (validado) u otro generador de CMake |
| SDL2 | Incluido en `nesrecomp/runner/external/SDL2` para las compilaciones de Windows; paquete de desarrollo del sistema en otros casos |

### Windows x64 (validado)

Desde PowerShell, en el directorio que contendrá el clon:

```powershell
git clone --recursive https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition.git
cd Double-Dragon-II-Recompiled-CRT-Edition
Copy-Item C:\path\to\dd2.nes .\dd2.nes
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Para mantener la ROM en otro lugar, pasa su ruta al configurar:

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DDD2_ROM="C:\path\to\dd2.nes"
```

El ejecutable se genera en `build\Double Dragon II CRT.exe`. La primera configuración ejecuta el recompilador y puede tardar; las compilaciones posteriores reutilizan las fuentes generadas. La compilación copia `assets/shaders` y las DLLs de tiempo de ejecución necesarias junto al ejecutable.

Si clonaste sin `--recursive`, inicializa los submódulos antes de configurar:

```powershell
git submodule update --init --recursive
```

La compilación actual de Windows se validó con CMake 4.5, Ninja 1.13.2 y llvm-mingw Clang 23.1.4 (UCRT, x86_64). Otros compiladores y generadores pueden funcionar, pero no están validados aquí.

### Opcional: código de RAM totalmente nativo

El juego copia un pequeño bloque de código en RAM en tiempo de ejecución. Sin `capture.txt`, ese bloque se ejecuta en el intérprete integrado de NESRecomp. CMake detecta `capture.txt` automáticamente si está presente. La cabecera de `tools/capture.sh` muestra una receta de compilación y captura sin interfaz para shells POSIX. El juego funciona correctamente de ambas formas.

## Estado de las plataformas

| Plataforma | Estado |
|---|---|
| Windows x64 | Compilación y tiempo de ejecución validados |
| Linux | Existen archivos de compilación y rutas POSIX, pero la compilación y la ejecución en Linux de este port no están validadas |
| macOS | No validado para este port |

La compilación de Windows es el objetivo compatible y probado. El motor y el launcher conservan sus propias rutas de plataforma, pero eso no implica soporte para este port.

## Cómo funciona

Los extras de presentación están en `src/dd2_extras.c` y `src/dd2_smooth.c` y usan la interfaz `HOST_EXTRAS` de NESRecomp:

- El suavizado de cámara lee el scroll por línea de la PPU, sigue su velocidad a lo largo de ciclos completos de los ritmos de scroll irregulares de DD2 (2,2,3,1 caminando; 3,1,2 corriendo) y redibuja solo el escenario en la posición suavizada.
- Character glide lee la lista de sprites en un orden fijo, la divide en personajes, los empareja fotograma a fotograma y los dibuja hasta una actualización de 30 Hz por detrás del juego.
- Con una frecuencia de imágenes superior a 60, el host solicita imágenes entre fotogramas de la máquina y las dibuja a escala interna 4x por defecto, de modo que un paso puede ser una fracción de un píxel de NES.
- Los shaders CRT son GLSL de una sola pasada que se aplica después de componer la imagen de NES. Nunca tocan el estado de la máquina ni la salida de capturas sin filtrar.

`notes.txt` recoge las mediciones de tiempos que sirvieron de base para el trabajo de suavizado.

## Licencia

El código original y los presets de shaders de este repositorio se distribuyen bajo la [PolyForm Noncommercial License 1.0.0](LICENSE). Es una licencia source-available, no una licencia de código abierto de la OSI. Permite el uso, la modificación y la distribución no comerciales según sus términos; el uso comercial no está licenciado. Las redistribuciones deben incluir los términos de la licencia y el aviso requerido (Required Notice) de [NOTICE](NOTICE).

NESRecomp también se distribuye bajo PolyForm Noncommercial 1.0.0; recomp-ui bajo MIT. Otros componentes de terceros tienen sus propias licencias. Consulta `nesrecomp/`, `recomp-ui/` y sus archivos de licencia. La ROM del juego y los recursos del juego no forman parte de este proyecto.

## Agradecimientos

- **Matthew Stanley ([mstan](https://github.com/mstan))** creó [NESRecomp](https://github.com/mstan/nesrecomp), el motor de recompilación estática y backend NES con precisión de ciclo sobre el que se basa este port, y [recomp-ui](https://github.com/mstan/recomp-ui), la interfaz del launcher. Este repositorio fija el submódulo oficial `nesrecomp` en `3bf283f` y `recomp-ui` en `93e1bf6`; se aplican sus licencias.
- **gabbycat4** creó [DD2Recomp](https://github.com/gabbycat4/DD2Recomp), el proyecto original de recompilación de Double Dragon II en el que se basa este fork.

Gracias a ambos.

## Créditos

- *Double Dragon II: The Revenge* fue desarrollado por Technōs Japan. Double Dragon y las marcas relacionadas pertenecen a sus respectivos propietarios.
- Este es un proyecto fan no oficial, sin relación ni respaldo de los titulares de los derechos.
