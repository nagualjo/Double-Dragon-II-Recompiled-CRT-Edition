# Orden autocontenida WS-01 · Compilación de referencia y traza del cargador

**Responsable** · Codex como Builder. **Estado inicial** · Autorizada por Andrés.

**Raíz para trabajar** · `C:/DD2-MIGRATION/04-DD2-WORK`. **Base observada** · `work/v2.4`, `eb58265aba120628ee863a33fd5e604d4625c745`.

**Propósito** · Producir una referencia intacta, ejecutable y reproducible de DD2 y obtener evidencia del recorrido del mapa hacia la PPU de la misión 1. El segundo resultado debe declarar qué falta para construir un lateral auténtico. [Arquitectura aprobada](widescreen-maestro.md).

## 1. Contexto, límites y checkpoint inicial

Leer [AGENTS.md](../AGENTS.md), [PROGRESS.md](../PROGRESS.md), [README.md](../README.md) y [fixed-controls.md](fixed-controls.md). Verificar rama, HEAD, status, diff, diff staged y gitlinks. Comparar con la base indicada y preservar todo trabajo local. NESRecomp `3bf283f01dbe0de40785bea89d59ab568af5386d` y recomp-ui `93e1bf63504588cdfc6d359813f4f6092cdbd3f9`. En este equipo Git requiere `-c safe.directory=...` por repositorio inspeccionado. Si aplica usar la excepción solo por proceso con las raíces exactas de este encargo.

Usar el dump local USA Rev 1 `dd2.nes` y verificar identidad con el target existente `8a640aef` y la validación del ejecutable. El código y las dependencias de juego son la línea base de este hito. Las escrituras permitidas son documentación de continuidad, entradas de laboratorio, compilaciones nuevas, catálogos temporales y resúmenes locales. Preservar builds, configuración y partidas del operador. Copias de referencia en `C:/DD2-MIGRATION/DD2-WIDESCREEN-STUDY-MARIO` y `C:/DD2-MIGRATION/DD2-WIDESCREEN-STUDY-UPSTREAM`.

## 2. Compilar y fijar la referencia

El equipo inspeccionado tiene Visual Studio 18 Build Tools, CMake 4.5.0 y Python 3.14.5. Mantener x64 y Release. Confirmar que el directorio elegido es nuevo. Si se repite el build conservar el original y asignar un sufijo al nuevo. Usar el SDL del submódulo. El ring se activa para documentar la traza y la paridad con los controles históricos comprueba que esta variante sigue siendo una referencia válida.

```powershell
$root = (Resolve-Path -LiteralPath '.').Path
$rom = (Resolve-Path -LiteralPath 'dd2.nes').Path
$build = Join-Path $root 'build-widescreen-baseline'
cmake -S $root -B $build -G 'Visual Studio 18 2026' -A x64 '-DNESRECOMP_DEBUG_RINGS=ON' "-DDD2_ROM=$rom"
cmake --build $build --config Release --target dd2recomp --parallel 6
$exe = Join-Path $build 'Release/Double Dragon II CRT.exe'
python -B tools/test_fixed_attacks.py $exe --rom $rom
python -B tools/test_level_select.py $exe --rom $rom
```

Detener cada secuencia de shell al primer fallo y conservar logs. Registrar revisión, compilador, generador, flags, huella del ejecutable y ruta de entrada. En un directorio ignorado bajo el build crear un catálogo `mods` vacío propio del laboratorio. Ejecutar 3.000 fotogramas con `route.txt`, `--ram-init zeros`, `--mods-root` aislado, `--hash-out` y captura `--screenshot`. Ejecutar una salida `--present-out` a escala 1 y overscan 0 para comparar con el núcleo, y otra con los defaults reales DD2 del mismo perfil. El hash esperado es el que verifica `tools/test_fixed_attacks.py` después de normalizar saltos de línea. Conservar ambas series si aparece un fallo.

## 3. Capturar la ruta de mapas

1. Usar `route.txt` para línea base y un input derivado de `START` de `tools/test_fixed_attacks.py` para provocar scroll continuo. Ejecutar primero `--scroll-log scroll.tsv --frame-log frames.bin --frame-log-frames A:B` y usar una ventana acotada alrededor del inicio y del primer movimiento de cámara. Guardar la ruta y el rango exacto usados. Si combate inmoviliza la cámara, ajustar inputs naturales. Una fixture diagnóstica opcional puede forzar avance de área según los tests del repo, identificándola como prueba separada.
2. Seleccionar fotogramas con carga de escenario, primer scroll fino y al menos una subida de columna. Repetir la misma ruta con `--trace-frame N --trace-out trace-N.txt` y `--ring-out ring.txt --ring-frames A:B`. Usar archivos separados y comportamiento temporal equivalente. `--frames` debe cubrir el último fotograma indexado. El ring es circular. Si un rango se sobrescribe, cerrar la ejecución cerca del hito y reintentar.
3. Correlacionar area `$0422`, subestado `$0423` como candidato, máscara y scroll por línea, LSB del mapper MMC3, pares de `$2006` y escrituras a `$2007`. Separar patrones/atributos, tabla lógica y destino CIRAM. Identificar la rutina que efectúa el upload, su PC y offset/banco PRG, y rastrear el origen del buffer. Para cada hipótesis indicar qué observación la valida. Comparar cuándo se conocen las columnas con cuándo se dibujan. Repetir al menos en un segundo momento o escena.
4. No inferir ancho de mapa a partir del número de columnas físicas. Registrar el mejor candidato a ancla mundial, longitud o delimitador y sus evidencias. Decidir si lo observado permite ensayar una rutina aislada y qué precondiciones se requieren. Ante formato, límites o banco desconocidos registrar el experimento de seguimiento que falta. No invocar aún una nueva rutina del cartucho desde la aplicación.

