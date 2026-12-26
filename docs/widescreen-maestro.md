# Documento maestro de arquitectura · Widescreen 16:9 para DD2 CRT

**Estado** · Arquitectura aprobada por Andrés. Fase 2 G–L activa.

**Proyecto** · Double Dragon II Recompiled – CRT Edition · Windows x64 · NES USA Rev 1.

**Revisión de trabajo inspeccionada** · `work/v2.4`, `eb58265aba120628ee863a33fd5e604d4625c745`.

**Evidencia actual** · Inspección de código y configuración, contraste entre repositorios y lectura de cabecera iNES. El comportamiento del renderizador y el formato de mapas quedan pendientes de prueba. La orden WS-01 enlazada en el apartado J es la primera entrega ejecutable.

## A. Resumen ejecutivo

Proponemos un **mod experimental optativo de presentación 16:9** que amplíe el escenario lateral de un tramo verificado de la misión 1. Los jugadores, enemigos y objetos siguen existiendo y moviéndose según la simulación actual. Los planos narrativos y las escenas sin datos fiables conservan su composición centrada. El experimento se mide sobre el juego actual con sus mods y cartelas, incluida la transición «Love Is in the Air».

El hallazgo arquitectónico decisivo del estudio de Mario es que el dato reutilizable es **la propiedad mundial verificada de cada columna**, junto con la posición del PPU para el fotograma dibujado. La caché es fiable cuando sabe qué coordenada contiene y cuándo deja de pertenecer a ella. En DD2 la cámara de suavizado trata X como contador de 256 píxeles. El mismo índice de nametable puede representar puntos diferentes del recorrido. Para mostrar terreno lateral antes de visitarlo, hay que identificar su fuente en el cargador del juego.

El segundo hallazgo cambia la integración. Activar `WIDESCREEN` directamente expone opciones que exceden el piloto y el `present()` vigente devuelve `NULL` para una entrada de ancho distinto de 256. La recomendación es **un paquete propio de DD2**, con la geometría de NESRecomp y la composición final en `CycHostExtras.present`. Esto da al Builder un solo lugar para resolver escenario, suavizado, prioridad de sprites, HUD y narrativa.

## B. Investigación y evidencia

### B.1. Copias y revisiones

| Rol | Ruta local | Revisión |
| --- | --- | --- |
| Repositorio de trabajo | `C:/DD2-MIGRATION/04-DD2-WORK` | `eb58265aba120628ee863a33fd5e604d4625c745`, `work/v2.4`, dos commits por delante de su referencia local `origin/main` al inspeccionar. Sin cambios rastreados antes de redactar. Había archivos del operador sin seguimiento. |
| DD2 público, copia descargada para contraste | `C:/DD2-MIGRATION/DD2-WIDESCREEN-STUDY-UPSTREAM` | `f8ed8413e58de7358e8c64eb485da3eeab4c413b`, `main` público. |
| Mario público, copia descargada para el estudio | `C:/DD2-MIGRATION/DD2-WIDESCREEN-STUDY-MARIO` | `235a073b41d9aa35689d2c8170a6a60f2b1376a2`, `master` público. |
| NESRecomp y recomp-ui de DD2 | Submódulos del repositorio de trabajo | `3bf283f01dbe0de40785bea89d59ab568af5386d` y `93e1bf63504588cdfc6d359813f4f6092cdbd3f9`. |
| NESRecomp de Mario | Referencia en su árbol Git | `aaee0e840b280845f63b4e714096579f0eb1c859`. Las APIs utilizadas se contrastaron con las cabeceras de DD2. |

Las copias de estudio son checkouts Git superficiales y selectivos en modo separado de rama. Contienen fuentes y documentación de interés, sin cartuchos ni submódulos descargados. La copia histórica `03-SUPERMARIO-REFERENCE` quedó como referencia previa de otro commit. Los archivos `dd2_extras.c`, `dd2_smooth.c` y `mods/characters.c` coincidieron byte por byte entre el DD2 activo y la copia pública. `CMakeLists.txt`, `game.toml`, `dd2_story_intro.c` y `dd2_story_card.c` difirieron. Preparar las pruebas con el checkout activo y respetar sus assets y cambios locales.

### B.2. Qué hace Mario y qué aprovechamos

| Mecanismo verificado en las fuentes descargadas | Aplicación en DD2 |
| --- | --- |
| `mods/widescreen_plugin.c` conecta el motor con el juego mediante `NES_MOD_CONSTRUCTOR` y `cyc_widescreen_register`. Las preferencias de aspecto, HUD, cámara y enemigos se resuelven en el título. | Adoptar el ciclo reset/activate y la separación de preferencias. El contrato del selector DD2 será optativo y de un único aspecto. |
| `smb_ws_world.c`, `decode()` y `smb_ws_world_update()` ejecutan el parser SMB aislado, crean la caché por coordenada, y mantienen un vínculo pendiente hasta confirmar que la subida de tiles coincide con la columna esperada. La paleta conserva procedencia propia porque los atributos pueden llegar después. El puntero efectivo de datos distingue la sala actual de la siguiente. | Adoptar propiedad, vigencia y observación. Identificar la rutina real y el banco de DD2 antes de cualquier invocación. El parser, el límite de 512 columnas, las direcciones y el terminador de SMB son específicos de SMB. |
| `game_widescreen.c`, `render_camera()` y `render()` alinean el paso nativo con el terreno mediante scroll capturado por PPU. Centran escenas no jugables. Las reglas de límites se alimentan de límites derivados del mapa. | Usar scroll por fila del mismo fotograma y mantener el origen centrado para el piloto. Habilitar bordes anclados solo con límites probados. |
| `smb_ws_actors.c` usa estado residente, colisión por columnas y transferencia a slots del juego. Tiene reglas específicas de plantas, plataformas, grupos y spawners. | Conservar los actores dibujados por DD2. Cualquier vista previa o simulación lateral requerirá un diseño posterior de propiedad, activación y colisiones. |
| Los probes de stock, costuras y cámara controlan el input, comparan RAM y CPU, prueban píxeles del campo nativo y verifican restauración. La prueba de costura compara el error nominal con desplazamientos vecinos. | Reutilizar el método de medición con rutas, referencias y máscaras de DD2. Los resultados de SMB que publica su autor son evidencia de SMB. |

