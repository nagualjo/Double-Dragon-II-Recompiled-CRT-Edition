# PROGRESS.md

## 3WW Mode · Rama experimental

- La opción **Mods → Gameplay → 3WW Mode** triplica las apariciones de 55 encuentros repetibles, incluidas nueve oleadas con puertas. Conserva los guiones de los dobles y del Shadow Warrior.
- El piloto pasó de 3 a 9 Williams con un jugador y de 4 a 12 con dos. Se completó la primera oleada cooperativa en 16:9 con entradas de mando. El motor conserva dos puestos de enemigo simultáneos y el mod repite los registros de aparición en dos refuerzos.
- La regresión recorrió los 55 encuentros con bajas simuladas. También pasaron el menú y su persistencia, la carga a mitad de un refuerzo, los ataques fijos y la referencia de 3.000 fotogramas de Original.
- Preview 1 tiene un perfil de distribución reproducible para Windows x64 con 3WW, Widescreen, CRT Fast y la ruta de Abobo. [Notas de lanzamiento](packaging/RELEASE_NOTES_3WW_PREVIEW.md) · [Receta del ZIP](docs/3ww-mode.md#compilación-experimental-de-windows).
- Continue restauró la misión 6, a Abobo y sus vidas con 3WW activo. Quedan por probar en una partida completa el equilibrio entre oleadas, las transiciones y el primer combate tras Continue. Aumentar el número simultáneo requiere ampliar el modelo de actores. [Diseño, direcciones y pruebas de 3WW](docs/3ww-mode.md).

## Documentación técnica del proyecto

El [README principal](README.md) abre con una captura real de Widescreen y una sola descarga hacia la última publicación que marca GitHub. Las dos guías explican el primer arranque, el perfil público, los mods, los controles y la compilación. Se revisaron los enlaces internos y la portada en escritorio y móvil.

Quedaron revisadas las once etapas del [índice técnico](docs/hitos/README.md), desde la primera ruta recompilada hasta la verificación de Widescreen. La última documenta cómo se aisló el salto de tamaño de la ventana al cambiar el volumen y cómo se retomó la prueba con los informes de ambos ejecutables. [Continuidad y verificación](docs/hitos/continuidad-y-verificacion.md).

La siguiente tarea de implementación de Widescreen figura en `build-widescreen-automation/checkpoint.md`. Quedan la revisión en CRT físico y la partida continua hasta los créditos. [Candidato y pruebas pendientes](#pendiente-de-verificación).

## Widescreen 16:9 · Estado actual

Widescreen se activa desde **Escape → Mods → Display → Widescreen 16:9 (experimental)**. La actualización Xbox usa el ejecutable `364faf98` y el perfil de Preview 1. El ZIP de Windows x64 tiene SHA-256 `d5f810306fad0858d36b1f2da26399b488802d69d3049c617a82b9de6b96c621`. [Notas de la actualización](packaging/RELEASE_NOTES_WIDESCREEN_XBOX.md) · [Candidato local y pruebas pendientes](#pendiente-de-verificación) · [Guía maestra y cobertura por misión](docs/widescreen-maestro.md#cobertura-de-la-ampliación).

- **Widescreen 16:9 v1.0.** El README principal documenta el mod en español e inglés. La primera compilación pública para Windows x64, Preview 1, prepara Widescreen 16:9, pantalla completa sin bordes y CRT Fast. Billy abre la partida y Widescreen es el único mod activo. El arranque desde una extracción limpia verificó el catálogo, la imagen panorámica, el shader y la ausencia de datos del cartucho en el ZIP. [Publicación](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/releases/tag/widescreen-preview-1) · [Anuncio](packaging/RELEASE_NOTES_WIDESCREEN_PREVIEW_1.md).
- **Regresión de Preview 1.** El ejecutable publicado pasó 1.280 fotogramas comparados con Original en las dos puertas de la misión 1, las tres subidas de la misión 2 y el ascensor de la misión 4. Coincidieron la traza nativa, el HUD y el centro fuera de las uniones. El ascensor mostró terreno lateral en 513 fotogramas y conservó los márgenes negros durante los 128 en que el hueco carece de terreno compatible. En Windows, 19 muestras conservaron la misma composición con CRT Fast y con el shader desactivado. También pasaron F11, la referencia breve de 2P y la recuperación de un guardado de Original. [Resultados y método](docs/widescreen-maestro.md#verificación-de-preview-1).
- **2P local en ambos bordes.** Los Williams entraron desde la derecha y los dos jugadores completaron la primera oleada con pulsaciones de mando. Dos Roper cruzaron desde la izquierda en una escena preparada. P1 y P2 lanzaron al enemigo hacia ambos bordes. Pasaron 272 fotogramas de vuelo y caída con el HUD y la traza de Original iguales, cuatro muestras de CRT Fast en Windows y la referencia de 3.000 fotogramas de Original. [Hitos, alcance y comandos](docs/widescreen-maestro.md#prueba-2p-en-ambos-bordes).
- **Compatibilidad de 16:9.** Pasaron ataques fijos con ambos mandos, los nueve arranques del selector de nivel y los seis luchadores en tres parejas. Story Routes conservó centradas las cartelas de la introducción de Abobo y sus dos transiciones, y recuperó el panorama al entrar a la misión 2. Pasó también una prueba conjunta de los cuatro mods con Abobo y Linda. [Hitos, alcance y evidencia](docs/widescreen-maestro.md#compatibilidad-de-169-con-otros-mods).
- **Restricción local de Widescreen en LAN.** Una variante de prueba Windows x64 conectó dos procesos y mantuvo ambos en 256 × 240. La fila del mod apareció deshabilitada durante la sesión. Las preferencias de cada jugador se conservaron y el anfitrión recuperó 426 × 240 al volver al juego local. Preview 1 se compiló para juego local. [Compilación, informe y capturas](docs/widescreen-maestro.md#admisión-lan-en-la-variante-de-prueba).
- **Estados, Continue y modo de pantalla.** Pasaron seis cargas cruzadas entre Original y 16:9 durante la escalera y el ascensor, con 144 fotogramas de RAM idéntica. El primer fotograma coincidió con el control de carga en el mismo modo y, desde el segundo, la imagen repitió la reproducción continua. Pasaron Continue en la mansión, el rewind del ascensor a través de un cruce de piso y la conmutación desde pausa. [Resultados y método](docs/widescreen-maestro.md#recuperación-de-estados-y-cambio-de-modo).
- **Sprites y armas en la unión.** El bumerán de Undersea Base cruzó desde el margen al plano nativo y conservó la traza de Original. El Roper de la calle repitió los 14 fotogramas de la unión con cámara en movimiento y un máximo de 7 píxeles por fotograma a escala 4×. Coincidió la prioridad en 960 muestras del solapamiento entre Williams y Roper. [Pruebas de cruces y prioridad](docs/widescreen-maestro.md#cruces-de-sprites-y-armas).
- **Entradas laterales de la mansión.** Pasaron los 326 fotogramas de Right Arm y Chin. Los sprites salieron por las puertas del guion y el panorama, el HUD y las trazas se mantuvieron estables. Pasó también la ruta de mando hasta Trap Room con 1.298 fotogramas de traza idéntica. Se verificaron 75 capturas centradas en las cinco salas siguientes. [Pruebas de la mansión](docs/widescreen-maestro.md#entradas-guionizadas-de-la-mansión).
- **Agarre al primer Roper de la derecha.** Se reprodujo el recorte de la misión 1 con P1 en X=494. El mod recupera a Roper y las partes de la pose que cruzan el borde, con los gráficos y la paleta del luchador seleccionado. La corrección recuperó píxeles en 33 fotogramas por luchador con Billy y Abobo. Coincidieron con el agarre de referencia en el centro y con la traza nativa de Original. También pasó con CRT Fast, suavizado y recorte a 4×. [Diseño y prueba del agarre](docs/widescreen-maestro.md#agarre-del-primer-roper-en-la-calle).
- **Lanzamientos.** Cinco reproducciones con Billy y Abobo en las misiones 1 y 4 recuperaron las piezas del enemigo en 240 fotogramas de margen. Se probaron ambos bordes, los dos huecos de enemigo, la caída y una recarga a mitad del vuelo. La traza nativa coincidió con la referencia anterior. [Diseño y pruebas de los lanzamientos](docs/widescreen-maestro.md#lanzamientos-en-los-márgenes).
- **Misiones 1 y 2.** Andrés aprobó la calle y sus primeras oleadas, las correcciones de unión y la bajada del helipuerto con CRT. Los hitos previos verificaron las tres escaleras de la misión 1. La compilación integrada repitió las pruebas de las dos puertas y la azotea, las tres subidas y la llegada al helipuerto, además de 69 fotogramas idénticos de la bajada aprobada. Las pruebas de los recorridos están en `build-widescreen-mission1-doors/evidence/` y `build-widescreen-heliport-ascent/evidence/`.
- **Enemigos en las escaleras de la misión 2.** El compositor sincroniza las piezas de cada enemigo con la altura del fondo mostrado. En pruebas controladas a 4× sobre las dos subidas, el salto máximo respecto del muro bajó de 4 a 1 px para los Roper y de 4 a 2 px para los Williams. Pasaron las dos capturas con CRT Fast, 404 fotogramas de las subidas y los 69 de la bajada aprobada. [Diseño y evidencia](docs/widescreen-maestro.md#estabilidad-de-los-enemigos-al-subir).
- **Misiones 3, 4 y 7.** La prueba integrada confirmó el encuadre centrado del helicóptero, del recorrido de las cintas de Undersea Base desde la bajada hasta la puerta de salida y de las cinco salas de Trap Room. La regresión del primer ascensor de Undersea Base comprobó 642 fotogramas de los dos cruces de piso y la salida panorámica. En Preview 1, el interior y la cartela siguieron centrados hasta abrir el panorama de Undersea Base en el fotograma 6044. Coincidieron 4.939 fotogramas de traza hasta la aparición de Roper y pasaron tres muestras de CRT Fast. [Prueba de la transición](docs/widescreen-maestro.md#verificación-de-preview-1).
- **Misiones 5, 6, 8 y 9.** La prueba integrada mantuvo los márgenes y el HUD en 1.651 fotogramas de Forest of Death, 823 de Mansion of Terror, 497 del pasillo de The Double Illusion y 487 de la arena final. Las trazas coincidieron con Original, al igual que el centro muestreado fuera del recorte NES con la interpolación de personajes desactivada. La regresión completa anterior al ajuste del agarre reúne 12.029 fotogramas de presentación en 27 reproducciones. Su informe está en `build-widescreen-throws/evidence/continuation-verification.json`.
- **Segundo tramo de Mansion of Terror.** Quedó unido en una sola reproducción desde un estado posterior al combate hasta Trap Room, con solo entradas de mando. Se corrigieron dos plataformas que hacían volver al encuadre centrado en 254 fotogramas. Tras el cambio pasaron los 923 fotogramas jugables, y la traza de los 1.298 fotogramas hasta la carga de Trap Room fue idéntica en Original y 16:9. El tramo también pasó en CRT Fast con retroceso y conmutación de pantalla completa en una ventana oculta de Windows.
- **Salida de Forest of Death.** La reproducción desde antes de la máquina, con vida y posiciones nativas durante los combates, cargó Mansion of Terror. Original y 16:9 coincidieron en 4.016 fotogramas de traza. La presentación centrada se comprobó durante la llegada a la cubierta y en los 2.803 fotogramas hasta la salida. Preview 1 repitió el tramo y la entrada a la mansión con 4.796 fotogramas de traza idéntica. La ampliación recuperó el terreno en 7334 y pasaron tres muestras de CRT Fast. [Prueba de Preview 1](docs/widescreen-maestro.md#verificación-de-preview-1).
- **Oleadas.** Las primeras oleadas de Roper y Linda terminaron con solo entradas de mando, tanto en Original como en 16:9. El bumerán de Roper cruza el margen. Las entradas de Right Arm y Chin en la mansión conservan su comportamiento nativo.
- **Piso inferior de The Double Illusion.** Se amplió la bajada y el pasillo inferior hasta X=767. Se verificaron 444 fotogramas de la transición y 301 del desplazamiento hacia el extremo derecho, con HUD estable y sin pérdidas de los márgenes. La comparación anterior al ajuste de los Ninja cubrió 3.456 fotogramas con solo entradas de mando y trazas idénticas en ambos modos. CRT Fast conservó el lienzo de 426 × 240 durante el rewind del fotograma 2398 al 2393.
- **Ninja de la oleada 16.** Los dos Ninja y sus reemplazos nacen fuera del panorama izquierdo, en X=582 y 558. Antes, la primera silueta aparecía a 121 px del borde. Ahora se ve desde el primer píxel a 1× y a 4× con suavizado. Los dos cruzaron la unión y la reproducción con mando completó la oleada. [Prueba y límites de la corrección](docs/widescreen-maestro.md#entrada-de-los-ninja-en-the-double-illusion).
- **Cruces 2 → 3 y 4 → 5 en Preview 1.** Se verificaron el despegue y el interior del helicóptero en 1.836 fotogramas de traza. En la salida de las cintas coincidieron 1.364 fotogramas hasta la aparición prevista de Linda. El bosque recuperó el panorama en el fotograma 3071. Pasaron cuatro muestras con CRT Fast en Windows. [Resultados](docs/widescreen-maestro.md#verificación-de-preview-1).
- **Cruces 1 → 2 y 7 → 8 en Preview 1.** Burnov cayó con entradas de mando y las dos trazas coincidieron durante 1.982 fotogramas. El helipuerto abrió el panorama en 5572. En Trap Room, el evento de salida preparado cargó The Double Illusion y volvió a abrir el panorama en 26174. Se verificaron las posiciones de aparición de Chin y seis muestras de CRT Fast entre ambos cruces. [Prueba de las transiciones](docs/widescreen-maestro.md#verificación-de-preview-1).
- **Cierre de la misión 8 y entrada a la 9.** El combate final de Warrior terminó con la pantalla de cierre centrada. Con Supreme Master preparado al cargar la copia de prueba, las entradas de mando derrotaron al doble y el motor cargó Final Confrontation. Original y 16:9 coincidieron en la traza. Se compararon los 83 fotogramas de la cartela y los primeros 378 de panorama en la misión 9.
- **The Double Illusion en Preview 1.** Pasaron las oleadas 10 a 19, el combate de Warrior y la entrada a Final Confrontation. Coincidieron 5.384 fotogramas de traza y se comprobaron 1.151 capturas. El apagón de la oleada 18 conservó la posición del jugador y recuperó el panorama junto con el HUD. [Pruebas de oleadas y transición](docs/widescreen-maestro.md#oleadas-warrior-y-entrada-a-la-misión-9-en-preview-1).
- **Presentación en Windows.** Preview 1 conservó imagen y RAM con CRT Fast y CRT Sharp frente a la imagen directa. La NES siguió cerca de 60 cuadros por segundo en Original y 16:9. Con CRT Fast a 4×, 16:9 entregó unas 202 a 206 imágenes por segundo al solicitar 240. A 2× alcanzó 240 en la prueba. El candidato de filas repetidas pasó 276 comparaciones píxel por píxel y elevó la media a 4× de 202 a 212 al solicitar 240 y de 231 a 249 al solicitar 300. Sigue pendiente alcanzar la cadencia solicitada a 4×. [Mediciones y alcance](docs/widescreen-maestro.md#presentación-y-cadencia-en-windows).
- **Misión 9 hasta los créditos.** El ejecutable publicado de Preview 1 repitió el rescate de Marion, el combate, los créditos y la pantalla final con el mando desde un guardado preparado de Supreme Master. Coincidieron las trazas de Original y 16:9 en 12.200 fotogramas. La escena de Marion y los apagones quedaron centrados, y el destello gris del golpe final conservó el panorama. Se comprobaron 27 muestras con el jefe visible en el margen derecho y ocho del epílogo, los créditos y la pantalla final. El destello gris y los créditos pasaron también con CRT Fast en Windows. [Detalle de la verificación](docs/widescreen-maestro.md#combate-final-y-créditos).
- **Regresión de la compilación.** Pasaron la referencia de 3.000 fotogramas de Original, el menú y su persistencia, dos jugadores, ataques fijos y originales, las referencias de terreno y suavizado, la primera oleada de la calle, la carga en pleno lanzamiento y el rewind. La comprobación de `CRT Fast` usó el renderizador de Windows en una ventana oculta. La prueba activó y desactivó pantalla completa y conservó el lienzo de 426 × 240 durante el rewind de la escena del lanzamiento.

### Pendiente de verificación

1. **Candidato local.** `build-widescreen-pacing/crt-xbox-direct-364faf98/Double Dragon II CRT/Double Dragon II CRT.exe`, SHA-256 `364faf98a3c23ae35b5083f4959403c9825624a13c6959d22ef1217ca678dc2b`. Incluye el ajuste de mando al abrir el EXE, la entrada de los Ninja y el ajuste de ventana con el perfil de Preview 1. El candidato anterior `07b05c5` proporciona la evidencia de volumen, escala, calle y áreas ampliadas. [Ajuste de ventana](docs/widescreen-maestro.md#ajuste-de-ventana-durante-la-partida).
2. **Validación en el CRT de Andrés.** Probar el cambio de aspecto con CRT Fast en una ventana de Windows. Revisar las puertas de la misión 1, las tres subidas de la misión 2, el ascensor de la misión 4, la entrada de los Ninja y la cadencia con la interpolación activa. Cerrar con una partida continua hasta los créditos.

**Mando Xbox por Bluetooth.** Andrés confirmó en `07b05c5` que desactivar RawInput recuperó los botones. Las compilaciones Windows con SDL incorporan ese ajuste desde `364faf98`. DD2 fija `SDL_JOYSTICK_RAWINPUT=0` como valor del proceso antes de que el launcher abra los mandos. El valor dura hasta el cierre del juego y respeta una preferencia explícita del entorno. En el EXE nuevo, el launcher y dos arranques del juego detectaron el mismo Xbox por Bluetooth con el mismo identificador. El control con `SDL_JOYSTICK_RAWINPUT=1` seleccionó RawInput. Pasaron el menú Controls con perfil temporal, `tools/test_fixed_attacks.py` y su referencia de 3.000 fotogramas de Original. El informe local está en `build-widescreen-pacing/crt-xbox-direct-364faf98/xbox-direct-verification.json`. [Inicio del host DD2](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/blob/widescreen-xbox-update/src/dd2_extras.c) · [Incidencia de SDL](https://github.com/libsdl-org/SDL/issues/12566).

[Orden completo y criterios de cierre](docs/widescreen-maestro.md#trabajo-pendiente-y-orden-de-implementación) · [Caso de estudio para el portafolio](docs/portafolio-dd2-widescreen.md).

## Windows v2.5 · estreno de Six Paths of Revenge

- [Notas de estreno](packaging/RELEASE_NOTES_v2.5.md). La versión incluye las seis
  escenas redibujadas de Abobo y los ajustes de partida inicial del paquete.

## Six Paths of Revenge · dirección gráfica

- [Prompt maestro de cartelas NES](docs/Personajes%20Especiales/PROMPT_MAESTRO_CARTELAS_NES.md).
  Guía exportable para producir cartelas de las seis campañas con otra IA.
  Incluye storyboard, continuidad visual, texto de hasta cinco filas y
  reducción reproducible a 156 × 112 dentro de 256 × 240. El ejemplo se
  ejecutó con una paleta de nueve colores y se verificaron ambos tamaños.

- [Guía de ilustraciones de introducción](docs/Personajes%20Especiales/GUIA_ILUSTRACIONES_INTRO.md).
  Documenta el flujo de los seis redibujos de Abobo para usarlo en las
  próximas campañas, desde la referencia y la paleta hasta la captura a 1:1.

- [Dirección gráfica común](docs/Personajes%20Especiales/DIRECCION_GRAFICA_CAMPANAS.md).
  El retrato aprobado de Marian fija la técnica de luz, trama de un píxel
  y marco de NES para las seis campañas. Cada historia conserva su identidad
  de personaje, escena y color.

## Abobo in Love · guion de campaña

- **Love Is in the Air · M2 → M3 (4 cartelas integradas y verificadas con CRT Fast)**.
  El autor confirmó los textos exactos de las 4 pantallas (`156 × 112` en `256 × 240`, paleta compartida de 11 colores):
  P01 (`"WAIT, MARIAN!"` / `"I AM COMING` / `FOR YOU!"`),
  P02 (`LOVE GAVE ABOBO WINGS.` / `G-R-A-S-P!`),
  P03 (`UNFORTUNATELY,` / `HE STILL COULD NOT FLY.`) y
  P04 (título `MISSION 3` / `LOVE IS IN THE AIR`).
  En [love-is-in-the-air](assets/story/abobo-in-love/transitions/love-is-in-the-air/)
  se conservan sin sobrescribir **P02** (aprobado, `Box`, 9 colores) y **P03** (aprobado, `Box`, 11 colores).
  En [propuesta-sesion](assets/story/abobo-in-love/transitions/love-is-in-the-air/propuesta-sesion/README.md)
  quedan guardados para relevo: **P01 `v2`** (maestro `v1` de respaldo, ampliación local de cabeza `1,24×` por límite `HTTP 429` del generador integrado, `156 × 112` y cartela `256 × 240` con el texto aprobado), **P03 `v4`** (variante con cabeza agrandada), **P04** (`256 × 240`, 2 colores `#000000` y `#F5D98B`), `tablero-4-planos-2x.png` y `comparativa-p03-repo-vs-v4-3x.png`.
  El autor eligió [nuevos maestros de P01 y P03](assets/story/abobo-in-love/transitions/love-is-in-the-air/README.md#maestros-vigentes-de-p01-y-p03). Ambos PNG fuente de 1152 × 864 se conservan íntegros. P01 tiene [cartela de revisión](assets/story/abobo-in-love/transitions/love-is-in-the-air/abobo-m02-m03-p01-vigente-cartela-256x240.png) de 256 × 240 con 11 colores, texto preservado píxel por píxel e inspección a 1× y 4×. P03 tiene [cartela de revisión](assets/story/abobo-in-love/transitions/love-is-in-the-air/abobo-m02-m03-p03-vigente-cartela-256x240.png) de 256 × 240 con 11 colores, texto preservado píxel por píxel e inspección a 1× y 4×. P02 conserva la cartela aprobada, contrastada con la reducción Box del maestro. Las cuatro cartelas se reproducen al terminar la Misión 2 con Abobo en P1. Verificación por evento nativo de fin de fase: P01 a P04 coinciden píxel por píxel con sus PNG, se carga la Misión 3 y se comprobó la secuencia en el renderizador Windows con CRT Fast. Paquete actualizado en `build-love-is-in-the-air-windows/Double.Dragon.II.Love.Is.in.the.Air-Windows-x64-duracion-doble.zip`. Duraciones verificadas P01–P04: 334, 270, 336 y 266 fotogramas (doble con una tolerancia de dos fotogramas). Pendiente: partida manual de validación.
  Las referencias previas están en la carpeta local `assets/story/abobo-in-love/transitions/love-is-in-the-air-referencia/`.

- **Love Takes Flight**. La transición de la misión 1 a la 2 usa las
  cartelas aprobadas de la victoria en el garaje, la llamada en la oficina y
  la dimisión con la radio destrozada. El título de misión 2 aparece al final.
  En una prueba que inyecta el evento de fin de misión, las cuatro capturas
  a 1× coincidieron píxel por píxel con los PNG. Pasaron la entrada al
  helipuerto, el salto con Start, el acceso directo al nivel y la selección
  de Abobo solo en P2. La revisión del aspecto con CRT y una victoria
  manual sobre Burnov quedan pendientes.
  [Cartelas](assets/story/abobo-in-love/transitions/)

- [Guion de introducción, transiciones y desenlace](docs/Personajes%20Especiales/ABOBO_IN_LOVE_GUION.md).
  Se contrastaron la biblia narrativa y la continuidad de Abobo. El guion
  identifica el área que activa cada transición y conserva los textos aprobados.
- [Sección 4 · Evolución de Marian y Abobo](docs/Personajes%20Especiales/ABOBO_IN_LOVE_EVOLUCION.md).
  La documentación reúne los ocho PNG aportados y enlaza con el arte de la
  introducción.
- [Introducción jugable](docs/story-intro-research.md#introducción-de-abobo).
  Abobo en P1 abre con «IN 19XX…» y seis ilustraciones con glifos nativos.
  La cartela termina con «BILLY AND JIMMY LEE...» y «THE DOUBLE DRAGONS !». La compilación local Windows pasó la comparación de imagen,
  el avance A/B, el salto con Start, la carga durante una escena, la entrada
  a la misión 1 y la compatibilidad con el selector de niveles.
  El secuestro usa cinco líneas con los glifos del juego para explicar la
  trampa de los Shadow Warriors. El texto se verificó en el fotograma de Windows.
- [Escena 2 · El secuestro](assets/story/abobo-in-love/intro/01-el-secuestro-redibujo-nes-256x240.png).
  El redibujo aclara la expresión de miedo y perfila los dedos sobre el
  marco violeta de la puerta. Conserva la paleta del retrato de la escena 5.
  Revisada a escala 1:1. La ilustración coincide con el PNG en el juego.
  El texto y las otras seis pantallas coinciden con la compilación previa.
- [Escena 3 · La noticia](assets/story/abobo-in-love/intro/02-la-noticia-redibujo-nes-256x240.png).
  El redibujo destaca el sobresalto de Abobo, con cejas altas, ojos claros
  y boca abierta. Los panes, la lechuga y la carne caen entre sus manos.
  Revisada a escala 1:1. La zona ilustrada de once colores coincide con el
  PNG. La cartela conserva su texto y el redibujo posterior de la escena 2
  conserva este fotograma.
- [Escena 4 · El recuerdo](assets/story/abobo-in-love/intro/03-el-recuerdo-redibujo-nes-256x240.png).
  El redibujo deja visibles la ambulancia, la cruz roja del uniforme y el
  contacto de los dedos de Marian con la tirita en la frente de Abobo.
  Se revisó la captura a escala 1:1. La imagen de once colores coincide
  con el PNG. El redibujo posterior de la escena 3 conserva este fotograma.
- [Escena 5 · La confusión](assets/story/abobo-in-love/intro/04-la-confusion-redibujo-nes-256x240.png).
  El redibujo simplifica la sonrisa de Marian y la mirada de Abobo, separa
  la casa y las campanas del cabello y usa nueve colores compartidos.
  Revisada a escala 1:1. La captura coincide con el PNG nuevo en la zona
  ilustrada. El redibujo posterior de la escena 4 conserva este fotograma.
- [Escena 6 · La decisión](assets/story/abobo-in-love/intro/05-la-decision-redibujo-nes-256x240.png).
  El redibujo usa los mismos diez colores que el almacén. Las sombras cálidas
  del abdomen siguen la musculatura y la cara del compañero queda iluminada.
  La conversión por vecino más próximo conserva el gesto y la trama.
  La captura de Windows coincide con el nuevo PNG en el área ilustrada.
  Sus glifos coinciden con la versión anterior. El redibujo posterior de la
  escena 5 conserva este fotograma.
- [Escena 7 · El almacén](assets/story/abobo-in-love/intro/07-la-puerta-redibujo-nes-256x240.png).
  El redibujo de la ilustración corregida por Andrés cierra la introducción con el rótulo
  «MISION 1 - LOVE HURTS» al pie y cuatro líneas de narración. El original
  se conserva en [arte aprobado](assets/story/abobo-in-love/intro/arte-aprobado/07-la-puerta.jpg).
  Los rostros y hombros ya se convierten con una paleta global de diez colores.
  La reducción por vecino más próximo conserva el tramado de un píxel.
  La prueba de Windows compara los glifos y confirma la entrada a la misión 1.
  La captura del almacén coincide con el arte de 256 × 240 en la región
  ilustrada. El redibujo posterior de la escena 6 conserva este fotograma.
- Las cuatro ilustraciones posteriores al secuestro están aprobadas. Sus
  originales PNG se guardaron en [arte aprobado](assets/story/abobo-in-love/intro/arte-aprobado).
  Quedan pendientes las tarjetas de misión propias y el desenlace de la campaña.
- [Muestra aprobada del secuestro](docs/Personajes%20Especiales/ABOBO_IN_LOVE_DIRECCION_GRAFICA.md).
  Andrés aprobó el nuevo retrato del secuestro con trama de un píxel en piel,
  sombras y ropa. Se guardaron la muestra y una versión PNG de 256 × 240.
  Verificados ocho colores, 224 patrones de fondo y 243 con diálogo.
- [Diseño de Abobo aprobado](docs/Personajes%20Especiales/ABOBO_IN_LOVE_DIRECCION_GRAFICA.md#abobo--diseño-de-personaje-aprobado).
  El retrato de cabeza grande, hombros anchos y mueca decidida es la
  referencia del recuerdo de la ambulancia y el resto de la campaña.

## Ninja · lanzamiento de estrella

- **Arriba + A** usa el lanzamiento de suelo del Ninja enemigo. La estrella
  mantiene Z=16 y recorre más de 100 px en un carril libre.
- **Arriba + B** usa el salto alto hacia atrás y lanza desde la pose `$21`.
  La trayectoria desciende desde aproximadamente Z=98.
- En la arena de los Roper, se comparó el sprite completo de la estrella en
  ambos márgenes con la cámara fija en X=255. Se comprobó el salto hacia el
  tope desde ambos lados. El disparo de suelo también cruza X=0 en coordenadas
  de mundo sin reaparecer por el extremo derecho.
- Las pruebas cubren P1 y P2, controles clásicos y fijos, daño y fuego amigo,
  ranuras de armas ocupadas, dos estrellas simultáneas y guardar y cargar los
  especiales. Con el selector desactivado, el recorrido original conserva su
  referencia de 3.000 fotogramas.
- **Sprite tras el cambio de oleada.** Se reprodujo el fallo de Williams a
  Roper. Las estrellas jugables leen ahora el CHR y la paleta del Ninja del
  cartucho. Pasaron 66 entradas de las nueve misiones, tres poses por
  entrada, dos tiros reales en la primera calle, ambos márgenes en 16:9
  y la comparación de píxeles al recargar el vuelo.
- El candidato local de Windows x64 está en `build-ninja-specials/Candidato Ninja Boss - Estrella`.
  Inicia partidas nuevas con Ninja Boss en P1, widescreen y CRT Fast.
- [Implementación y reproducción](docs/combat-visual-audit.md#ninja--lanzamiento-de-estrella).

## Ninja · velocidad de carrera

- En suelo, el Ninja jugable usa la velocidad de su equivalente enemigo.
  En línea recta avanza `1020/256` píxeles por actualización frente a
  `510/256` de Billy y Jimmy.
- La compilación Release de Windows pasó la comparación en ocho direcciones
  para P1 y P2, la frenada, la recarga, los límites visibles de la misión 1,
  la cámara y la entrada a la escalera.
- [Implementación y reproducción](docs/combat-visual-audit.md#ninja--velocidad-de-carrera).

## Ninja · carrera agachada

- La animación de desplazamiento alterna dos poses nativas agachadas y
  vuelve a la postura erguida al soltar la dirección.
- Compilación Release de Windows verificada con P1 y P2 en las ocho
  direcciones y al invertir el sentido. Pasaron también la auditoría de
  poses del Ninja y las pruebas de ataques fijos, menú y escaleras reales.
- [Causa y reproducción](docs/combat-visual-audit.md#ninja--carrera-agachada).

## H14–H15 · revisión por personaje

- [Punto de reanudación de Abobo](docs/Personajes%20Especiales/ABOBO_IN_LOVE_CONTINUIDAD.md#punto-de-reanudación--windows-v25-y-revisión-de-abobo).

- H14 · Abobo. [Agarre de Burnov](docs/combat-visual-audit.md#h14--abobo-en-el-agarre-de-burnov) con la sujeción A y el impacto C.
  Verificado el contacto del guante con el hombro en las dos fases,
  ambos puestos y ambos sentidos.

- H14 · [Agarres enemigos en Abobo in Love](docs/combat-visual-audit.md#h14--agarres-enemigos-en-abobo-in-love).
  Bolo muestra a Abobo en P1 durante la sujeción, la elevación y el lanzamiento.
  La comparación con Billy conserva el daño y la trayectoria. Verificadas
  también las fases A y C del agarre de Burnov en la misión 7, a ambos lados.
  Compilación Windows Release, ataques fijos, menú de personajes, introducción
  y pruebas de agarres ejecutadas. Pendiente una partida manual completa.
  Revisión local en `build-abobo-intro/Revision agarres Abobo/`.

- H15 · Abobo. El juego carga las dos fases finales de Andrés desde los
  [PNG fuente](assets/sprites/abobo-ladder/). El lienzo de 32 × 56 agranda el
  torso y la cabeza hacia arriba, con las piernas en el mismo anclaje.
  La paleta oscura final de Andrés se incorporó sin conversiones en los PNG.
  En la escalera se comprobaron 913 y 904 píxeles opacos por fase en cada puesto.
  [Implementación y evidencia](docs/combat-visual-audit.md#h15--escalera-de-abobo).

- El paquete H15 de redibujo general se conserva como borrador. La revisión
  de escaleras y agarres continúa por personaje.
- H15 · Chin. Su escalera usa las dos poses que renderiza el juego para el
  jugador original. Cambia el color por pieza según la paleta nativa de Chin.
  Se conservan las manos, los pies y la silueta originales a petición de Andrés.
- `tools/test_chin_ladder.py` verificó el mismo dibujo subyacente en P1 y P2
  y la correspondencia exacta de 1.784 píxeles. La lámina de revisión está
  en `build-chin-ladder/Chin-escalera-comparativa.png`.
- [Auditoría y reproducción](docs/combat-visual-audit.md#h15--escalera-de-chin).
  Este paso se guarda localmente.

- [Guía de modificación de sprites](docs/guia-modificacion-sprites.md).
  Continuar con una variante de la pose base y modificar un personaje por vez.

- H15 · Ninja. La edición nueva de Andrés sustituye ambas fases de escalera.
  Los [PNG de 32 × 48](assets/sprites/ninja-ladder/) coinciden byte a byte
  con los archivos entregados. El generador validó la paleta nativa, la
  transparencia y los 446 píxeles opacos por fase. Andrés confirmó en juego
  que la escalada funciona con la compilación de
  `build-abobo-intro/Revision Ninja escalera/`.

- H15 · Linda y Right Arm. Tras la comprobación de Andrés con H13,
  se restauraron las dos poses nativas de escalera que contienen sus
  tablas de animación. Se comprobó la identidad con los enemigos nativos
  y se mantiene la revisión en la escalera real.
- La variante estrecha de Linda se conserva en `build-linda-ladder/`.
  Los [PNG editados de Right Arm](assets/sprites/right-arm-ladder/)
  se conservan como referencia. La compilación actual dibuja las poses
  del cartucho para estos dos luchadores.

## Integración de la biblia narrativa

Las dos fuentes originales se conservan en `docs/Personajes Especiales/`.
La [guía de trabajo](docs/Personajes%20Especiales/README.md) registra las seis
campañas, las decisiones de Abobo y las equivalencias pendientes. Se verificaron
las huellas de las copias. Quedan pendientes las capturas originales y el diseño
del prototipo visual. No se modificó el ejecutable.

## Investigación · introducciones por personaje

- [Inventario y diseño](docs/story-intro-research.md) identifica nueve pantallas
  nativas del prólogo, sus tiempos y los límites del sistema H10.
- `tools/inspect_story_intro.py` reproduce el inventario leyendo únicamente
  metadatos de la ROM local verificada. No modifica el juego.
- Pendiente prototipo de secuencias propias, validación visual de las
  pantallas y pruebas de pausa, carga y controles. No hay cambios jugables en
  este bloque de investigación.

## H11 y H12 · correcciones de combate vistas en partida

- **H11.** Con Abobo, la salida del proyectil coincide con una pose nativa
  de puñetazo. El bastón tiene su propia secuencia de preparación, alcance
  y recuperación. El agarre de Burnov oculta la copia enlazada del jugador
  original y muestra a Abobo en su pose de daño. La reproducción anterior
  mostró la ausencia de una pose de lanzamiento al soltar el arma y el intervalo vacío de OAM
  del jugador agarrado.
- **H12.** Se comprobó que el mando activaba las cuatro fases de la patada
  giratoria, aunque el renderizador las reducía a una pose fija. Ahora
  alternan la pose recogida y la de alcance del propio luchador en ambos
  sentidos. El cambio actúa sobre el dibujo. Se mantienen el tiempo de
  ejecución, las colisiones y la lógica de salto.
- **Reproducción.** `tools/test_abobo_interactions.py` ejecuta cuchillo,
  bastón y agarre de Burnov en los dos puestos y sentidos. La prueba
  del agarre prepara el contacto y deja al juego ejecutar el ataque. La
  prueba de lanzamiento recoge el arma y pulsa los botones en juego.
  `tools/test_character_frames.py` verifica las cuatro fases desde el mando
  y contrasta sus piezas, atributos y PNG con las poses nativas.
- **Recuperación.** Paquetes locales H11 y H12 en `build-characters-dist/`.
  Sobre H9 y H10, aplicar los archivos del respaldo `H12-fuentes.zip`.
  La campaña completa con mandos reales queda pendiente de la nueva
  grabación. Para jugar y grabar localmente, usar `build-characters-dist/Jugar-H12-y-grabar.cmd`. El lanzador y los paquetes de prueba son locales.

## H9 y H10 · agarres, armas e historias por perfil · 19 de diciembre de 2026

Base `v2.4` (`60cf73f`), rama local `work/v2.4`. Se aplicó el ciclo de
diseño, construcción y auditoría de Principal Engineer v3.0. Los criterios
fueron verificar las piezas al girar y llegar al borde, reproducir la progresión
con mandos normales y demostrar que una historia mantiene su versión al guardar.

### H9 · Ajuste visual verificado y validación de campaña en curso

- Se midieron las poses de alcance de los seis personajes y se ajustó el
  punto de contacto del bastón y del agarre sostenido. El alcance del cambio
  es la presentación. El motor conserva la geometría de colisiones y el
  comportamiento de los objetos al soltarlos. Otras fases usan sus posiciones
  ya verificadas en H8.
- El ensayo comparativo frente a v2.4 reproduce la separación del bastón de
  Abobo. En la revisión intermedia se detectó un desplazamiento al lado
  contrario. Se corrigió la relación con el bit de volteo y se revisaron
  las capturas antes y después.
- El paquete local pasó 240 secuencias de combate, 888 comparaciones de
  piezas al centro y 3.552 en los bordes. Se comprobaron las coordenadas
  y todos los atributos OAM, además de 456 comparaciones de poses,
  24 recargas en plena acción y las 2.104 comparaciones visuales de H7.
- Los seis recorridos asistidos vuelven a alcanzar las 15 áreas, los
  créditos y el título. La validación de principio a fin solo con mandos
  permanece abierta. Los ensayos de mandos, su último punto y la forma de
  reproducirlos están en el informe local. Se repitió desde el arranque
  hasta el fotograma 13.296 usando solo botones. Abobo y Right Arm
  alcanzaron el paso 12 del tejado con 4 y 3 vidas, respectivamente.

### H10 · Presentación y versiones de historia verificadas

- Los perfiles permiten anexar tarjetas de texto originales a la introducción,
  las transiciones y el epílogo. P1 elige la versión al iniciar, y se guarda
  junto con el temporizador. La versión común sigue activa para los seis
  personajes de la distribución.
- El perfil experimental verifica el cambio de orden, escenas originales
  reutilizadas u omitidas, texto en español, arte intacto de la escena
  anfitriona, ocultación desde P2, expiración, guardado, Continuar y
  epílogo. La salida de la tarjeta se comprobó en las capturas. Los estados
  v2.4 sin clave y las claves no disponibles caen en la ruta común.
- **Aceptado con observaciones.** El panel es una superposición temporal.
  Puede cubrir una parte del texto original hasta que expira o se oculta
  con Select. El fixture contiene texto de prueba. Las tramas definitivas
  y el soporte de ilustraciones propias se podrán abordar al definir
  su contenido. Consulta [formato y pruebas](docs/story-routes.md) y
  [arquitectura](docs/architecture.md).

### Recuperación y continuación

- `build-characters-dist/Double.Dragon.II.CRT-Windows-x64.H10-local.zip`
  es el paquete de desarrollo probado desde su extracción.
- Verificar `H9-H10-SHA256.txt` junto al paquete, el respaldo de fuentes
  `H9-H10-fuentes.zip` y el informe `H9-H10-resultados.json`. Para retomar
  ambos cambios en limpio, extraer las fuentes sobre una copia de `v2.4`
  con sus submódulos. El ZIP contiene solo los archivos de este incremento.
- Continuar primero la partida de mandos desde el último punto registrado.
  Cerrar la verificación de campaña sin simular cierres ni mantener vidas.
  Para autoría, seguir la guía del perfil y registrar cada nueva versión que
  necesite coexistir con las partidas anteriores.

## Windows v2.4 · selector de personajes · 19 de diciembre de 2026

La entrega de H8 se integra sobre `9a9bacd` de `main`, conservando las
mejoras de la portada y la guía bilingüe de controles. El respaldo de
desarrollo está en `2daf0bd` de `feat/mod-fixed-punch-kick`. Los apartados
anteriores describen el estado local al cerrar cada hito.

- [Notas e instalación de v2.4](packaging/RELEASE_NOTES_v2.4.md) y
  [movimientos en español](README.md#selector-de-personajes).
- [Matriz de validación y comandos](docs/character-select.md).
  Las pruebas de progresión activan el cierre de las áreas y mantienen
  las vidas. Queda pendiente jugar las campañas completas sin ayudas.
- La referencia para retomar el trabajo es la etiqueta `v2.4` y sus
  submódulos fijados. La ROM USA Rev 1 se obtiene por separado. Los ZIP
  de respaldo y los perfiles temporales citados en los hitos son locales.
- Próximo hito de pruebas. Revisar agarres y armas en bordes y plataformas
  con parejas mixtas, y registrar las desviaciones de contacto antes de
  ajustar nuevas poses. Los seis personajes comparten todavía la historia
  original. Mantener las historias alternativas para una fase posterior.

## Hito H8 · armas, agarres y progresión en pareja · 19 de diciembre de 2026

**Aceptado con observaciones.** Compilación local de Windows x64 en
`feat/mod-fixed-punch-kick` sobre `21afc51`. Se mantienen los respaldos H6 y
H7. Sin commit, push ni publicación. [Guía y pruebas](docs/character-select.md)
y [arquitectura](docs/architecture.md).

- **Hallazgo y corrección.** En una acción compartida el juego oculta el
  segundo objeto y lo dibuja desde la animación del jugador. Al sustituir
  el cuerpo se podían perder el arma y el rival agarrado. Además, Linda
  podía quedarse sin ejecutar el lanzamiento al recoger un cuchillo o una
  granada. `mods/characters.c` y `game.toml` conservan las piezas del segundo
  objeto desde las tablas de jugador de USA Rev 1, fuera del intervalo de
  color especial. Las nuevas fases de combate usan poses nativas del
  luchador. Las paletas del cartucho, las colisiones y el formato de
  guardado se mantienen.
- **Control comparativo.** En H7 se reprodujeron 62 diferencias en 64
  casos de referencias gráficas de Abobo en P1 y los tres fallos de
  lanzamiento de Linda (objetos `12`, `14`, `16` en hexadecimal). En H8
  se repitieron esos casos sin diferencias ni fallos.
- **Comprobado desde el ZIP extraído.** `tools/test_character_pairs.py`
  pasó 240 secuencias con seis armas y cuatro acciones de agarre,
  768 comparaciones de la segunda figura, 456 comparaciones del cuerpo
  con su pose original y 24 recargas durante una acción. La opción
  `--campaigns` comprobó las 15 áreas, los créditos y el reinicio con
  Start en seis parejas mixtas. Se simularon los cierres de área y se
  mantuvieron las vidas. La validación Windows previa al empaquetado
  incorpora la prueba de parejas sin los recorridos largos.
- **Regresión.** Se repitieron las 2.104 comparaciones y 32.328 observaciones
  de H7, las 21 poses de H6 y los 18 ataques. La galería coincide con el
  README. Pasaron también los controles, los tres menús, niveles, rutas,
  Continuar y las referencias de 3.000 y 10.500 fotogramas.
- **Recuperación.** En `build-characters-dist/` están
  `Double.Dragon.II.CRT-Windows-x64.H8-local.zip`,
  `H8-personajes-fuentes.zip`, `H8-resultados.json` y `H8-SHA256.txt`.
  La ROM queda fuera. Verificar los SHA-256 y, si hace falta recuperar
  el trabajo, superponer las fuentes a una copia limpia de la base
  indicada con sus submódulos. Para probar el paquete extraído se usó
  `build-characters-dist/verify-H8/Double Dragon II CRT/Double Dragon II CRT.exe`.
- **Siguiente paso.** Completar partidas con mandos normales, sin adelantar
  áreas ni mantener las vidas. Revisar los puntos de contacto en armas y
  agarres, sobre todo junto a bordes y desniveles. Las piezas se sitúan
  como en Billy y Jimmy y puede quedar una separación visual con la mano
  de un personaje de otra talla. Pendiente validar otros sistemas.

## Hito H7 · paletas por movimiento y estabilidad en 2P · 19 de diciembre de 2026

**Aceptado con observaciones.** Windows x64, rama local
`feat/mod-fixed-punch-kick` sobre `21afc51`. Se conserva H6 íntegro. Sin
commit, push ni publicación. El selector y los archivos previos siguen en
el árbol de trabajo. Consultar [guía y pruebas](docs/character-select.md)
y [arquitectura](docs/architecture.md).

- **Diagnóstico.** Las poses aisladas ya respetaban los colores de NES
  USA Rev 1. En las rutas de combate de H6 hubo 105 observaciones de
  cuerpos incompletos o mezclados y 88 sin intervalo visible del jugador.
  La interrupción de vídeo podía copiar e invertir una lista a medio hacer.
- **Corrección.** `mods/characters.c` y las firmas de `game.toml` protegen
  la lista durante la transferencia. Si se agota el tiempo de dibujo se
  mantiene un refresco la última lista completa y se retoma la siguiente.
  `$0442–43` identifican el trabajo pendiente al guardar y cargar. Se
  mantienen los colores originales, incluida la suela azul de Abobo.
- **Verificación visual.** `tools/test_character_frames.py` comprobó las
  153 entradas válidas y 373 pares de estado y pose, en P1 y P2 y en
  ambos sentidos. Pasaron 2.104 comparaciones de piezas, atributos y
  PNG, 12 controles negativos y 52 fotogramas tras recargar. De los 373
  pares, 86 reutilizan una pose compatible. La guía detalla las excepciones.
  Se añadió esta prueba a la validación Windows previa al empaquetado.
- **Comparación con H6.** Las mismas rutas de mando en ambos ejecutables
  dieron 32.328 observaciones de jugador en H7 sin cuerpos incompletos ni
  intervalos ausentes. Los bytes de estado, movimiento, vida e identidad
  comparados (`$003C–EF` y `$041E–0439`) coincidieron en 19.314 fotogramas
  de las rutas, incluidos los puntos de partida. Informe local por personaje
  en `build-characters-dist/H7-comparacion.json`.
- **Regresión.** Compilación Release y verificación desde el ZIP extraído.
  Pasaron las 21 comparaciones H6, los 18 ataques, la galería idéntica al
  README, guardado, Continuar, controles, misiones, menús e historias.
  Se conservaron las referencias de 3.000 y 10.500 fotogramas. La prueba de
  historia usa también el ejecutable de prueba separado indicado en H6.
- **Respaldo.** En `build-characters-dist/` se guardan
  `Double.Dragon.II.CRT-Windows-x64.H7-local.zip`,
  `H7-personajes-fuentes.zip`, `H7-cobertura.json`, el informe comparativo
  y `H7-SHA256.txt`. Sin ROM ni perfiles personales. Para recuperar H7,
  comprobar los SHA-256 y superponer el ZIP de fuentes a una copia limpia
  de `21afc51` con sus submódulos. Conservar aparte la ROM privada. El ZIP
  v2.4-local y las fuentes de H6 se mantienen para volver al hito anterior.
- **Siguiente paso.** Recorrer las campañas completas con parejas mixtas,
  incluyendo armas, agarres, transiciones y finales. La verificación cubre
  todas las entradas gráficas de los seis perfiles y las acciones ensayadas.
  Quedan pendientes esas partidas completas y otros sistemas operativos.

## Hito H6 · seis personajes y paletas originales · 19 de diciembre de 2026

**Guardado local** en `feat/mod-fixed-punch-kick` sobre `21afc51`. La versión
publicada v2.3 ya incluye niveles. El nuevo selector queda en el árbol de trabajo,
sin commit, push ni publicación. Conservar los archivos sin seguimiento del
usuario. No cambiar los submódulos.

- **Implementado** Seis perfiles, elecciones independientes en Esc → Mods,
  dificultad inicial extrema, tres acciones por personaje, guardado, Continuar
  y perfiles de historia. Cualquier personaje especial abre todas las misiones.
  [Guía técnica](docs/character-select.md) y [rutas](docs/story-routes.md).
- **Decisión final del usuario** Igualar exactamente al enemigo que aparece en
  NES USA Rev 1 en los seis casos. Leer colores de la ROM y respetar los grupos
  de cada pieza. Abobo es Bolo $06, con botas blancas y celestes y suela azul
  al extender la pierna. Se descartaron las variantes dorada y marrón.
  La captura válida es `assets/images/character-select.png`. Las imágenes
  anteriores de investigación pueden mostrar paletas descartadas.
- **Resuelto** La identidad se borraba en $07F4 al reiniciar el sonido.
  Ahora se guarda en $0436–39 al confirmar jugadores en $F47C. La rutina
  $4A de Ninja dependía de la IA. Se reemplazó por el estado finito $47.
- **Comprobado** Pruebas de Windows x64, dos jugadores, daño y recuperación
  de 18 ataques, cambios de misión simulados, guardado, límites de dificultad,
  menú completo, controles y selector de niveles. Trazas de 3000 fotogramas
  sin selector y 10500 con la ruta de prueba. Las pruebas de color comparan
  el fotograma completo del enemigo y del jugador en la misma posición.
- **Cierre H6** El ZIP Windows se extrajo y pasó las pruebas de los seis
  jugadores, los tres desplegables y 21 comparaciones de poses contra el
  enemigo original. La captura del paquete coincide byte por byte con el README.
  Respaldo de cambios locales en `build-characters-dist/H6-personajes-fuentes.zip`.
  Para recuperar, usar una copia limpia de la base indicada y superponer allí
  los archivos del respaldo. Mantener el árbol actual para continuar normalmente.
- **Recuperación** Usar `build-characters/Release/Double Dragon II CRT.exe`.
  El perfil de pruebas de historia está separado en `build-story/Release/DD2-characters-fixture.exe`.
  El paquete local y el respaldo del hito están bajo `build-characters-dist/`.
  La ROM privada y los archivos personales quedan fuera de ambos.
- **Pendiente** Partidas completas con controles normales y finales. La trama
  actual es común. El orden intermedio y las escenas nativas se pueden adaptar
  por perfil. Falta crear diálogos o ilustraciones nuevos cuando se definan
  las tramas. No se validaron otros sistemas operativos.

Consultar `AGENTS.md` antes de editar. El historial de migración sigue en
`MIGRATION_PROGRESS.md`.

## Historial de la rama antes del selector de personajes

- Rama de trabajo `feat/mod-fixed-punch-kick`, basada en `main` en
  `288e6c8`. Entrega Windows x64 [v2.3](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/releases/tag/v2.3)
  con el selector de niveles.
- Submódulos sin cambios, `nesrecomp` en `3bf283f` y `recomp-ui` en `93e1bf6`.
- Preservar los archivos sin seguimiento anteriores `Launcher II.jpg`,
  `Menu Options.jpg`, `double dragon II.jpg` y `release/`.
- La ROM local `dd2.nes` sigue ignorada y sin cambios. Se comprobó el mismo
  SHA-256 antes y después. Ninguna ROM rastreada ni en el ZIP.

## Selector de niveles · entrega local

- Base `288e6c8` en la rama de desarrollo. El selector se prepara para
  Windows v2.3. El acuerdo es elegir cualquiera de las
  nueve misiones en ESC → Mods antes de iniciar una partida, conservando las
  partidas en curso, la carga y la opción de continuar.
- Implementado en `mods/level_select.c`, `game.toml`, paquete `dd2.levels`,
  `src/dd2_level_menu.cpp` y CMake. Los dos submódulos siguen intactos.
  [Uso](README.md#selector-de-niveles) y [diseño y pruebas](docs/level-select.md).
- Compilación Windows x64 local en Visual Studio 2026 con MSVC 19.52.
  La entrega v2.3 se construyó en `build-level-select/Release`. El ZIP
  `build-v23-dist/Double.Dragon.II.CRT-Windows-x64.v2.3.zip` tiene SHA-256
  `86b77c4c0cfacb1ae891f53128222466a015dc80561c1fc3899a75d8c4b3395e`.
  Contiene los tres manifiestos, licencias y manual. Excluye ROM, preferencias,
  diagnósticos y partidas. El ejecutable extraído coincide con la compilación
  de SHA-256 `6980671d6d8a2e48198ae33a8af8c59a9224a81cb40a3bb9940f18562d7461d2`.

```powershell
cmake -S . -B build-level-select -G "Visual Studio 18 2026" -A x64 "-DNESRECOMP_GAME_VERSION=v2.3" "-DNESRECOMP_BUILD_REVISION=v2.3" -DNESRECOMP_BUILD_INPUT_PATHS=OFF "-DCMAKE_EXE_LINKER_FLAGS=/PDBALTPATH:%_PDB%"
cmake --build build-level-select --config Release --target dd2recomp --parallel 6
```

**Dictamen de autorrevisión · aceptado con observaciones.** Pasaron los tres
scripts de la guía en la compilación v2.3. Los perfiles nuevo, desactivado con misión 9 y activado
con misión 1 reprodujeron la referencia de 3.000 fotogramas. Se verificaron
las nueve áreas, dos jugadores con ataques fijos, carga, Game Over en la 6,
continuar en la 6 o empezar en la 8 y transición de 2 a 3 con el indicador
de fin de misión simulado. Se corrigió la primera lista que recortaba la última
opción y la escala duplicada en pantallas grandes. La prueba de teclado usa
dos ciclos por pulsación porque el anfitrión descuenta uno antes de leer ESC.
Pasó dos veces desde un perfil temporal. Evidencia local ignorada en
`build-level-checks/` (keylist.png, keysel.png, keymission.png y registros
missions.log y combat.log).

La lista se revisó con el controlador SDL de vídeo simulado. Las nueve opciones
caben en 769×720 y 1280×960. En 512×480 la lista se desplaza. A 320×300 el
menú base deja poco espacio y recorta la fila detrás del desplegable.
No se probaron ratón físico, mando físico, launcher interactivo, juego en
red, Linux ni CI remota. Si se prepara otra distribución, repetir las pruebas
sobre el paquete limpio, sin ROM, perfiles, partidas ni diagnósticos.

## Producto y decisiones de v2.2

Port nativo de Double Dragon II para NES USA Rev 1 con NESRecomp y presentación
CRT para Windows x64. Licencia PolyForm Noncommercial 1.0.0. La capa CRT
permanece separada del nuevo MOD de controles.

| Área | Estado | Evidencia |
|---|---|---|
| Fixed attack buttons | IMPLEMENTADO y VERIFICADO en Windows x64 | `game.toml`, `mods/fixed_attacks.c`, `mods/packages/dd2.controls/1.0.0/manifest.toml`, `tools/test_fixed_attacks.py` |
| Menú de pausa y persistencia | VERIFICADO | Escape → Mods, [captura](assets/images/fixed-attack-buttons.png) y tres arranques de v2.2 extraída del ZIP |
| Launcher previo a PLAY | Integración revisada en código, PENDIENTE DE VERIFICAR visualmente | `cyc_ui_launcher.c` recibe el mismo proveedor de MODs. No se navegó por esa pantalla |
| Compilación con Visual Studio | VERIFICADO en local | Se reprodujo STL1003 del [job Windows](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/actions/runs/47953726118/job/147098194619). CMake ahora limita la inclusión de `system_error` a `worker.cpp` |
| ZIP local Windows | VERIFICADO | Ejecución y pruebas en una extracción temporal con PATH limitado al sistema. Incluye los dos manifiestos y 25 archivos de licencias y avisos |
| CI y Linux | IMPLEMENTADO, PENDIENTE DE VERIFICAR en destino | `.github/workflows/release.yml` incluye los paquetes y prueba Windows. `packaging/linux/AppRun` pasó la comprobación de sintaxis con Bash. No se ejecutó Actions ni AppImage |
| CRT, shaders, suavizado y rewind | Validaciones históricas, sin repetir en este hito | `MIGRATION_PROGRESS.md`, `src/dd2_extras.c`, `src/dd2_smooth.c` y `assets/shaders/` |

La [investigación, decisión y evidencia](docs/fixed-controls.md) explica el punto
`$86FF` y la prueba de identidad. El MOD es local, opcional y desactivado por
defecto. A da puñetazo y B patada hacia atrás. El juego conserva su elección de
acciones contextuales y su ventana del uppercut. Un manifiesto aislado no añade
la función a un ejecutable previo. Se necesita la compilación de esta rama.

## Reproducción del checkpoint anterior de v2.2

Desde la raíz de la revisión `288e6c8`, con la ROM local y Visual Studio 2026 Build Tools x64
(MSVC 19.52.37029.0 en la prueba).

```powershell
cmake -S . -B build-v22-windows -G "Visual Studio 18 2026" -A x64 -DNESRECOMP_GAME_VERSION=v2.2 -DNESRECOMP_BUILD_REVISION=v2.2 -DNESRECOMP_BUILD_INPUT_PATHS=OFF "-DCMAKE_EXE_LINKER_FLAGS=/PDBALTPATH:%_PDB%"
cmake --build build-v22-windows --config Release --target dd2recomp --parallel 4
python tools/test_fixed_attacks.py "build-v22-windows/Release/Double Dragon II CRT.exe"
```

- El ejecutable previo de `build_release/` y una compilación de referencia
  coincidieron en 3.000 fotogramas de `route.txt`. El perfil nuevo y el perfil
  explícitamente desactivado reprodujeron esa misma traza.
- Pasaron las combinaciones de dos jugadores, cambios de sentido, pulsación
  mantenida, salto simultáneo, escalonado y en movimiento, ataque aéreo, carga
  de partida, 60 casos de tiempo al aterrizar y uppercut tras dos derribos.
  La prueba de la ruta SDL usó teclado simulado y un mando virtual. No se
  probaron mandos físicos, netplay, todas las armas ni todos los agarres.
- El operador confirmó el funcionamiento con teclado. La suite se repitió
  correctamente sobre el ZIP de Windows v2.2 extraído en un directorio temporal.
- Activo de distribución `Double.Dragon.II.CRT-Windows-x64.v2.2.zip` en
  `build-v22-dist/`. SHA-256 del ZIP
  `f59ebeb84ba68ffcd8b6028f4d2aa5ab6b8b137973f4f23430d78a2f130bcd7e`.
  El paquete omite ROM, preferencias, diagnósticos y partidas. Los directorios
  `build-*` son locales e ignorados. No incluirlos en Git.

## Recuperación y pendientes

1. Comparar la huella del ZIP de GitHub con la anterior y verificar que
   `git log -1 v2.2` contiene los cambios del MOD. La etiqueta v2.2 se excluye
   del flujo automático de dos plataformas para no duplicar la publicación
   manual de Windows. La versión anterior de Linux se conserva en v2.1.
2. Si se cambia el código, repetir la suite. Pendientes para futuras versiones
   incluyen el launcher interactivo, mandos físicos, agarres, armas y las
   compilaciones remotas.
3. Se mantienen las tareas anteriores de reconciliar `README.en.md` y
   `README.es.md` con el `README.md` bilingüe mantenido y revisar por separado
   la release histórica v2.1 (`3ca2378`). No se modificaron esos dos README
   antiguos ni los artefactos publicados. `capture.txt` sigue ausente, por lo
   que el bloque copiado a RAM se ejecuta en el intérprete del motor.