## 4. Verificación y entregables

**Aceptación WS-01** · Release Windows x64 del checkout con ring habilitado; test histórico de 3.000 fotogramas y pruebas de ataques y selector aceptadas o bloqueos identificados; un PNG NES 256×240 y una captura pre-CRT válida. Obtener al menos dos observaciones de mapa con rangos, comandos, estado de área, tipo de escritura y origen comprobado o marcado como pendiente. Registrar si los datos del primer tramo bastan para pasar a terreno anticipado. Dejar `PROGRESS.md` y evidencia reproducible por hito. Rutas o capturas sin escena jugable no cuentan como evidencia de scroll.

**Aceptación futura WS-03** · [Matriz C](widescreen-maestro.md#c-requisitos-y-criterios-de-aceptación). En 426×240 a 1× sin recorte ni suavizado, demostrar los 85 píxeles a cada lado dentro del tramo elegible. Registrar un segmento interior continuo que cruza wrap, muestras exactas de los dos laterales antes de su primer avistamiento y su coincidencia al aparecer después en 256 px. Para el margen izquierdo cuando la ruta avance solo a derecha, usar arranque de fixture o ruta de vuelta independiente con la misma posición/época comprobada y etiquetarla. Comparar opacidad y paleta con máscara explícita, y cotejar estado nativo completo Off/On sobre el mismo input. Ejecutar un control de área desconocida y un caso después de cargar. El cableado con bandas pertenece a WS-02 y el terreno anticipado a WS-03.

**Relevo** · Escribir qué se encontró, qué explica las costuras y qué dato sigue en duda. Señalar dónde quedó la build de referencia, qué comandos repetir y qué siguiente hito se puede ejecutar. El checkpoint menciona por separado implementado, verificado, pendiente o bloqueado.

## GIT AUTHORIZATION

- Repositorio `C:/DD2-MIGRATION/04-DD2-WORK`. Rama inicial `work/v2.4`. Lectura de Git y comprobaciones locales autorizadas.
- Crear rama **NO**. Rama nueva autorizada **ninguna**. Commit **NO**. Push **NO**. Remote y rama de destino **ninguno**. Merge, rebase, tag, deploy o publicación **NO**.
- Sin staging de archivos, edición de gitlinks ni operaciones destructivas. Presentar archivos y resultados en el checkpoint. Mantener la ROM, los logs completos, mapas, capturas y estados como artefactos locales ignorados.

## 5. Resultado del Builder · WS-01 verificado

- **Build verificado** · CMake 4.5.0, Visual Studio 18 x64, MSVC 19.52.37029, Release, `NESRECOMP_DEBUG_RINGS=ON`, PPU nativa. Ejecutable `build-widescreen-baseline/Release/Double Dragon II CRT.exe`, SHA-256 `68959c2485b96de33921db443797a7114eba48865263cafccdefed78197117d5`.
- **Referencia verificada** · los 3.000 fotogramas reproducen `ebc9818de85fe6941fb62c98402a09ce47ab05b4efca2f950672c6c2c4dc34e6`, la huella histórica normalizada. Pasaron `test_fixed_attacks.py` y `test_level_select.py`. Captura NES 256×240, pre-CRT por defecto 936×876 y pre-CRT sin recorte a 1× 256×240.
- **Traza inicial verificada** · Misión 1, área 0. En el fotograma 1008, `$FD38` escribe en la tabla lógica `$2000` desde el banco PRG 15. En 1009 y en la fixture de scroll de 1195, las escrituras de `$C720`, `$C727` y siguientes llevan tiles con paso 32 a `$2800`, `$2820` y siguientes. En la fixture, los tiles de la columna lógica `$2812` salen en 1597 y la siguiente ráfaga de atributos a `$2BC0–$2BFF` sale en 1598. El copiador de la ventana `$C000` está en el banco PRG 14. Las trazas también contienen escrituras de pantalla de otras filas, que se mantienen diferenciadas.
- **Ancla candidata verificada dentro de la fixture** · Los 386 fotogramas con cambio de X de las 1.401 muestras en el área coinciden exactamente entre el scroll X capturado y el byte bajo del par `$D0/$D1` del fotograma anterior. Rango observado del par 0–767. En el wrap 1446 se observa `scrollX=0` y cámara 256. Leer `$D0/$D1` del fotograma actual habría adelantado el ancla en más de cien muestras. Esta relación queda validada en la ruta indicada y requiere repetirla en Continue/carga y escenas distintas.
- **Reproducción local** · Desde la raíz, ejecutar `python -B build-widescreen-baseline/ws01-baseline.py` para crear la carpeta nueva de evidencia, `python -B build-widescreen-baseline/ws01-trace.py` para el análisis de la ruta stock y `python -B build-widescreen-baseline/ws01-fixture.py` para la ruta con scroll. El primer script requiere una carpeta `ws01-evidence` nueva. Conservar el dossier existente y usar un directorio recién configurado o adaptar la ruta del harness para repetir. `baseline.json`, `loader-summary.json`, `fixture-summary.json` y logs de los tests contienen la evidencia. La fixture reutiliza `clear_street` de `tools/test_ninja_speed.py` para eliminar el bloqueo por combate. La ruta histórica valida paridad y no desplaza la cámara.
- **Pendiente para WS-03** · Rastrear el productor de datos que alimenta el upload, documentar el mapeo efectivo de CIRAM/CHR, establecer límites y demostrar anticipación con comparación de terreno. El copiador y la fase de cámara ya se localizaron. El formato y el decodificador del mapa siguen sin comprobarse. Se desbloquea WS-02.