Fuentes fijadas. [Diseño de Mario](https://github.com/mstan/SuperMarioBrosNESRecomp/blob/235a073b41d9aa35689d2c8170a6a60f2b1376a2/docs/WIDESCREEN.md) · [Plugin](https://github.com/mstan/SuperMarioBrosNESRecomp/blob/235a073b41d9aa35689d2c8170a6a60f2b1376a2/mods/widescreen_plugin.c) · [Compositor](https://github.com/mstan/SuperMarioBrosNESRecomp/blob/235a073b41d9aa35689d2c8170a6a60f2b1376a2/src/game_widescreen.c) · [Caché](https://github.com/mstan/SuperMarioBrosNESRecomp/blob/235a073b41d9aa35689d2c8170a6a60f2b1376a2/src/smb_ws_world.c) · [Actores](https://github.com/mstan/SuperMarioBrosNESRecomp/blob/235a073b41d9aa35689d2c8170a6a60f2b1376a2/src/smb_ws_actors.c) · [Probes de stock](https://github.com/mstan/SuperMarioBrosNESRecomp/blob/235a073b41d9aa35689d2c8170a6a60f2b1376a2/tests/custom_widescreen_probe.py) · [Probe de costura](https://github.com/mstan/SuperMarioBrosNESRecomp/blob/235a073b41d9aa35689d2c8170a6a60f2b1376a2/tests/widescreen_seam_probe.py).

### B.3. Particularidades de DD2

| Evidencia comprobada | Implicación |
| --- | --- |
| La cabecera iNES del archivo local `dd2.nes` anuncia mapper 4, bit de mirroring 0, sin four-screen y 128 KiB cada uno de PRG y CHR. El MMC3 admite cambios de mirroring en ejecución mediante su registro `$A000`. | Medir el estado efectivo durante la carga y el scroll. La cabecera permite identificar el mapper. El bit inicial por sí solo no caracteriza todas las escenas. |
| `dd2_extras.c:115–124,674–704` delimita filas de campo a partir de máscaras y scroll, usa muestra por línea, calcula delta X módulo 256 y delta Y módulo 480. El comentario indica que DD2 deja el bit X de nametable sin usar. `s_wx/s_wy` hacen desenvolvimiento para interpolar sprites. | Reutilizar las muestras de PPU. El acumulador de suavizado es relativo y puede reiniciarse. Hace falta un ancla mundial que también funcione tras Continue y load, además de una prueba de wrap y de saltos. |
| El mod de niveles ya usa `$0422` como índice de área. `game.toml` firma el hook de avance en `$94E7`. El selector proyecta nueve misiones a múltiples áreas internas. | Candidato para identificar área. Verificar sincronía, subáreas y reinicios en la misma área. El índice por sí solo no certifica la escena ni establece el origen mundial. |
| `dd2_extras.c:443–581` controla composición nativa, opacidad, orden de sprites, corrección de HUD, introducciones, transiciones y cartelas. En `:511–512` rechaza la salida del motor de ancho distinto de 256. `cyc_render_present()` memoriza un resultado por generación y ancho. | El fallback del motor solo centra el fotograma NES bruto. Para conservar el resultado DD2 y aplicar subfotogramas hay que reutilizar sus capas y darles un punto único de composición. |
| `cyc.cmake:335–387` genera `nesrecomp.widescreen` con feature `default_enabled = true`, aspecto predeterminado Fit y cuatro opciones. `WIDESCREEN_OPTIONS` agrega TOML a ese manifiesto. `cyc_widescreen.c` solicita la modalidad antes de invocar el callback del juego. | Habilitarlo en CMake no expresa el selector propuesto. El comportamiento real por perfil debe comprobarse. La solución propuesta evita depender de cambiar el manifiesto del motor. |
| `cyc_session_frame_end()` avanza la generación de render antes del `frame_end` de DD2. Después de cargar un estado llama a `state_loaded` e invalida la generación del motor. `CycHostExtras.present` se consulta en SDL y en `--present-out`. | La preparación del snapshot del terreno debe preceder a su consumo. SDL y headless deben compartir esa preparación y la misma composición DD2. |
| La geometría del motor usa píxeles cuadrados. Stock es 256×240, 16:9 es 426×240 y 21:9/32:9 son 560/854×240. El límite defensivo de ancho del motor es 864. `CYC_PRESENT_MAX_DIMENSION` admite hasta 8192 por dimensión. | Separar tamaño nativo, ancho lógico nominal, recorte y escala de salida. El nombre comercial «original» conserva el encuadre vigente de DD2. Su relación de aspecto se mide después del recorte. |

Referencias. [DD2 público fijado](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/tree/f8ed8413e58de7358e8c64eb485da3eeab4c413b) · [Selector de misiones](level-select.md) · [Arquitectura DD2](architecture.md) · [NESRecomp fijado](https://github.com/mstan/nesrecomp/tree/3bf283f01dbe0de40785bea89d59ab568af5386d) · [Render del motor](https://github.com/mstan/nesrecomp/blob/3bf283f01dbe0de40785bea89d59ab568af5386d/runner/cyc/cyc_render.c) · [Geometría](https://github.com/mstan/nesrecomp/blob/3bf283f01dbe0de40785bea89d59ab568af5386d/common/nes_video_geometry.h) · [MMC3 y mirroring](https://www.nesdev.org/wiki/MMC3) · [Topología de nametables](https://www.nesdev.org/wiki/Mirroring).

### B.4. Opciones de adquisición de escenario

| Opción | Cobertura y coste | Decisión propuesta |
| --- | --- | --- |
| Muestrear nametables activas | Implementación corta. Las páginas son reutilizadas, los atributos tienen granularidad distinta y el mapeo de patrones puede cambiar por banco. No garantiza 85 px de anticipo. | Instrumentación de línea base y oráculo local, con propiedad demostrada. |
| Caché de columnas observadas | Coste medio. Conserva cambios dinámicos y puede recuperar lo previamente visto. Fracasa en la primera llegada a un lateral aún no cargado. | Usar para validar y superponer cambios confirmados, con época de área. |
| Decodificación anticipada y observación | Coste mayor. Puede reconstruir terreno antes de visitar la columna y arbitrar diferencias dinámicas. Requiere formato, ancla, límites y bancos verificados. | Recomendada. Priorizar reutilizar una rutina nativa acotada en aislamiento si se demuestra su contrato. Si sus escrituras o dependencias exceden la API, evaluar lector host acotado y contrastarlo con la carga real. |

El motor del DD2 activo tiene `cyc_mod_isolate_begin/end`, `cyc_mod_call` y lectura de offset PRG. Eso demuestra disponibilidad de primitivas, sin demostrar que el cargador DD2 pueda invocarse con ellas. En MMC3 se debe identificar **PC + banco/offset PRG**, argumentos, RAM de trabajo, destinos, cambios de mapper e interacción con PPU/IRQ. El visor puede progresar con mapas sintéticos en pruebas mientras se resuelve el acceso verificable al terreno. Una caché retrospectiva, aunque elimine costuras en algunos fotogramas, no satisface por sí sola el objetivo de anticipación. [Contrato de aislamiento del motor](https://github.com/mstan/nesrecomp/blob/3bf283f01dbe0de40785bea89d59ab568af5386d/runner/cyc/cyc_mod.h).

## C. Requisitos y criterios de aceptación

### C.1. Funcionales

- **RF-1.** Windows x64 ofrece un mod local «Widescreen 16:9 (experimental)», apagado en perfiles nuevos. Activación y vuelta a Original durante la sesión por la ruta normal de Mods. Redimensionar la ventana no modifica el ancho lógico seleccionado.
- **RF-2.** El tramo piloto de la misión 1 muestra terreno válido antes de que el PPU lo haya presentado. En un intervalo interior designado se verifican ambos lados de 85 px con escala 1, sin overscan ni suavizado. En límites confirmados se recortan las muestras a la zona válida. Cámara original y centro del paso nativo fijos para este piloto. HUD centrado.
- **RF-3.** P1/P2, enemigos, objetos, ritmo, audio, colisión, ventanas de activación y avance coinciden con el perfil comparable de Original. Los sprites conservan clipping y orden, incluidas las capas de personajes especiales. Una banda de escenario puede estar vacía de actores hasta su activación original.
- **RF-4.** Menús, cartelas, transiciones, mapa sin soporte y carga no validada presentan el resultado DD2 vigente con bandas centradas. No dibujar márgenes cuando el grupo necesario de datos tenga propiedad o paleta incierta. El borde confirmado del mapa se puede rellenar con negro.
- **RF-5.** `--screenshot` conserva imagen NES 256×240. `--present-out` entrega composición pre-CRT. La revisión de CRT y UI se hace con salida SDL, con captura del viewport cuando proceda.

### C.2. No funcionales

- **Paridad.** Baseline intacta, candidato con mod Off y candidato con mod On reciben ROM, RAM inicial, perfiles, inputs y reglas equivalentes. Comparar todos los fotogramas de las rutas acordadas. Usar `--hash-out` para campos nativos y `--frame-log` para aclarar divergencias. Separar metadatos de presentación. Una diferencia de simulación bloquea el piloto hasta identificar su causa. Una diferencia de imagen Original también bloquea, salvo evidencia, explicación y aprobación.
- **Costuras.** Usar pares de muestras mundiales de la misma escena, con color y opacidad de fondo registrados. Comparar en ambos empalmes frente a las referencias de cuando la misma coordenada entra en 256 px. Incluir wrap x255→0, scroll fino de 0 a 7 y cambios de atributos. Una máscara de muestra debe excluir sprites, corte PPU, HUD y transitorios documentados. Requerir muestras suficientes para ambos lados y rechazar errores alineables con ±1 o ±2 px. Informar cobertura y errores sin hacer pasar rutas vacías.
- **Seguridad de memoria.** Verificar ancho, altura, pitch, área y tamaños multiplicados con `size_t` antes del acceso. Incluir escala de 1 a 6, escenas pequeñas, extremos, recarga y dimensiones máximas. Con ASan en el toolchain existente si está disponible, o con test de guardas y canarios si no lo está.
- **Presupuesto provisional.** Para 426×240 a 6×, color ARGB32 y opacidad consumen 18.403.200 bytes (~17,55 MiB). Para 854×240, consumen 36.892.800 bytes (~35,18 MiB). Los bytes de temporales, SDL y GPU se miden aparte. Para 16:9 se proponen hasta 24 MiB de buffers CPU incrementales y p95 de CPU adicional ≤1,7 ms a 60 Hz y ≤0,8 ms en una ruta a 240 Hz con configuración comparable. Separar alta de caché, coste estable, picos y tasa efectiva. Confirmar presupuesto en el equipo identificado antes de aprobar publicación.
- **Cobertura.** Probar scroll, combate, comienzo y final de área en misión 1. Usar una segunda escena vertical, fija o con scroll especial como control de fallback y, si es viable, para ensayar la expansión. Incluir 2P, personaje especial y prioridades, introducción de Abobo y transición «Love Is in the Air», menú y pausa. Comprobar Continue, muerte o reinicio de la misma área, guardado, carga, rewind, fullscreen, ventana y cambio de modo.
- **Reproducibilidad.** Registrar SHA del proyecto y los submódulos, herramienta/generador, identidad del dump verificada localmente contra el target, configuración, comandos, ruta de input, casos cubiertos y evidencia por prueba. Guardar capturas y estados de diagnóstico bajo un `build-widescreen-*` ignorado.

## D. Arquitectura propuesta

### D.1. Integración y responsables

```text
Termina fotograma NES
  └─ dd2_extras.frame_end
       ├─ Estado visual DD2 existente
       ├─ Muestras de PPU y del cargador · snapshot por generación
       └─ Caché de mundo · actualización validada
            ↓
dd2_extras.present(phase)
  ├─ Original → ruta DD2 vigente
  ├─ Escena elegible → terreno lateral + capas DD2
  └─ Fallback → imagen DD2 preparada, centrada
            ↓
SDL y CRT / headless de presentación
```

| Ubicación prevista | Contrato |
| --- | --- |
| `mods/packages/dd2.widescreen/1.0.0/manifest.toml` y módulo de activación asociado | Feature Off por defecto, ID propio, grupo Display, candidato a grupo exclusivo `display-mode`, compatibilidad stock y target del juego, copiando la convención de empaquetado de DD2. Reutilizar reset/activation nativos y `cyc_video_set_mode` para Stock/16:9. Corroborar precedencia con los demás mods. Separar selección de usuario de ancho comprometido por el host. |
| `src/dd2_widescreen.c/.h`, nombres orientativos | Política de escena, geometría, muestreo de márgenes, motivos de fallback. Devuelve una decisión con cobertura/origen y datos aptos para el ciclo de presentación de DD2. Sin escrituras en RAM, mapper, PPU ni temporizadores del juego desde el compositor. |
| `src/dd2_world_view.c/.h` si el piloto confirma una fuente de datos | Adaptador de solo lectura sobre datos locales. Recibe identidad de escena y muestra de cámara. Devuelve datos por coordenada, con validez, procedencia, época, información de tile/paleta y generación de CHR. Acota límites y lecturas y representa explícitamente la ausencia de datos. Para hechos dinámicos, solo promoción de observaciones con propiedad confirmada. |
| `src/dd2_extras.c` | Dueño de la presentación. Mantiene la ruta Stock y comparte preparación, escenas y sprites. En DD2 ancho toma la imagen NES de `cyc_frame_argb()` con pitch 256 cuando ya se ha comprobado el estado de vídeo. Evita recorrer `cyc_render_present()` para obtener un buffer ancho y luego reinterpretarlo como fotograma 256. La ruta de consola puede devolver el fallback propio durante un cambio transitorio de modo. |
| `CMakeLists.txt`, `tools/`, `docs/` | Registrar fuentes con `HOST_EXTRAS`, empaquetar con el patrón actual de Mods y añadir solo el diagnóstico/test necesario. Cambios de `game.toml` dependen de evidencia de PRG, firma y observación del cargador. Los gitlinks quedan fijados durante el piloto. |

Razón de la integración. El callback `CycWidescreen.apply` y `cyc_render_set_compositor` son buenos puntos de extensión para títulos con un render final generado una vez por fotograma. La variante recomendada para DD2 presenta subfotogramas con fase y afecta capas que pertenecen a `dd2_extras`. Se reutiliza el manejo de vídeo de NESRecomp y su CRT de ventana, con un único compositor de DD2. El paquete general serviría para un prototipo de geometría aislado, a costa de los formatos expuestos y de la salida cruda en fallback.

### D.2. Coordenadas, autoría de cada píxel y recorte

- **Nativa.** `[0,256)×[0,240)`, PPU por scanline. `origin_world(y)` es el origen del campo para la fila y la época correspondiente, expresado en coordenadas de mundo tras comprobar el ancla. El HUD y las escenas fijas usan coordenadas de pantalla.
- **Lienzo lógico.** A 1×, `W=426`, `H=240`, `native_x0=(W-256)/2=85`. En una fila ampliable y con centro fijo, `world_x=origin_world(y)+logical_x-native_x0`. Para anchuras posteriores mantener orígenes y márgenes calculados. Tratar `[left,right)` como límites exclusivos, sin leer fuera. Aplicar la transformación vertical verificada por fila o hacer fallback si la escena incluye scroll o cambio de tabla que aún no se ha modelado.
- **Salida.** Con recorte efectivo de DD2 `H'=240-top-bottom`, calcular `W'` con el mismo redondeo par aplicado a `H'×16/9`. Centrar la ventana recortada sobre el lienzo y aplicar la escala uniforme `k`. Con el recorte vertical estándar 8/10 y suavizado Off, la salida lógica es 394×222 a 1×. El overscan izquierdo/derecho nativo protege de garbage PPU en las uniones, por lo que solo se reemplaza con fondo de propiedad confirmada. Los sprites conservan la política de clipping nativa. Si una combinación deja ancho/cobertura insuficiente, centrar el resultado stock completo. Probar recortes asimétricos sin mover el origen de referencia ni estirar personajes.
- **Suavizado.** Usar los mismos `fx/fy`, fase y precisión que DD2 en la geometría del campo. `char_draw` recibe origen, pitch, clip y opacidad correctos. Mantener las semánticas de «solo escenario» y «escenario y personajes». Sin suavizado, el centro visible debe coincidir con DD2 Stock al mismo recorte y configuración, excluyendo solo píxeles designados de overscan. Un prototipo puede exigir 1× y smooth Off para aislar el fenómeno. El piloto integrado debe superar la matriz con suavizado antes de pasar a uso normal.
- **HUD, narrativa y cámara.** HUD centrado y estable. Pantallas completas pasan por la composición DD2 existente, con su recorte y escala antes de centrarse. Aplicar correctamente el ancho y origen del plano a las cartelas superpuestas. La cámara anclada al nivel se reserva para una decisión posterior. Requiere conservar el centro nativo dentro del lienzo y publicar su origen real a cualquier ruta que lo consuma.

### D.3. Vida de los datos y fallos

`SceneKey` conceptual combina identidad de área, identidad efectiva de mapa si se descubre y época de activación. `FrameView` contiene generación, filas válidas, scroll capturado, ancla mundial, límites, identidad de bancos/paleta necesarios y geometría comprometida. Separar snapshot de caché. La preparación se publica una vez por fotograma y la presentación consume datos coherentes aunque dibuje varias fases. No cambiar `present_from_snapshot` de DD2 como parte del piloto.

Invalidar en power-on, reset, carga/rewind, cambio de mapa, muerte/reinicio de la misma área, desactivación y cualquier discontinuidad que rompa el ancla. Un cambio de ancho invalida geometría y capacidad de salida. Una columna deja de ser utilizable cuando se encola una reutilización física y solo vuelve a ser válida al demostrar su nueva identidad. Conservar paleta por procedencia cuando sus escrituras llegan en otro lote. El estado auxiliar se reconstruye, con fallback hasta que el ancla y las columnas vuelvan a estar confirmadas. Los estados existentes deben cargar sin registros panorámicos añadidos. Registrar un motivo de fallback por cambio de estado y contadores, evitando spam por fotograma.

### D.4. Gates técnicos para el relevo

Esta secuencia define lo que aprobaría el Arquitecto en cada revisión. Duraciones relativas y rutas de código son orientativas hasta que exista la orden del Builder.

| Gate | Evidencia exigida antes de seguir |
| --- | --- |
| **G0 · Continuidad y línea base** · corto | Leer [AGENTS.md](../AGENTS.md), [PROGRESS.md](../PROGRESS.md) y [README.md](../README.md). Identificar raíz, rama, diff staged/unstaged, submódulos y archivos del operador. La continuidad ya existe, se documenta el nuevo checkpoint en `PROGRESS.md`. Usar un build Release separado y un catálogo/perfil temporal. Identificar si el preset usado por CI es viable en el equipo. Verificar el baseline antes de tocar el render. |
| **G1 · Caracterización y cableado** · medio | Distinguir las capturas NES y host. Aislar Stock y On con la misma ruta. Probar primero el fallback y el encuadre, además de persistencia de preferencia y cambio en vivo. Obtener trazas acotadas de carga inicial, scroll fino, wrap y transición. Confirmar modo de mirroring y patrón de actualización de la PPU, identidad de mapa, ancla y límites. |
| **G2 · Prueba de escenario** · mayor, riesgo principal | Probar una zona continua de misión 1 con un corredor interior de ancho mínimo 426 y con ruta capaz de revelar después las columnas adelantadas. Considerar una segunda zona con scroll distinto como control. Validar que la fuente reconstruye terreno antes del primer avistamiento. Registrar coincidencias tile/atributo/paleta/CHR y opacidad frente a la referencia. Si no se puede demostrar propiedad o anticipación, detener la ampliación, preservar Stock y entregar la evidencia que falta. |
| **G3 · Integración DD2 y validación** · mayor | Integrar escala, fase, orden de sprites, overscan, narrativa y CRT. Superar la matriz C y las pruebas existentes, incluida persistencia y fallback de estados/escenas. Documentar tramo exacto y límites de soporte. Elevar propuesta separada si se pretende ampliar misiones, formatos u operación online. |

Para G1 y G2, aprovechar `--scroll-log`, `--frame-log`, `--ring-out` y `--trace-out`. Si la compilación de desarrollo lo requiere, el motor admite `-DNESRECOMP_DEBUG_RINGS=ON`. Delimitar fotogramas. Cruzar de forma secuencial (1) campos de scroll y máscaras por scanline, (2) últimas escrituras de scroll y mapper, (3) pares `$2006/$2007`, VRAM y atributos, (4) PC y banco del productor del buffer y (5) entrada y avance de área. Simular la propiedad de columnas en escenarios sintéticos antes de confiar en eventos reales. En un mismo establecimiento de área, probar un cambio de tiles estático frente a una actualización transitoria. En caso de discrepancia entre el decodificador y una columna observada, distinguir desalineación, reloj de paleta, banco CHR y tile dinámico con la evidencia correspondiente.

Usar perfiles de prueba separados para aislar mod Off/On. Los nombres y formatos se obtienen de la ayuda del ejecutable convenido y de `cyc_host.c`. Las siguientes llamadas están verificadas en las firmas de los scripts. Su ejecución pertenece a la fase aprobada.

```powershell
python -B tools/test_fixed_attacks.py $candidateExe --rom $rom
python -B tools/test_level_select.py $candidateExe --rom $rom
python -B tools/test_character_frames.py $candidateExe --rom $rom
python -B tools/test_character_pairs.py $candidateExe --rom $rom --edges
python -B tools/test_story_menu.py $candidateExe --rom $rom
python -B tools/test_story_runtime.py $candidateExe $storyFixtureExe --rom $rom
```

`test_story_runtime.py` requiere una compilación fixture de perfiles para el segundo argumento. Su entrada CMake es `DD2_STORY_PROFILES`. Confirmar el fixture en el script antes de configurar. Para comparar Off/On con otros mods, repetir con catálogos temporales equivalentes y variar solo la feature de widescreen. Los scripts existentes pueden construir o sustituir su propio catálogo. El test nuevo debe ejercer explícitamente On. Cubrir arranque y toggles con un perfil limpio y con uno preexistente, sin reutilizar partidas del operador.

## E. Stack y costes

- **C, CMake, NESRecomp fijado y SDL/recomp-ui vigentes.** El motor y las fuentes de presentación ya ofrecen los puntos de extensión. MSVC x64 es el generador de referencia de CI y hay builds existentes de Ninja. Confirmar compilador, versiones y ruta del generador al iniciar. Se localizaron CMake y Python 3.14.
- **Python para pruebas y análisis de capturas.** Reutilizar lectores, harness headless y utilidades de imagen que ya usa el proyecto. Los fixtures nuevos contienen rutas de input o datos sintéticos propios. Capturas crudas, dumps, partidas, mapas extraídos y archivos generados se quedan como evidencia local ignorada.
- **Licencia.** Los dos proyectos de aplicación indican PolyForm Noncommercial 1.0.0. Estudiamos patrones de Mario y proponemos código DD2 propio sobre el motor ya integrado. Revisar avisos y licencia de cada dependencia si posteriormente se reutiliza texto o código. El flujo propuesto usa software y equipo existentes y no requiere API, servicio de pago ni modificaciones de sistema. [Licencia de Mario](https://github.com/mstan/SuperMarioBrosNESRecomp/blob/235a073b41d9aa35689d2c8170a6a60f2b1376a2/LICENSE) · [Licencia de DD2](../LICENSE) · [Texto de PolyForm](https://polyformproject.org/licenses/noncommercial/1.0.0).

## F. Decisiones para aprobación

| Decisión propuesta | Motivo y consecuencia |
| --- | --- |
| **ADR-WS-01 · Presentación DD2 de ancho variable** | Paquete propio local, Off/16:9. Reusar vídeo del motor y conservar la composición en HostExtras. El motor y la lógica de juego conservan sus puntos de operación actuales. Permite preservar narrativa y suavizado y reduce el cambio inicial a DD2. |
| **ADR-WS-02 · Escenario por coordenadas con propiedad verificada** | Probar decodificación anticipada más observación y actualización acotada. Exige una inversión de investigación en el cargador y evita repetir datos de una nametable reciclada. Go/no-go determinado por evidencia de anticipación en misión 1. |
| **ADR-WS-03 · Cámara centrada y HUD a pantalla** | Centro nativo estable, bandas en límites sin terreno, HUD centrado, actores nativos y fallback DD2. La cámara anclada puede mostrar mejor el extremo del nivel y requiere límites exactos y un contrato de origen para el host. |
| **ADR-WS-04 · Estado derivado y publicación limitada** | La caché se reconstruye y puede mostrar fallback temporal tras una carga. No se exige cobertura global. Fit, 21:9, 32:9, actores laterales y modalidad online se aprueban tras su propia validación. |

**Alcance aprobado** · misión 1, 16:9 optativo, cámara/HUD centrados, actores dentro de sus reglas originales y el gate de anticipación. La Fase 2 y la orden WS-01 documentan los pasos, la rama de trabajo y la autorización Git. El alcance ejecutable y las operaciones Git se rigen por cada orden y por AGENTS.md.

**Checkpoint** · Propuesta estudiada, fuentes descargadas y revisiones contrastadas. Pendientes la línea base ejecutada, la traza del cargador y las pruebas panorámicas. El análisis documental siguió la instrucción del repositorio de no compilar ni ejecutar el juego en esta etapa. Para el siguiente agente, comenzar por [PROGRESS.md](../PROGRESS.md) y por la revisión del apartado F.

---

# Fase 2 · Planificación e implementación aprobadas

Andrés aprobó la arquitectura de la Fase 1 y encargó a Codex implementar el mod como Builder. Los checkpoints se cierran con evidencia antes de avanzar al siguiente hito. La cobertura del piloto y la viabilidad del cargador siguen sujetas a comprobación.

## G. Roadmap

| Hito | Dependencia | Resultado verificable |
| --- | --- | --- |
| **WS-01 · Línea base y traza del cargador** | Checkout actual y ROM local compatible | Build Windows x64 Release independiente, paridad con la huella histórica de 3.000 fotogramas, capturas NES y pre-CRT, identificación de escrituras de mapa y del contexto PRG en misión 1. Dossier de evidencia y decisión de continuidad. |
| **WS-02 · Selector y fallback DD2** | Línea base reproducible de WS-01 | Package optativo local Off/16:9. DD2 presenta stock y 16:9 con fallback centrado y conserva narrativa y preferencias. Prueba de cambio en vivo, captura por las dos rutas y equivalencia del estado. El resultado es infraestructura de presentación. |
| **WS-03 · Terreno anticipado en misión 1** | WS-02 y origen, límites y procedencia de columnas demostrados | Reconstrucción en un tramo interior que observe ambos laterales y el wrap. Validación contra el terreno cuando emerge en el fotograma NES. Probar el arranque, una vuelta a la misma área y un caso de fallback. |
| **WS-04 · Integración y auditoría del piloto** | WS-03 | Validar CRT Fast, suavizado, HUD, prioridad de sprites, intro/transición Abobo, 2P, guardado y carga, rewind, cambio de modo, redimensionado y presupuesto de CPU/memoria. Cerrar alcance exacto y resultados por configuración. |

El Builder puede avanzar en selector y fallback cuando exista baseline fiable. La rama funcional de visualización del terreno necesita evidencia suficiente del cargador antes de implementar el decodificador. Si una prueba descubre una discrepancia, registrar el caso mínimo, diagnosticarlo y repetir la prueba afectada antes de aceptar el hito.

## H. Especificación de interfaz

- En **Escape → Mods → Display**, una opción local llamada **Widescreen 16:9 (experimental)**. Off en perfil nuevo, selección persistente deliberada, sin subselector de aspecto. Al aplicar, la geometría cambia en el punto seguro del motor. El menú y su navegación conservan el patrón de DD2.
- Mantener el foco en la selección y preservar resolución de ventana, fullscreen, CRT, configuración de entrada y preferencias de otros mods. Una escena sin respaldo utiliza el fallback centrado con el recorte y escala DD2 vigentes. La opción sigue seleccionada mientras dure esa escena.
- Describir el alcance verificable en la ficha del mod y distinguir escenario ampliado de actores fuera del área nativa. Los motivos técnicos de fallback pertenecen al diagnóstico optativo. La pantalla puede capturarse por la ruta de ventana y la prueba de comparación usa la salida pre-CRT.

## I. Documentación y continuidad

- [AGENTS.md](../AGENTS.md) contiene la política permanente del repositorio y [PROGRESS.md](../PROGRESS.md) el estado operativo. El arranque de cada hito coteja ambos con la rama, el gitlink, el diff y los resultados existentes. Cuando termine o se interrumpa, registrar estado, artefactos, pruebas, limitaciones y siguiente acción en `PROGRESS.md`.
- Este documento contiene las decisiones ADR-WS-01 a ADR-WS-04 y los requisitos transversales. La orden de cada hito contiene sus pasos, ámbito y permisos. Las observaciones de cámara y cargador pueden incorporarse aquí si son breves y repetibles.
- Mantener los artefactos reproducibles en `build-widescreen-*`, ignorados por Git. Registrar nombres, tamaños, huellas de diagnóstico o resúmenes, sin adjuntar ROM, capturas o volcados al repositorio. Distinguir prueba natural de fixture instrumentado y ejecución Windows real de prueba SDL con driver dummy.

## J. Órdenes para el Builder

**Primera orden ejecutada** · [WS-01 · Compilación de referencia y traza del cargador](widescreen-builder-ws01.md). Puede ejecutarse sin esta conversación. La primera orden se limita al diagnóstico y al checkpoint. El Builder es Codex, por encargo de Andrés. Antes de iniciar WS-02, formalizar su alcance en el checkpoint del hito anterior y seguir las restricciones Git del repositorio.

## K. Riesgos y mitigaciones

| Riesgo | Respuesta |
| --- | --- |
| Comparar con un ejecutable de otra revisión o un perfil con mods distintos | Recompilar el checkout verificado en un directorio nuevo. Guardar huellas de la ruta y del ejecutable y aislar el catálogo. |
| Atribuir una escritura VRAM al decodificador a partir del PC del copiador | Identificar lote, buffer productor, escena, fase y mapeo PRG. Repetir con carga inicial y scroll. Etiquetar hipótesis cuando falte una observación. |
| Confundir área lógica con época, o una página CIRAM con mundo | Confirmar ancla y cambios de identidad. Invalidar al morir, continuar, cambiar de área, cargar o perder continuidad. |
| Mezclar selección del mod con video comprometido o perder el estado visual | Usar la frontera de aplicación del motor y la composición DD2 para fallback. Cubrir toggles, menú, narrativa y salida pre-CRT antes de integrar terreno. |
| Declarar coincidencia usando una ruta vacía o sin aparición posterior | Medir la cobertura y exigir ambos laterales, wrap, control de desplazamiento y comparación posterior de coordenadas reales. |
| Introducir un cambio de motor, licencias o simulación fuera del alcance | Escalar con evidencia y alternativas. Mantener las observaciones y tests dentro de DD2 y su entorno local. |

## L. Recomendación final aprobada

Empezar por WS-01 en Windows x64 y conservar ese ejecutable como referencia intacta. Demostrar de dónde sale el terreno antes de ampliar el campo. La aceptación final exige anticipación por ambos lados en el tramo piloto, equivalencia de simulación y una salida segura en el resto de escenas. WS-04 documentará qué modos están efectivamente verificados.

## Registro de implementación y verificación

| Hito | Estado | Evidencia |
| --- | --- | --- |
| WS-01 | Verificado | [Orden y resultados](widescreen-builder-ws01.md#5-resultado-del-builder--ws-01-verificado). Referencia Windows x64 y huella histórica de 3.000 fotogramas. |
| WS-02 | Verificado | `tools/test_widescreen_fallback.py` comprueba paridad Original/16:9, resolución, encuadre, intro de Abobo, activación en SDL y persistencia. |
| WS-03 | Verificado en misión 1, área 0 | `tools/test_widescreen_pilot.py` compara ambos laterales con el PPU por coordenada mundial en el wrap X=256. Resultado de 11.900 muestras a la izquierda y 11.491 a la derecha, cero diferencias fuera de las cajas de sprites de referencia. El futuro terreno derecho aparece antes del primer avistamiento en la captura nativa. |
| WS-04 | Piloto integrado | El test anterior también cubre escala, overscan, suavizado, paridad 2P, fallback de misión 3 y carga desde un estado Original. Ventana SDL en Windows con OpenGL y CRT Fast, captura local y resize a 1280×720 con ancho lógico fijo. Informes detallados de rendimiento y regresiones en el checkpoint. |

### Evidencia del cargador para mantener el piloto

Traza del productor en 1193 y 1595–1596 y del consumidor en 1195, 1597 y 1598. En misión 1, `$C280/$C285` leen el puntero de fila, `$C28E` lee el tile indexado por columna y `$C290` escribe el buffer que consume la subida `$C720` y sus entradas contiguas. Los bancos PRG 0/1 dan la correspondencia en las cuatro páginas. Comparación contra 33.075 tiles de CIRAM en las ventanas interiores de la fixture. Los 168 atributos muestreados coincidieron con sus tablas de paleta, capturadas en lotes separados. El código acota la decodificación a 24 filas, cuatro páginas y el PRG verificado. [API del guard de PRG del motor](https://github.com/mstan/nesrecomp/blob/3bf283f01dbe0de40785bea89d59ab568af5386d/runner/cyc/hw.h).

En cada fotograma elegible, `dd2_extras` sincroniza el scroll capturado con la cámara del fotograma anterior y rechaza discontinuidades. `dd2_world_view` coteja el mapa con el fondo exacto nativo antes de usar la tabla de patrones y la paleta activa. Genera solo las franjas laterales. El resultado DD2 del centro conserva sus sprites y HUD. Al salir de la escena, activar otra modalidad o cargar una partida se mantiene el fallback hasta que haya una muestra coherente. La prueba de restauración comprueba la primera imagen centrada y una imagen posterior idéntica a la ejecución continua.

### Uso del candidato local

Compilación Windows x64 Release en `build-widescreen-candidate/Release`. Mantener el ejecutable con `mods/packages`, assets y DLL del build. Seleccionar **Escape → Mods → Display → Widescreen 16:9 (experimental)**. La ampliación se limita al área 0 de misión 1 cuando la muestra visual coincide con el terreno decodificado. La referencia intacta es `build-widescreen-baseline/Release`. Permanece como piloto local y los formatos ultrapanorámicos y el alcance de otras áreas requieren validación posterior.

### Auditoría al pausar

Las dos pruebas específicas, los 3.000 fotogramas y la comprobación CRT de Windows pasaron. `test_character_pairs.py --edges` reproduce el mismo fallo de OAM del Ninja en referencia y en el candidato. No se confirmó fullscreen con el harness oculto, que conserva las dimensiones del drawable al presionar F11 y detuvo la prueba antes de rewind. La carga de un estado Original por la ruta de guardado convencional sí pasó.

En la sesión CRT Fast de 1280×720, a ritmo NES se midió p95 de tiempo de host de 5,64 ms en Original y 8,28 ms en 16:9. A 240 imágenes/s, Original dibujó 453 subfotogramas y 16:9 dibujó 330 en la misma ventana de 151 fotogramas, con p95 de tiempo de dibujo de 2,59 y 4,90 ms respectivamente. El candidato conserva el ritmo de la máquina en las comprobaciones de estado. El objetivo de alta frecuencia queda pendiente de optimización y de una medición que separe el compositor del costo de CRT y subida de textura. La superficie ARGB de 16:9 a 6× representa hasta 14,04 MiB de CPU, más una caché de tiles y atributos de 3.264 bytes.

Punto de reanudación en [PROGRESS.md](../PROGRESS.md).

## Revisión del piloto tras la prueba humana

**Estado** · Andrés confirmó el dibujo de ambos laterales en la compilación de pruebas. Sigue pendiente la aceptación visual en movimiento. Las comparaciones anteriores de coordenadas, paleta y paridad se conservan como evidencia puntual. La prueba humana cubrió juego continuo y reveló casos que esas comparaciones no medían.

### Observaciones registradas

| ID | Resultado de la prueba humana | Clasificación y alcance |
| --- | --- | --- |
| WS-F01 | Los márgenes nuevos parpadean cuando P1 avanza y desplaza la cámara. | Defecto reproducido por el operador. Causa reproducida y corrección verificada en clips cortos. Corrección confirmada por Andrés en una partida posterior. |
| WS-F02 | Los enemigos no se ven en el terreno añadido. Entran de golpe al alcanzar el borde original. | El piloto usa los sprites y la activación originales. La continuidad visual de enemigos se incorpora como hito posterior a la estabilización del terreno. |
| WS-F03 | P1 permanece dentro del marco original aunque haya terreno visible en las bandas nuevas. | El piloto amplía la presentación y conserva el campo de movimiento original. El objetivo ampliado es que P1 pueda utilizar el espacio visible donde las reglas y el mapa lo permitan. Requiere validar cámara, colisiones y límites de combate. |

El operador reportó la compilación de pruebas. Ajustes de vídeo, tramo exacto y duración no registrados. Conservar este reporte como prueba humana. Una captura estática, una fixture con enemigos suprimidos o el paso de la prueba de paridad no cierran estas observaciones.

### Prioridad para la reanudación

| Hito de seguimiento | Decisión y prueba corta del Builder | Aceptación humana |
| --- | --- | --- |
| **WS-04a · Estabilidad del terreno** | Reproducir un desplazamiento corto de misión 1. Registrar únicamente las transiciones entre extensión y fallback, con el motivo y la generación de cuadro. Cotejar el ancla RAM/PPU, validez del campo, CHR, paleta y primera muestra discrepante. Comparar la secuencia en coordenadas de mundo a ambos lados de una costura. | Jugar un tramo con desplazamiento sostenido, paradas y cambios de dirección donde se permitan. Revisar CRT y suavizado usados al detectar el problema. Las bandas no deben alternar con negro dentro de una escena elegible. Verificar que una transición real recupere la presentación segura. |
| **WS-05 · Enemigos en el área visible** | Identificar una clase ordinaria y distinguir cuándo se carga, cuándo el juego genera su metasprite y cuándo la cámara nativa la recorta. Preferir observar el metasprite antes del recorte si el actor ya existe. Si aún no existe, evaluar una previsualización fiel con posición mundial y traspaso en el fotograma de activación nativa. Medir identidad, posición y continuidad de una aparición. | Jugar la llegada a un encuentro. Debe verse la entrada antes del borde original, sin duplicados, salto de posición ni daño invisible. Comprobar que jefes, puertas y bloqueos conservan el inicio previsto. |
| **WS-06 · Región jugable para P1** | Trazar un punto donde P1 queda limitado. Identificar si manda el límite del mapa, de cámara, de colisión o del encuentro. Probar primero una proyección panorámica anclada a los límites del área con posición mundial de P1 y origen nativo explícitos. Si el objetivo requiere que P1 recorra coordenadas que la simulación todavía no admite, proponer un cambio delimitado de simulación y colisiones para un tramo de misión 1. | Verificar que P1 pueda entrar y salir de la región nueva donde el suelo sea válido. Probar paredes, bordes, puertas y un encuentro con cámara bloqueada. Confirmar que Original conserva sus reglas y que un actor visible y alcanzable tenga colisión coherente. |

En WS-04a, la lectura de código aporta una primera hipótesis. `dd2_widescreen_compose()` prepara las bandas negras y `dd2_world_view_expand()` solo dibuja si acepta el fotograma completo. Un desacuerdo de cámara, patrón o una sola muestra de color puede dejar las dos bandas negras durante ese fotograma. Medir qué condición cambia en la ruta que parpadea antes de intervenir. Si se confirma, dar continuidad a las columnas o regiones que mantienen identidad mundial verificada, con datos coherentes de la misma época. Un framebuffer antiguo perdería alineación con el scroll. La carga, el cambio de área y los datos sin procedencia fiable conservan su mecanismo de fallback.

El plan conserva el alcance de los ADR originales como referencia del piloto. Las decisiones nuevas distinguen posición de cámara, visibilidad del actor y activación de la simulación. Una ampliación de colisiones, activación de enemigos, temporización de combates o límites del jugador requiere evidencia puntual y una actualización de la arquitectura aprobada. Una previsualización puede preservar la temporización nativa. Para la entrega jugable, cualquier actor que P1 pueda alcanzar debe entrar a tiempo en un estado interactivo coherente. La secuencia de trabajo es WS-04a, WS-05 y WS-06. Fullscreen, rewind y el ajuste de 240 imágenes/s siguen pendientes y quedan en segundo plano frente al parpadeo.

### Referencias de arquitectura contrastadas

- **Mega Man X Recompiled.** Copia selectiva en `C:/DD2-MIGRATION/DD2-WIDESCREEN-STUDY-MEGAMANX`, commit `9fa008b09370e05bd13eccb57ec92ca8bd776844`. Su compositor combina cámara mundial y fase del raster. Registra metasprites antes del recorte del OAM y conserva coordenadas firmadas. La ampliación de spawn, las cámaras de arena y la propiedad de gráficos se gestionan explícitamente. Aplicar esa separación de responsabilidades a DD2. Los hooks y el formato PPU/OAM de SNES son específicos de su motor. [Diseño del renderer](https://github.com/mstan/MegaManXSNESRecomp/blob/9fa008b09370e05bd13eccb57ec92ca8bd776844/docs/custom-renderer-spike.md)
- **Mega Man 2 NESRecomp.** Copia selectiva en `C:/DD2-MIGRATION/DD2-WIDESCREEN-STUDY-MEGAMAN2`, commit `af3be0da17f7b1072d8be26a369d5425ab92dfb1`. Es el paralelo más cercano en NESRecomp. Selecciona el modo de escena con señales del juego, ancla la cámara ancha al tramo, mantiene el modo de activación original con una previsualización que desaparece al aparecer el actor real y trata por separado el recorte, los slots, los marcadores y los bloqueos de cámara al ampliar la activación. Priorizar esta referencia para WS-04a y WS-05. [Diseño de widescreen](https://github.com/mstan/MegaMan2NESRecomp/blob/af3be0da17f7b1072d8be26a369d5425ab92dfb1/docs/WIDESCREEN.md)
- **Super Mario Bros. NESRecomp y Super Mario World Recomp.** El primero demuestra cómo verificar las dos uniones durante scroll con la fase PPU y cómo traspasar un actor residente a un slot nativo. El segundo documenta comparación de zonas interiores de terreno y anticipación regulada de spawn más allá del área visible. Usar las técnicas de observación con casos breves de DD2 y tratar los objetos especiales por separado. [Widescreen de Mario NES](https://github.com/mstan/SuperMarioBrosNESRecomp/blob/235a073b41d9aa35689d2c8170a6a60f2b1376a2/docs/WIDESCREEN.md) · [Render adaptativo de Mario World](https://github.com/mstan/SuperMarioWorldRecomp/blob/main/docs/adaptive-renderer.md)

### Nueva política de pruebas para este proyecto

El Arquitecto y Builder preparan y ejecutan el mínimo automático que pueda demostrar el efecto del cambio o descartarlo. Normalmente consiste en un build incremental, un clip determinista desde un checkpoint y una comparación de Original en la zona afectada. Usar `--present-out` pre-CRT para aislar el compositor y guardar solo la salida diagnóstica necesaria. Repetir el caso fallido tras cada corrección. Las pruebas largas existentes permanecen disponibles como referencia y se ejecutan bajo petición o en la validación humana acordada.

El operador realiza las partidas, pruebas prolongadas, validación visual con CRT, fullscreen y rewind reales, recorridos multiplataforma si corresponden y combinaciones extensas de personajes y encuentros. Entregarle el build, el menú que debe activar, la escena y un criterio observable. Registrar en `PROGRESS.md` el resultado humano recibido y conservar la distinción entre implementado, verificado con una prueba corta y aprobado por el operador. Fullscreen y rewind con ejecución larga se transfieren al operador. Esta distribución sustituye el reparto implícito de la matriz anterior para los próximos hitos.

### Resultado WS-04a y entrada a WS-05

**WS-F01 corregido en el candidato local.** La exigencia de igualdad entre el byte bajo de la cámara RAM anterior y el scroll capturado descartaba el fotograma mientras el PPU mantenía el desplazamiento. De los 25 fotogramas afectados tras el arranque, 24 tenían RAM adelantada dos píxeles y uno la tenía adelantada un píxel. Ahora se usa el scroll capturado como referencia espacial y la cámara RAM como ancla mundial. La corrección usa el desplazamiento modular más próximo y descarta saltos fuera de la tolerancia. El render mantiene los filtros de área, plano y coherencia visual.

Verificación local. Cuatro clips de 52 fotogramas desde checkpoints cortos, cero bandas negras después de la revalidación inicial. Centro idéntico píxel a píxel y misma traza de simulación en los 208 fotogramas. El caso breve `tools/test_widescreen_pilot.py <exe> --scroll-continuity` comprueba los fotogramas antes afectados, incluidos 1418 y 1426. Diez imágenes pre-CRT con overscan, suavizado y escala predeterminados mantuvieron ambas bandas. Andrés confirmó la corrección en juego continuo.

**WS-F02 · alcance del siguiente prototipo.** Con una ruta natural de misión 1 sin eliminar enemigos, el slot 3 de tipo `$02` ya estaba activo en los fotogramas útiles 1027–1043. Su X mundial era 271 en 1027 y 256 en 1043, con cámara X=0. Entró en la región de 256 píxeles en 1044, en X=254. El ensamblador pasó por `$E81B` y `$E847` para ese slot en 1031, 1033 y 1045. Esta evidencia permite acotar un primer caso de dibujo de actor existente. Aislar la captura de posiciones y piezas antes del recorte, con banco/firma verificados, y dibujar el margen con el mismo origen que el terreno. Identificar las piezas que ya cubre OAM y preservar la prioridad. Punto de aceptación corto: comprobar el mismo slot a ambos lados de X=256 sin duplicados y con idéntica simulación. Los actores aún no creados necesitan su propia evidencia y propuesta de previsualización.

**Artefactos.** `build-widescreen-ws04a/before-checked/summary.json`, `corrected/summary.json`, el clip `normal-video` y `ws05-census/sprite-gates-offscreen.json`. La compilación anterior está en `reported.exe` bajo el mismo directorio de evidencia. Estado vigente y enlace al candidato en [PROGRESS.md](../PROGRESS.md).

### Resultado WS-05 y preparación de WS-06

**WS-F01 aceptado por el operador.** Andrés confirmó que el parpadeo desapareció jugando con la compilación WS-04a.

**Primera entrada de WS-F02 aceptada por el operador.** Andrés confirmó que el primer enemigo ya entra de forma continua desde el margen derecho.

**WS-F02 implementado para el primer tipo de enemigo activo de misión 1.** `dd2_wide_sprites` observa el lote antes de que `$EAB4` aplique el recorte horizontal. El motor valida la firma y el observador comprueba el banco. Conserva el tile y los atributos que el ensamblador nativo ya preparó, la X firmada y el Y calculado con el mismo recorte. Publica únicamente el lote terminado al pasar por la DMA de OAM. El compositor pinta sus piezas solo en los márgenes sobre mapa válido y concilia el desplazamiento de Character Glide cuando identifica una pieza nativa del mismo actor. Las piezas que tocan el centro conservan la composición y la prioridad nativas. Se invalida la lista al cambiar la configuración, cargar partida o perder una generación coherente.

El clip determinista desde el fotograma 1027 contiene 26 imágenes. En 1032 el enemigo aparece en la banda derecha, antes de entrar en el marco de 256 píxeles. La misma presentación cubre el cruce y deja el centro exacto píxel a píxel. OAM nativo y traza de simulación son idénticos al build WS-04a. Se obtuvo también una captura pre-CRT con recorte, escala y suavizado de fábrica a 1560×876. Evidencias en `build-widescreen-ws05/before`, `after-final`, `comparison.json` y `normal-video/enemigo-en-margen.png`. La ruta comparada usa slots 2 y 3 del tipo `$02` en área 0, y el cruce observado fue por la derecha. La aparición de los demás tipos y la previsualización de actores aún no activados conservan su propio alcance pendiente.

**WS-06 preparado mediante relectura de la traza.** Con el mando sostenido a la derecha y la fixture de terreno sin combate, P1 se mantiene en X=1006 y la cámara nativa en X=767 en las muestras 2200, 2280, 2360 y 2440. Para la región validada de 1024 píxeles y un lienzo de 426, la vista centrada comienza en 682 y sitúa a P1 en X=324. Si se limita el origen de la vista a 598, el mismo P1 queda en X=408. Esa prueba de geometría justifica un prototipo visual de cámara anclada antes de tocar movimiento. El caso controlado no determina qué rutina detiene al jugador en partida natural. Verificar cámara bloqueada, suelo y colisiones antes de plantear un cambio a la simulación.

### Resultado WS-06 con cámara anclada

El piloto ancla horizontalmente la vista panorámica al terreno validado del área 0 de misión 1. El origen parte de la cámara reconstruida a partir del PPU y se limita al tramo de 1024 píxeles. El plano nativo se desplaza junto con P1 y sirve de referencia para las piezas de enemigos de WS-05. El recorte y el suavizado intervienen en ese cálculo. Si el suavizado alcanza el borde, el plano nativo recortado sigue cabiendo entero. El HUD permanece centrado y las escenas que no pasan la comprobación conservan la presentación centrada.

**Verificación breve.** Con escala 1 y en el extremo derecho, la vista de 426 píxeles comienza en X=598. En el fotograma 2200 del recorrido controlado, P1 sigue en X=1006 con cámara nativa X=767. En pantalla pasa de X=324 con la vista centrada a X=408 con la vista anclada, dentro de la franja añadida. Se comprobó la posición del plano y el HUD también con recorte, suavizado y escala 4 a 1560×876. Original y el modo panorámico produjeron los mismos registros de simulación y la misma captura nativa. En el extremo izquierdo, el clip natural 1032–1053 conservó la entrada del primer enemigo tras trasladar el plano y mantuvo idénticos el OAM, la traza de simulación y el HUD frente a WS-05.

**Validación humana pendiente.** Con la compilación candidata y Widescreen 16:9 activado, recorrer los extremos de la calle y comprobar el desplazamiento de P1 sobre suelo existente, las colisiones y la cámara durante un encuentro. Este prototipo mantiene las reglas de movimiento, colisión y activación del juego. El recorrido automatizado del extremo derecho controla los enemigos para aislar el terreno. La evidencia está en `build-widescreen-ws06/verification.json` y sus capturas. El checkpoint y la compilación se indican en [PROGRESS.md](../PROGRESS.md).
