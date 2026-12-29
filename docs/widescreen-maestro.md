# Guía maestra de implementación · Widescreen 16:9 para DD2 CRT

El prototipo de la calle de la misión 1 y la primera bajada del helipuerto superaron las pruebas de Andrés. El Builder comprobó después las escaleras de la misión 1, las tres subidas del helipuerto hasta la plataforma y el ascensor de Undersea Base. La compilación vigente y el estado de las pruebas se registran en [PROGRESS.md](../PROGRESS.md#widescreen-169--estado-actual).

La historia técnica recoge las decisiones del piloto, la primera publicación y las pruebas respaldadas por cada ejecutable posterior. [Del piloto a Preview 1](hitos/widescreen-piloto.md) · [Verificación y candidato local](hitos/widescreen-verificacion.md).

## Funcionamiento aprobado

- **Activación.** Usar **Escape → Mods → Display → Widescreen 16:9 (experimental)**. El paquete público Preview 1 arranca con la opción activada, Billy, pantalla completa sin bordes y CRT Fast. Las compilaciones de desarrollo conservan el ajuste inicial desactivado. En Original, la captura nativa, la presentación y la traza coincidieron con la referencia de 3.000 fotogramas.
- **Presentación.** Un lienzo de 426 × 240 a escala 1 y sin recorte muestra 85 píxeles adicionales por lado cuando el plano nativo está centrado. Al llegar al extremo del mapa, la vista se ancla al terreno. El HUD conserva su posición centrada. Las escenas sin terreno admisible usan el plano centrado, incluidos los menús y las salas estrechas.
- **Entradas.** En oleadas aprobadas, el mod ajusta la X de los enemigos antes de su primer tick de IA para que aparezcan desde un extremo. La IA nativa los lleva a P1. El mod conserva el guion, la altura y las colisiones. Al cambiar de modo o cargar una partida, los actores existentes conservan su posición actual.
- **Movimiento de P1.** La ampliación del área jugable queda aplazada. Durante una oleada con cámara fija, la simulación sigue limitando a P1 al marco nativo. En la primera calle se midió el intervalo X=16–239 con la cámara en X=0.

## B. Investigación y evidencia

El cargador nativo consulta el índice de área en `$0422`, resuelve su tabla de páginas en `$C933` y abre el descriptor de cada página en `$C9D8`. Cada descriptor identifica el banco PRG, la tabla de punteros de filas, los atributos, la paleta y el juego de patrones. El visor lee los datos de la ROM local mediante el acceso de solo lectura del motor. La traza del piloto relacionó las lecturas del productor en `$C280–$C290` con la subida de columnas en `$C720`. [Orden y traza de WS-01](widescreen-builder-ws01.md#5-resultado-del-builder--ws-01-verificado).

Super Mario Bros. NESRecomp aportó referencias de costuras, control por escena y validación del terreno. Mega Man 2 NESRecomp aportó referencias para separar anclaje de cámara, presentación de sprites y activación de actores. El catálogo de DD2 se verifica mediante capturas y trazas de este juego. [Diseño de Super Mario](https://github.com/mstan/SuperMarioBrosNESRecomp/blob/235a073b41d9aa35689d2c8170a6a60f2b1376a2/docs/WIDESCREEN.md) · [Diseño de Mega Man 2](https://github.com/mstan/MegaMan2NESRecomp/blob/af3be0da17f7b1072d8be26a369d5425ab92dfb1/docs/WIDESCREEN.md) · [Desensamblado consultado de DD2](https://github.com/cyneprepou4uk/NES-Games-Disassembly/tree/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II).

El compositor de Mario mantiene el fondo nativo como referencia para las zonas dinámicas y dibuja el HUD por separado. La documentación de NESdev explica por qué una lectura de RAM requiere correlación con el raster y la OAM. Para DD2, esto se traduce en tres comprobaciones independientes en cada reproducción. Se comparan la traza de la simulación, la composición previa al shader y la captura de la presentación de Windows. [Compositor de Mario](https://github.com/mstan/SuperMarioBrosNESRecomp/blob/235a073b41d9aa35689d2c8170a6a60f2b1376a2/src/game_widescreen.c) · [Desplazamiento de la PPU](https://www.nesdev.org/wiki/PPU_scrolling) · [OAM de la NES](https://www.nesdev.org/wiki/PPU_OAM).

Mega Man X SNESRecomp documenta guardados de referencia, pruebas breves por tramo y una partida completa para cerrar el recorrido. En DD2, los guardados de cada cruce permiten repetir un defecto rápidamente. La partida desde una ranura nueva hasta los créditos comprueba que también se puede llegar a cada tramo mediante el guion normal. [Plan de pruebas de Mega Man X](https://github.com/mstan/MegaManXSNESRecomp/blob/9fa008b09370e05bd13eccb57ec92ca8bd776844/docs/custom-renderer-spike.md).

## C. Requisitos y criterios de aceptación

| Caso | Evidencia requerida |
| --- | --- |
| Original | Repetir la ruta de 3.000 fotogramas con el mod desactivado y comparar el estado y la salida con la referencia. |
| Terreno horizontal | Verificar mapa, paleta y patrones contra el área nativa. Comparar la franja con la misma coordenada cuando entra en la vista original. Incluir un límite, ida y vuelta, y el paso de X=255 a X=256 cuando corresponda. |
| Transición vertical | Comparar capturas antes del cambio de piso, durante el cruce y al recuperar el movimiento horizontal. Mantener el HUD, la trayectoria de P1 y el anclaje. Verificar los márgenes en el raster que corresponde a cada piso y los cambios de paleta o scroll guionizado. |
| HUD, P1 y costuras | Examinar el empalme en vídeo y comparar muestras de píxeles. El HUD permanece centrado. P1 conserva los píxeles que la franja revela más allá del recorte de presentación. |
| Oleadas | Trazar nacimiento, primer píxel visible, avance continuo, contacto real y finalización del encuentro. Probar un actor que camina contra el desplazamiento de la cámara. |
| Cambio de escena y carga | Verificar cuándo se recupera el terreno tras cargar. Comprobar que un mapa de una escena anterior queda invalidado y que las salas de origen desconocido mantienen la presentación centrada. |

### Qué se aprendió del piloto

| Problema observado | Decisión que debe conservar la implementación |
| --- | --- |
| Parpadeo al desplazar la cámara | Reconstruir la X mundial del raster desde la muestra previa de RAM. La posición instantánea de la CPU puede adelantarse mientras la PPU consume las columnas. Validar el tramo antes de ampliar el fondo. |
| Línea de unión al regresar | Reparar un tile a cada lado del empalme con el mapa verificado cuando la cámara retrocede. Usar la cobertura de sprites nativos antes del recorte para que P1 permanezca completo. |
| Enemigo que aparece en mitad de la vista | Colocar la X de nacimiento antes de que la IA empiece y probar el recorrido sobre suelo transitable. Conservar el origen de puertas, escaleras, caídas y jefes hasta verificar su interacción con el nivel. |
| Roper que vibraba al caminar contra el scroll | Publicar la posición mundial y la cámara del lote de OAM. Interpolar por actor y aplicar el mismo desplazamiento a las piezas del margen y del plano central. Invalidar los datos al cargar o cambiar de escena. |
| Tope de P1 durante una oleada | La cámara fija y el límite del jugador son reglas distintas. El margen puede ser visible durante el bloqueo. Ampliar el movimiento de P1 requeriría una decisión de diseño y pruebas de colisión propias. |

## Implementación por escena

El compositor usa un catálogo de tramos con área, altura de referencia y ancho en páginas. El decodificador lee las páginas mediante las tablas nativas y comprueba todos los punteros antes de usarlos. Un tramo comparte paleta y bancos gráficos. La composición coteja muestras de color contra el fondo capturado de la PPU en cada fotograma antes de presentar los márgenes. Cuando se ven dos pisos, sus páginas deben compartir los gráficos y cubrir el área jugable en el mismo encuadre horizontal. Cada piso solo aporta margen donde cuenta con páginas compatibles. La comparación con la PPU se mantiene durante el cruce. Los cambios de paleta entre pisos requieren su propia validación. [Selector y composición](../src/dd2_extras.c) · [Decodificador y márgenes](../src/dd2_world_view.c).

### Cobertura de la ampliación

| Misión | Tramo comprobado | Entradas ajustadas |
| --- | --- | --- |
| 1 · Into the Turf | Calle de 1.024 px, tres escaleras, balcones y azotea hasta Burnov. | Primeras oleadas callejeras de Williams y Roper. |
| 2 · At the Heliport | Bajada, tres subidas, azotea y plataforma de llegada. El despegue guionizado se presenta centrado. | Origen guionizado de las oleadas, incluidas las caídas. |
| 3 · Battle in the Chopper | Interior y cartela centrados. Preview 1 verificó el paso al terreno lateral de Undersea Base. | Guion nativo. |
| 4 · Undersea Base | Tramo superior, ascensor y salida inferior de la primera área. La sala de cintas y su salida se presentan centradas. | Los primeros Roper nacen en X=442 y 474. Su bumerán cruza desde el margen hacia el encuadre nativo. |
| 5 · Forest of Death | Tramo superior de 1.024 px y río de 768 px, con continuidad en la caída y en la subida posterior. La máquina de vapor conserva la imagen centrada hasta la salida. | Linda nace en X=278 y 302. El segundo valor es el límite que admite la IA antes del desnivel. Ambas entradas se dibujan en el margen desde el comienzo. |
| 6 · Mansion of Terror | Tres páginas de 768 px. Se preservan las llamas y plataformas animadas del centro, incluido el segundo tramo. | Guion nativo. |
| 7 · Trap Room | Presentación centrada comprobada en las cinco salas. | Guion nativo. |
| 8 · The Double Illusion | Tramo superior hasta X=511, bajada al piso inferior y avance hasta el extremo de cámara en X=767. | Los primeros Chin nacen en X=442 y 474 y llegan a P1. Los Ninja de la oleada 16 y sus reemplazos entran desde el [margen izquierdo](#entrada-de-los-ninja-en-the-double-illusion). |
| 9 · Final Confrontation | Primera área y arena final de 768 px, incluido el destello gris. Rescate, diálogo y créditos centrados. | Duelo y cierre verificados con el mando en Supreme Master. |

Los registros de la primera ampliación por misión están en `build-widescreen-expansion/`. La compilación actual repitió la prueba de tramos iniciales de las misiones 2, 4, 5, 8 y 9. El control de Original volvió a reproducir la huella de 3.000 fotogramas con el mod desactivado.

### Las tres escaleras de Into the Turf

El área `$00` contiene tres filas de cuatro páginas con los mismos gráficos y paleta. Sus orígenes verticales están en Y=0, 240 y 480. El compositor une las filas visibles con la altura capturada en la PPU y aplica el mismo mapa por fila a la prioridad de los sprites sobre el terreno. En la subida, el juego puede mostrar datos antiguos en las primeras filas. El compositor conserva esos píxeles nativos y coteja el terreno a partir de la línea 16 para sostener los márgenes durante la carga.

| Escalera | X en el mapa | Recorrido comprobado |
| --- | ---: | --- |
| Calle al primer balcón | 712 | Subida, bajada a la calle y salto al pasillo del segundo acceso. |
| Primer balcón al balcón alto | 920 | Subida, descenso parcial y paso hacia la tercera escalera. |
| Balcón alto a la azotea | 648 | Subida, vuelta al balcón y recorrido de la azotea hasta el encuentro con Burnov. |

Se compararon 2.062 fotogramas en siete recorridos breves, con pulsaciones del mando y preparación de enemigos en algunos puntos. El HUD, el interior del área jugable y la trayectoria de P1 y de la cámara coincidieron con Original. En la aproximación a la primera escalera se aplica la entrada de enemigos por el margen ya aprobada para la calle. Pasaron cuatro capturas con suavizado a 4×, la huella de Original y los controles de aparición y desplazamiento en la calle. El arnés y los registros están en `build-widescreen-mission1/evidence/`. Queda pendiente la partida completa con CRT. [Ruta de la misión 1](https://doubledragon.kontek.net/dd2shrine/walkthrough.htm).

#### Franja izquierda y puertas de los balcones

Las capturas de Andrés mostraron dos fragmentos ajenos a la fachada en el margen izquierdo. Las dos primeras columnas de páginas de los planos superiores reutilizan la página de la calle como relleno. El compositor muestra negro en el margen antes de X=512 y continúa la ciudad desde la primera página válida. En las filas que todavía muestran la calle se usa el terreno propio de ese piso.

Las puertas de Linda y Williams reemplazan un rectángulo de 4 × 6 tiles del primer balcón. La primera ocupa X=640–671 e Y=112–159 en el plano. La segunda ocupa X=832–863 e Y=96–143. El compositor conserva la animación nativa y coteja las muestras del resto del escenario para mantener los márgenes mientras se abren y cierran.

El control reprodujo la apertura, la salida de los enemigos y el cierre de las dos puertas en 118 fotogramas. Las capturas de la compilación anterior mostraron 40 fotogramas sin márgenes. En el candidato corregido hubo cero. Se verificaron además 48 fotogramas de la azotea y siete capturas con suavizado a 4×. Las trazas del juego coincidieron con Original y la bajada del helipuerto reprodujo sus 69 fotogramas previos. Queda pendiente la revisión con CRT de los dos puntos señalados. La evidencia está en `build-widescreen-mission1-doors/evidence/`.

### Bajada y escaleras del helipuerto

El área `$01` tiene un piso inferior con las páginas `$0B–$0C` y un piso superior con `$09`, `$2F` y `$0E`. Cuando aparecen ambos pisos, las filas 0–239 del plano superior se enlazan con las del inferior. La posición de la PPU puede quedar hasta 7 px por detrás de la cámara en RAM durante la bajada. El compositor toma la altura del raster y conserva el origen horizontal al entrar o salir cada piso.

Las subidas siguen los accesos X=376, 424 y 376. Durante la carga vertical, las primeras filas pueden conservar datos anteriores. El compositor valida el terreno a partir de la línea 16 y deja esos píxeles nativos en su sitio. En la primera fila que entra al piso inferior admite un retraso de un fotograma en los atributos de paleta si coincide el índice del patrón del tile.

Durante el vuelo de llegada, el juego desplaza el cielo en un raster separado. El terreno se amplía desde la línea 74 y el cielo conserva la toma nativa. En la plataforma, el cambio de paleta habilita la ampliación de la página `$0D` junto a `$0E`. Durante el despegue guionizado, la imagen se mantiene centrada dentro del lienzo 16:9.

Andrés confirmó la bajada con CRT. La compilación final reprodujo idénticos sus 69 fotogramas de referencia y sostuvo los márgenes en 1.794 fotogramas del recorrido controlado, incluidos 521 de las tres subidas. Los registros nativos coincidieron con Original. También se compararon 357 fotogramas del despegue centrado y se verificaron nueve capturas con suavizado a 4×. La preparación retiró enemigos en partes del recorrido. Queda pendiente la prueba con CRT de las subidas y la llegada. La evidencia y el comando de reproducción local `python -B build-widescreen-heliport-ascent/evidence/check.py` están en `build-widescreen-heliport-ascent/evidence/`.

#### Estabilidad de los enemigos al subir

Andrés observó vibración en los Roper de la segunda subida y los Williams de la última. La altura del fondo que muestra la PPU puede avanzar en un fotograma distinto al del lote de sprites. El mod registra la altura de cámara usada para proyectar los sprites y corrige el desplazamiento según el fondo mostrado. Cada luchador usa un solo ajuste para sus piezas dentro del encuadre y en el margen.

Se prepararon dos parejas quietas en copias de las subidas para medir su desplazamiento respecto del muro. En 34 intervalos por enemigo a 4×, el máximo bajó de 4 a 1 píxel en los Roper y de 4 a 2 en los Williams. Las trazas coincidieron con Original. También se verificaron dos capturas en Windows con CRT Fast y los 404 fotogramas de terreno y HUD de las dos subidas. Los 69 fotogramas de la bajada coincidieron con la referencia aprobada. El informe está en `build-widescreen-heliport-glide/evidence/stationary-glide-verification.json`.

### Ascensor de Undersea Base

En el área `$03`, mantener Arriba ante la puerta inicia la bajada. La cámara recorre Y=480 a Y=0 con X=256 dentro del ascensor. El compositor recupera la altura visible a partir del desplazamiento de la PPU y la altura en RAM, incluso en el cruce de 478 a 0 del raster. La puerta modifica tiles dentro del rectángulo X=192–223, Y=88–143 de la pantalla nativa en los pisos superior e inferior. Ese rectángulo se conserva tal como lo dibuja el juego mientras se comprueba el resto del fondo.

Las páginas visibles de arriba son `$0F–$10`, el eje usa `$11` y el piso inferior empieza en `$13`. La página vecina `$12` del eje requiere otra paleta y otros bancos. El margen se deja negro en esas filas y reaparece al entrar el terreno del piso inferior. Se conserva el anclaje horizontal mientras la cámara está fija. Al salir, se revela el margen derecho siguiendo el desplazamiento nativo.

La reproducción controlada retiró enemigos para aislar el recorrido y entró con el mando. Comparó 642 fotogramas (1502 a 2143), desde la puerta superior hasta la salida inferior con un avance horizontal de 19 px. Coincidieron el área jugable y el registro nativo con Original, con el HUD centrado. Pasaron cuatro capturas con suavizado a 4×, la referencia de 3.000 fotogramas en Original y la repetición de los 69 fotogramas del helipuerto. La evidencia y el arnés local están en `build-widescreen-next/evidence/`. Queda pendiente la revisión a pantalla completa con CRT. La bajada junto a las cintas es un caso posterior de la misión. [Ruta de la misión 4](https://doubledragon.kontek.net/dd2shrine/walkthrough.htm).

### Cómo extender las entradas de WS-07 a otros niveles

1. Registrar área, paso del guion, ID y slot del enemigo, X/Y/Z, cámara y límites del encuentro. Clasificar el origen según la ruta nativa y confirmar la revisión de ROM.
2. Verificar el mapa en el tramo y medir una ruta a pie desde el extremo. Si la IA corrige de golpe la posición, abandona el suelo o interrumpe el guion, la oleada requiere una regla específica. Verificar por separado los enemigos con proyectiles o armas.
3. Añadir una regla de aparición en el hook firmado `$93B4`. Usar el ancho y el anclaje del tramo real. Desplazar X en el lado indicado por el guion, con holgura fuera del lienzo y separación entre los slots. Limitar la posición a suelo válido si el lienzo alcanza un borde físico.
4. Comprobar que el proyector `$EAB4` proporciona las piezas necesarias antes del recorte de OAM. Comprobar que el ID pertenece a un combatiente y que su lote de OAM se publica cuando el juego lo presenta. Comparar el primer píxel y el cruce de la unión, incluido el orden visual en contacto con P1.
5. Comparar el mismo caso en Original y con el mod. Registrar X de nacimiento, carril, posición visible, contacto y final del encuentro. Automatizar las reproducciones controladas y registrar los recorridos y configuraciones de pantalla que falten por probar. [Reglas de aparición](../src/dd2_widescreen.c) · [Captura por actor](../src/dd2_wide_sprites.c).

### Lanzamientos en los márgenes

El proyector nativo calcula las piezas en `$EAB4` antes de descartar las que quedan fuera de OAM. El mod captura las piezas de los combatientes en vuelo por lanzamiento y derribados, independientemente de su tipo. La captura se publica con el lote de OAM y se dibuja en las franjas con terreno verificado. Conserva la prioridad ante el fondo y continúa usando la presentación nativa dentro del encuadre.

La misma captura extiende los combatientes nativos de los huecos enemigos. Los objetos guionizados permanecen en el render nativo. El bumerán se captura también en Undersea Base.

Se comprobó el lanzamiento con Billy y Abobo, los dos huecos de enemigo y los dos bordes en las misiones 1 y 4. La imagen recuperó los sprites en 240 fotogramas fuera del encuadre original, incluidos los de caída al suelo. Los registros nativos coincidieron con el candidato anterior y 34 fotogramas coincidieron tras recargar a mitad del vuelo. La evidencia local está en `build-widescreen-throws/evidence/`.

### Agarre del primer Roper en la calle

En la primera oleada de Ropers, con la cámara en X=255 y P1 en su límite X=494, el juego coloca las piezas del enemigo dentro de la pose de agarre del jugador. El capturador observa ahora esa pose antes del descarte horizontal, durante el alcance, la sujeción y las acciones de agarre. Con un luchador seleccionado, el mod recoge también las piezas enlazadas que genera el selector. El brazo usa los gráficos y la paleta del luchador, mientras que Roper conserva los del escenario.

Se compararon dos agarres preparados en esa misma oleada, con Billy y con Abobo. Coincidieron con la traza de Original y con los píxeles de la pose de referencia en el centro. Cada variante recuperó piezas en 33 fotogramas. El renderizador de Windows verificó la sujeción de Abobo con CRT Fast, recorte y suavizado a 4×. Volvieron a pasar los cinco casos de lanzamiento y la recarga en vuelo. La evidencia está en `build-widescreen-throws/evidence/scheduled/street-roper-grab-verification.json` y `build-widescreen-throws/evidence/crt-street-roper-grab/verification.json`.

### Cintas, bosque, mansión y arena final

- **Undersea Base y salas cerradas.** El descenso desde la cinta, el salto a la plataforma izquierda y la llegada a la puerta se verificaron durante 437 fotogramas. La cámara permaneció en X=0 e Y=0. La página nativa de 256 px ocupa el centro y las páginas contiguas del descriptor pertenecen a otro tramo. El helicóptero y las cinco salas de Trap Room siguieron el mismo criterio de encuadre. Algunas salas se prepararon con el evento nativo de fin de área.
- **Forest of Death.** Las páginas del piso superior son `$17/$19/$1A/$1D` y las del inferior `$18/$1B/$1C`. Ambas filas comparten el juego de gráficos. La cámara panorámica conserva un mismo anclaje y limita el margen por fila cuando la caída muestra los dos pisos. Dos recorridos con mando probaron los descensos y la llegada a Y=0 en 806 fotogramas. Un barrido controlado de 389 fotogramas cubrió el río y la orilla hasta X=511. Un recorrido desde un estado preparado mantuvo la ampliación durante 201 fotogramas de la subida posterior hasta Y=240. Otros 255 fotogramas cubrieron el avance hasta X=766. Se reconstruyó la unión derecha con terreno validado y se comprobaron 151 fotogramas centrados cuando la máquina de vapor sustituyó el fondo del tramo.
- **Mansion of Terror.** Las páginas `$21/$1F/$20` forman un tramo de 768 px. El cotejo del mapa conserva las zonas donde la PPU cambia llamas y plataformas temporizadas. Se verificaron 327 fotogramas con salto, caída y retorno, más 496 de un barrido controlado hacia el extremo izquierdo. El barrido encontró otras dos plataformas temporizadas, incorporadas al cotejo del mapa. Desde un estado preparado se cruzó con el mando el primer foso y se llegó a suelo firme en X=497.
- **The Double Illusion y Final Confrontation.** La cámara alcanzó X=511 en el pasillo de la misión 8. La segunda arena de la misión 9 usa el mismo diseño que la primera y modifica las antorchas del centro. Se comprobaron 487 fotogramas de la arena y se mantuvo la equivalencia del centro al comparar las dos presentaciones con la interpolación desactivada.

Cuando los ocho píxeles que recorta la PPU a la izquierda quedan dentro del panorama, el compositor los rellena con terreno verificado y conserva la cobertura de los sprites. El informe integrado compara el estado nativo, el HUD, los márgenes y el centro fuera de esa unión en 12.029 fotogramas repartidos en 27 reproducciones. Se verificó el lanzamiento izquierdo con el renderizador Windows y `CRT Fast`. El modo de pantalla completa conmutó en el perfil aislado y el rewind de ese caso retrocedió del fotograma 1691 al 1686 manteniendo la anchura de 426 px. La regresión integrada revisó también los 118 fotogramas de las dos puertas, la azotea, la bajada y las tres subidas del helipuerto y los 642 fotogramas del primer ascensor de Undersea Base. Los arneses y resultados están en `build-widescreen-throws/evidence/`. [Referencia de los recorridos de la sala de cintas, el bosque y la mansión](https://doubledragon.kontek.net/dd2shrine/walkthrough.htm).

### Segundo tramo de la mansión, salida del bosque y oleadas

- **Mansión.** Durante el recorrido por el segundo foso, el cambio de la plataforma X=64–95 e Y=104–119 hacía que el cotejo del fondo rechazara la imagen panorámica. La comprobación ahora conserva la celda como una animación nativa. El mismo recorrido pasó de 29 fotogramas centrados a cero en una secuencia de 501. La traza nativa, el interior y el HUD coincidieron con Original. Una segunda preparación, con P1 frente a la salida en X=144 y Z=184, activó la puerta con el mando y cargó Trap Room con 430 fotogramas de traza idéntica. Las dos reproducciones documentan el tramo y la salida por separado.
- **Bosque.** La reproducción parte antes de la llegada de la máquina y conserva activos sus objetos guionizados. El salto a la cubierta activó la oleada 20 en el fotograma 3643. Se comprobaron 1.141 fotogramas de presentación centrada. Los golpes de una reproducción asistida cerraron las oleadas de Roper, Right Arm y Abore. El motor cargó Mansion of Terror en el fotograma 5642. Original y 16:9 produjeron la misma traza nativa en los 2.963 fotogramas del recorrido verificado.
- **Entradas.** Las primeras oleadas de Roper y Linda terminaron y liberaron el avance en Original y 16:9, después de golpes reales desde estados con posición y vida preparadas. El bumerán de Roper volvió a cruzar la unión. En los encuentros de Right Arm y Chin en la mansión se verificaron 163 fotogramas por entrada, con panorama y HUD estables y trazas nativas iguales.

La evidencia y la huella de la compilación están en `build-widescreen-throws/evidence/scheduled/verification.json`. El arnés de presentación puede repetir estos casos con `python -B build-widescreen-throws/evidence/check-areas.py mansion-second forest-deck mansion-right-arm mansion-chin`.

### Recorridos continuos con el mando

- **Mansión.** La reproducción desde el estado posterior al combate cargó Trap Room en el fotograma 3253. Al llevar la cámara a X=0, regresar y encadenar los apoyos Z=112, 128, 144 y 184, se activan todas las plataformas finales. El seguimiento de la PPU identificó las dos zonas adicionales que cambian, X=16–47 e Y=80–95, y X=64–95 e Y=64–79. La validación del mapa conserva su animación. El mismo recorrido pasó de 254 fotogramas centrados a cero en los 923 fotogramas jugables comparados. Los 1.298 fotogramas de traza nativa hasta Trap Room coincidieron. CRT Fast mostró la franja panorámica en el intervalo que fallaba y el retroceso recuperó el fotograma 2538 desde el 2543. [Referencia de la fase de plataformas](https://nintendoforever.com/Nes/DoubleDragon2/DoubleDragon2_Soluce/DoubleDragon2_06_Niveau_6_Mansion_Of_Terror.php?lang=en).
- **Bosque.** Desde el estado previo a la llegada de la máquina se llegó a Mansion of Terror con solo entradas de mando. Las oleadas de Roper, Right Arm y Abore mantuvieron su vida, sus posiciones y su daño nativos. Original y 16:9 coincidieron durante 4.016 fotogramas. Cerca de la salida, la imagen centrada y el HUD coincidieron durante 2.803 fotogramas adicionales.
- **Primeras oleadas de Roper y Linda.** Los cuatro recorridos de Original y 16:9 se repitieron hasta el avance de oleada sin ajustar posiciones, vida o daño durante el combate. Las rutas usaron los estados guardados tras la entrada nativa de cada oleada.

El informe vigente de la compilación está en `build-widescreen-throws/evidence/continuation-verification.json`. Los arneses locales pueden repetir la mansión con `python -B build-widescreen-throws/evidence/continue_mansion_verify.py` y los combates con `continue_verify_openings.py` y `continue_verify_forest.py` del mismo directorio.

### Bajada y piso inferior de The Double Illusion

El pasillo superior usa las tres páginas de terreno de X=0 a 767. En el piso inferior, las tres páginas compatibles con los gráficos activos empiezan en X=256 y terminan en X=1023. La página de relleno queda fuera de la ampliación. El compositor coteja cada piso con la PPU. Cuando ambos pisos coinciden en el encuadre, interpola el anclaje horizontal según las filas visibles y usa los límites de terreno de cada piso. El encuadre nativo se traslada gradualmente de X=169 a X=85 en el lienzo de 426 px. El mayor cambio en un fotograma de la reproducción fue de 4 px.

La bajada pasó 444 fotogramas con márgenes, centro y HUD estables. Otros 301 fotogramas cubrieron el avance por el piso inferior hasta X=767, con coincidencia de la paleta y del centro. En las oleadas inferiores, Original y 16:9 produjeron la misma traza durante 3.456 fotogramas de mando, hasta la oleada 19. La prueba con CRT Fast usó el renderizador de Windows, comprobó la franja derecha, conmutó pantalla completa y retrocedió del fotograma 2398 al 2393. [Referencia del recorrido y las oleadas](https://doubledragon.kontek.net/dd2shrine/walkthrough.htm).

En Warrior, la reproducción cerró el combate del doble con el mando. Se comprobaron 495 fotogramas panorámicos y 206 de la pantalla de cierre centrada. El modo Supreme Master se preparó al cargar la copia de prueba y el resto de la reproducción usó entradas de mando. El motor cargó Final Confrontation en el fotograma 9450. Al confirmar la cartela, el panorama se activó desde el primer fotograma del tramo verificado. Se comprobaron 83 fotogramas centrados y 378 de juego panorámico. Original y 16:9 produjeron trazas idénticas en ambas reproducciones. [Manual original, acceso a la misión 9](https://www.nintendo.co.jp/clv/manuals/en/pdf/CLV-P-NACHE.pdf#page=14).

Los arneses locales son `continue_illusion_verify.py`, `continue_illusion_lower_traverse.py`, `continue_illusion_lower_waves.py` y `check-crt-illusion-window.py` en `build-widescreen-throws/evidence/`.

#### Oleadas, Warrior y entrada a la misión 9 en Preview 1

Se repitieron tres tramos con el ejecutable publicado. Original y 16:9 coincidieron en 5.384 fotogramas de traza desde guardados preparados y con entradas de mando a partir de la carga. La presentación se comparó cada cuatro fotogramas en los intervalos seleccionados.

| Tramo | Traza | Capturas y resultado |
| --- | ---: | --- |
| Piso inferior, oleadas 10 a 19 | 3.456 | En 850 muestras se comprobó el panorama, con la cámara hasta X=767. En otras nueve, el apagón nativo de la oleada 18 conservó al jugador en la misma posición de cámara sobre negro. El escenario y el HUD se recuperaron al finalizar el apagón. |
| Warrior y cierre de la misión 8 | 988 | Se compararon 124 muestras panorámicas del combate y 52 centradas de la salida. |
| Cartela y entrada a Final Confrontation | 940 | El guardado posterior al combate en Supreme Master conservó centradas las 21 muestras de la cartela. Las 95 siguientes comprobaron el regreso al panorama. |

El informe `build-widescreen-mod-compat/illusion-preview.json` conserva los fotogramas, transiciones y la huella del ejecutable. Se reproduce desde la raíz con `python -B build-widescreen-mod-compat/illusion_preview.py verify`.

### Combate final y créditos

La prueba partió de un guardado preparado de Supreme Master antes de confirmar la cartela de la misión 9. Las entradas de mando acercaron a P1 a Marion en X=176 y carril 80, confirmaron el diálogo y derrotaron al Shadow Warrior con su vida nativa. Original y 16:9 produjeron la misma traza en 12.200 fotogramas. El desenlace empezó en el fotograma 14632, los créditos en el 17539 y la pantalla final en el 20912.

Cuando el guion oscurece por completo el fondo del rescate o de la arena, el compositor conserva la posición centrada de los actores. En el destello gris del golpe final conserva el ancho de la arena y compone el terreno con la máscara de color de la PPU. Se compararon 132 muestras del duelo, incluidas 124 panorámicas y ocho apagones centrados. En 27 muestras el jefe se vio en el margen derecho. Ocho capturas del epílogo, los créditos y la pantalla final coincidieron con Original centrado. También pasaron los 3.000 fotogramas de referencia y la regresión del agarre de Roper con Billy y Abobo.

La compilación de este hito está en `build-widescreen-finale/Release/Double Dragon II CRT.exe`. El informe está en `build-widescreen-finale/evidence/mission9-cleared-verification.json`. `mission9_verify_to_credits.py` y `mission9_verify_presentation.py`, en `build-widescreen-throws/evidence/`, repiten el recorrido y las comparaciones de imagen.

## Verificación de Preview 1

Se repitieron seis recorridos sobre el ejecutable extraído del ZIP publicado, con perfiles aislados de Original y 16:9. En los 1.280 fotogramas comparados coincidieron las trazas nativas, el HUD y el centro fuera de los ocho píxeles de cada unión. Se comprobó el terreno disponible en los márgenes. La prueba arrancó desde guardados de referencia y utilizó preparaciones controladas en parte de los recorridos, entre ellas banderas de oleada y retirada de enemigos.

| Recorrido | Fotogramas comparados | Resultado del compositor |
| --- | ---: | --- |
| M1 · Puertas de Linda y Williams | 65 + 53 | Márgenes activos durante ambas aperturas. |
| M2 · Tres subidas hasta el helipuerto | 117 + 247 + 157 | Márgenes activos en las tres subidas. |
| M4 · Ascensor de Undersea Base | 641 | Terreno visible en 513 fotogramas. Los otros 128 conservan en negro el espacio lateral sin mapa compatible. La cámara recorrió Y=0–480. |

En Windows se compararon 19 puntos de esos recorridos con CRT Fast y con el shader desactivado, en un perfil aislado con pantalla completa sin bordes, suavizado y recorte a 4×. Ambas variantes produjeron la misma imagen previa al shader de 1.560 × 876 y mantuvieron centrado el HUD. CRT Fast alteró la captura final en las 19 muestras. F11 salió de pantalla completa. La prueba usó una ventana oculta, por lo que queda pendiente confirmar la presentación en el CRT de Andrés. El informe es `build-widescreen-verification-crt/windows-verification.json` y el arnés local es `verify_windows_crt.py`.

El piloto del ejecutable publicado confirmó también la traza breve con dos jugadores locales, la recuperación del terreno tras cargar un guardado de Original y el encuadre centrado de la misión 3. La prueba de 2P comprueba que ambos jugadores están activos en el estado comparado. La verificación ampliada se registra en [Prueba 2P en ambos bordes](#prueba-2p-en-ambos-bordes). El registro es `build-widescreen-verification-crt/pilot.log`.

**De la azotea al helipuerto.** Desde el guardado del combate con Burnov, las entradas de mando cerraron la misión 1 y cargaron At the Heliport. Original y 16:9 coincidieron durante 1.982 fotogramas. La azotea conservó el panorama en las 41 muestras. La cartela quedó centrada y el helipuerto abrió el terreno lateral en el fotograma 5572. Pasaron tres muestras con CRT Fast. Informes `preview-turf-heliport.json` y `preview-turf-heliport-crt.json`. Se repiten con `python -B build-widescreen-mod-compat/preview_turf_heliport.py` y `python -B build-widescreen-mod-compat/preview_turf_heliport_crt.py`.

**Del helipuerto al interior.** Desde el guardado preparado de la plataforma en Preview 1, las entradas de mando llevaron al despegue, a las cartelas y al interior del helicóptero. Coincidieron 1.836 fotogramas de traza en Original y 16:9. Se mantuvieron centradas 230 capturas, incluidas 66 del despegue, 157 de las cartelas y siete del interior. El motor cargó la misión 3 en el fotograma 3866 y reanudó el juego en 5123. Pasaron las muestras de Windows con CRT Fast del despegue y del interior. Informe `preview-helipad-chopper.json`. Se reproduce con `python -B build-widescreen-mod-compat/preview_helipad_chopper.py`.

**Del helicóptero a Undersea Base.** Preview 1 completó las oleadas del helicóptero con entradas de mando desde el guardado de la misión 3. El motor cargó Undersea Base en el fotograma 5394 y reanudó el juego en 6036. El interior y la cartela se mantuvieron centrados. El primer terreno lateral se vio en 6044. Se verificó la continuidad de la apertura hasta 6069 y el panorama en 40 muestras posteriores hasta 6200. La traza entera abarcó 5.120 fotogramas. En los primeros 4.939 coincidieron RAM, paleta, OAM y los demás datos de la traza. La primera diferencia fue la posición X de los dos Roper en 6020, de 272/296 a 442/474. El fotograma 6070 conservó el panorama al igualar las posiciones de los enemigos en ambas capturas.

CRT Fast mantuvo los márgenes negros en el helicóptero y en la cartela. Mostró terreno en los dos bordes de Undersea Base y conservó el mismo lienzo previo al shader y la misma RAM que la imagen directa. Informes `preview-chopper-undersea.json` y `preview-chopper-undersea-crt.json`. Se repiten con `python -B build-widescreen-mod-compat/preview_chopper_undersea.py` y `python -B build-widescreen-mod-compat/preview_chopper_undersea_crt.py`. [Recorrido de referencia de las misiones 3 y 4](https://doubledragon.kontek.net/dd2shrine/walkthrough.htm).

**De la sala de cintas al bosque.** El mando cruzó la salida de Undersea Base desde el guardado previo a la bajada. El motor cargó Forest of Death en el fotograma 2419 y reanudó el juego en 3064. Coincidieron 1.364 fotogramas de traza hasta que las Linda aparecieron en 3045 en X=278/302 en 16:9 y X=272/296 en Original. La sala de cintas y la cartela quedaron centradas. El primer terreno lateral apareció en 3071. Se verificaron 60 fotogramas panorámicos consecutivos después de igualar las posiciones de los enemigos entre modos. CRT Fast conservó los márgenes negros de las cintas y el terreno de ambos márgenes del bosque. Informes `preview-belts-forest.json` y `preview-mission-links-crt.json`. Se repiten con `python -B build-widescreen-mod-compat/preview_belts_forest.py` y `python -B build-widescreen-mod-compat/preview_mission_links_crt.py`.

**Del bosque a Mansion of Terror.** Desde el guardado anterior a la máquina de vapor, la misma entrada de mando dio una traza idéntica de 4.796 fotogramas en Original y 16:9. El motor cargó la mansión en 6684, devolvió el control en 7326 y mostró terreno lateral en 7334. La cubierta de la máquina y la cartela se mantuvieron centradas. Se comprobaron 53 muestras de la salida y 111 fotogramas consecutivos de la apertura. CRT Fast conservó los márgenes negros en la cubierta y la cartela, y mostró terreno en ambos márgenes en la mansión. Informes `preview-forest-mansion.json` y `preview-forest-mansion-crt.json`. Se repiten con `python -B build-widescreen-mod-compat/preview_forest_mansion.py` y `python -B build-widescreen-mod-compat/preview_forest_mansion_crt.py`.

**De Trap Room a The Double Illusion.** La prueba activó una vez el evento nativo de salida de la quinta sala para aislar la transición del combate completo. El motor cargó la misión 8 en 25521, reanudó el juego en 26166 y abrió el terreno lateral en 26174. Coincidieron 696 fotogramas de traza hasta la aparición de los dos Chin en 26147. Sus posiciones son X=442/474 en 16:9 y X=272/296 en Original. Con las posiciones igualadas pasaron 111 fotogramas panorámicos consecutivos. La sala y la cartela quedaron centradas. Pasaron tres muestras con CRT Fast. Informes `preview-trap-illusion.json` y `preview-trap-illusion-crt.json`. Se reproducen con `python -B build-widescreen-mod-compat/preview_trap_illusion.py` y `python -B build-widescreen-mod-compat/preview_trap_illusion_crt.py`. [Recorrido de la quinta sala](https://doubledragon.kontek.net/dd2shrine/walkthrough.htm).

**Misión 9 a créditos en Preview 1.** Se repitió el combate desde el guardado preparado de Supreme Master. Coincidieron las trazas de Original y 16:9 durante 12.200 fotogramas con entradas de mando. Hubo 124 muestras panorámicas, ocho apagones centrados, 27 muestras del jefe en el margen derecho y ocho capturas centradas del epílogo, los créditos y la pantalla final. El destello gris mantuvo el panorama en los fotogramas 14300 y 14320. En la ventana de Windows, CRT Fast conservó el lienzo de 1.560 × 876 y la RAM frente a la imagen directa en el destello y en los créditos. Informes `preview-finale.json` y `preview-finale-crt.json`. Se repiten con `python -B build-widescreen-mod-compat/preview_finale.py` y `python -B build-widescreen-mod-compat/preview_finale_crt.py`.

El SHA-256 del ZIP es `976cf1c7eaaf1ee0a48ec2929ac436ab548716855cf5e1f8ca821e0d851b78a7`. El informe es `build-widescreen-verification-crt/raw-verification.json` y el arnés local es `verify_transitions.py` en el mismo directorio. [Publicación de Preview 1](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/releases/tag/widescreen-preview-1).

## Trabajo pendiente y orden de implementación

La tabla de cobertura anterior registra los tramos ya implementados. Esta matriz indica qué pruebas cierran los casos de borde y qué evidencia falta. Las escenas estrechas y los apagones conservan el centro previsto. La ampliación del límite de P1 durante una oleada con cámara fija sigue aplazada.

| Orden | Hito | Evidencia disponible | Prueba y criterio de cierre |
| --- | --- | --- | --- |
| 1 | 2P local y compatibilidad de mods | Preview 1 pasó los bordes con ambos jugadores y la [compatibilidad con los cuatro mods locales](#compatibilidad-de-169-con-otros-mods). | Pasó la [restricción de Widescreen en la variante LAN de prueba](#admisión-lan-en-la-variante-de-prueba). Preview 1 se compiló para juego local. |
| 2 | Carga, Continue, rewind y cambio de modo | [Pasaron los casos de referencia](#recuperación-de-estados-y-cambio-de-modo) en la escalera, el ascensor y la mansión. | Repetir el caso afectado si cambia el mapa, la captura de actores o el tratamiento de estados. |
| 3 | Sprites, oleadas y terreno dinámico | Hay pruebas de entradas seleccionadas, armas, agarres, plataformas, puertas, escaleras y jefes. Preview 1 superó [dos cruces de sprites y armas](#cruces-de-sprites-y-armas). | Cubrir ambos bordes con actores que entran, salen o cambian de orientación. Revisar arma, lanzamiento y caída junto a la unión, incluido solapamiento entre sprites. Examinar encuentros pendientes con cámara en movimiento. Verificar continuidad entre alturas, puerta, cierre y reapertura, y cambios de paleta. Una nueva entrada requiere comprobar suelo, activación de IA y primer contacto. Los orígenes guionizados se conservan hasta verificar cada encuentro. |
| 4 | Presentación y rendimiento de Windows x64 | El paquete arranca con CRT Fast y pantalla completa sin bordes. [Pasaron CRT Fast y CRT Sharp](#presentación-y-cadencia-en-windows) y se midieron las cadencias nativa, 240 y 300. | Repetir una escena exigente en ventana y pantalla completa, con recorte y suavizado activados y desactivados. Comparar CRT Fast con la imagen directa y comprobar que otro preset CRT del menú conserva el encuadre. Revisar tiempo de fotograma en la configuración original y panorámica a 60 Hz y a la frecuencia alta disponible. La simulación, el HUD y la relación 16:9 deben mantenerse. |
| 5 | Campaña y escenas guionizadas | Preview 1 cubre los ocho cruces de misión con reproducciones desde guardados y, en Trap Room, un evento de salida controlado. El duelo de Supreme Master, el desenlace y los créditos pasaron desde un guardado de la misión 9. | Completar una partida desde el menú hasta créditos y revisar los cruces entre misiones, incluidos helicóptero, cintas, bosque, mansión, Trap Room, doble, rescate y combate final. Registrar dónde se abre el panorama y dónde se centra según el catálogo. Si aparece un fallo, guardar un punto anterior y preparar una reproducción corta para el Builder. |
| 6 | Cierre de compilación | Preview 1 ya tiene perfil y ZIP de referencia. | Por cada corrección nueva, repetir primero Original durante 3.000 fotogramas y el caso afectado. Antes de preparar otro paquete, hacer una extracción limpia y comprobar activación, Billy, CRT Fast, pantalla completa y presencia del ejecutable y los manifiestos. Registrar el commit, el SHA-256 del ZIP y los casos pendientes. |

En paralelo, Andrés puede confirmar en su CRT las puertas de la misión 1, las tres subidas de la misión 2 y el ascensor de la misión 4. El Builder verificó los primeros cruces de actores y armas y la prioridad cuando se superponen dos enemigos de la calle. Pasaron las puertas de la mansión, las cinco salas de Trap Room y el cierre de The Double Illusion. El siguiente bloque comprueba presentación y rendimiento. La campaña completa y las pruebas exhaustivas corresponden a la validación humana acordada.

### Prueba 2P en ambos bordes

Las pruebas se ejecutaron en la misión 1 con el binario publicado de Preview 1 y dos mandos locales mediante entradas registradas. Los informes de cada hito guardan la huella del ejecutable y permiten retomar el trabajo por separado.

| Hito | Resultado | Evidencia |
| --- | --- | --- |
| 2P-1 · Oleada | **Verificado.** La primera oleada de Williams, iniciada desde el menú con pulsaciones de mando, nació en X=442 y 474 en 16:9, frente a X=240 y 272 en Original. Los primeros píxeles medidos en el borde derecho aparecieron en los fotogramas 1040 y 1066 y ambos enemigos cruzaron al marco nativo. Los dos jugadores completaron la oleada con pulsaciones de mando. La ruta más corta avanzó a la oleada siguiente en el fotograma 2667. En una escena preparada con dos Roper al oeste, la IA nativa los llevó al margen izquierdo y cruzó la unión en los fotogramas 1782 y 1850. La traza de ese recorrido coincidió con Original. | `wave.json`, `combat.json` y `left-entry.json` |
| 2P-2 · Lanzamiento | **Verificado.** P1 y P2 lanzaron un Roper por cada borde, repartidos entre los dos huecos de enemigo. Cada caso comprobó 31 fotogramas de vuelo y 37 en el suelo. En 272 fotogramas coincidieron 34.300 píxeles de sprite distinguibles del terreno con la pose de referencia, incluidos los cruces de la unión. Las trazas nativas completas y el HUD coincidieron con Original. | `throw-probe.json` y `throw-visual.json` |
| 2P-3 · Presentación y regresión | **Verificado.** Cuatro muestras de P2 con CRT Fast en Windows cubrieron vuelo y caída a izquierda y derecha, con recorte y suavizado a 4×. Conservaban la misma imagen previa al shader que la variante de imagen directa. Pasaron los 3.000 fotogramas de Original y los ataques de ambos jugadores en los dos sentidos, con el mod de control activado y desactivado. Las comparaciones del vuelo y la caída completaron el hito sin detectar un recorte que requiriera una corrección del mod. | `crt.json` y `original-controls.log` |

La segunda entrada usa posiciones iniciales preparadas. Los casos de lanzamiento empiezan con los actores colocados y Roper aturdido, y las pulsaciones producen el agarre y el lanzamiento. La imagen del mismo terreno sin enemigos permite distinguir el sprite del fondo en cada una de las posiciones. La prueba de Windows usó una ventana oculta. La confirmación en el CRT de Andrés sigue pendiente.

La evidencia local está en `build-widescreen-coop/`. Desde la raíz del repositorio, estos comandos repiten el bloque en ese orden.

```powershell
python -B build-widescreen-coop/replay.py wave
python -B build-widescreen-coop/combat.py check
python -B build-widescreen-coop/throw.py probe
python -B build-widescreen-coop/left_entry.py check
python -B build-widescreen-coop/throw_visual.py check
python -B build-widescreen-coop/check_crt.py check
```

### Compatibilidad de 16:9 con otros mods

Los casos usan Preview 1 con perfiles aislados. Cuando una oleada cambia deliberadamente su origen en 16:9, las comparaciones de simulación parten de un estado común.

| Hito | Resultado | Informe local en `build-widescreen-mod-compat/` |
| --- | --- | --- |
| Compatibilidad 1 · Ataques fijos | Verificada con dos mandos y ambos sentidos. A hizo el puñetazo y B la patada hacia atrás. A+B saltó y A produjo el uppercut al aterrizar en ambos sentidos. Pasó también el control direccional con la opción apagada. Las trazas de Original y 16:9 coincidieron. | `fixed.json` |
| Compatibilidad 2 · Selector de nivel | Pasaron los nueve arranques. Helicóptero y Trap Room conservaron el encuadre centrado. El arranque de la misión 5 también funcionó en 2P con ataques fijos. | `levels.json` |
| Compatibilidad 3 · Selector de personaje | Abobo/Linda, Ninja/Burnov y Chin/Right Arm conservaron ataques y espacios de sprites separados. Coincidieron las trazas, el área visible del centro y el HUD en las muestras comparadas. | `characters.json` |
| Compatibilidad 4 · Story Routes | Abobo conservó el prólogo y sus seis cartelas centradas. La recarga en la introducción reprodujo la misma imagen. Love Takes Flight y Love Is in the Air mostraron sus cuatro cartelas respectivas idénticas a los PNG del proyecto. Al terminar se recuperó el panorama en la misión 2 y el encuadre centrado del helicóptero en la misión 3. | `story.json` |

En una prueba conjunta de la misión 5, Abobo y Linda mantuvieron sus ataques fijos con el selector de nivel y Story Routes activos. Coincidieron 65 fotogramas de traza nativa entre Original y 16:9. También pasó el agarre de Roper junto al borde con Billy y Abobo, con 270 y 416 píxeles de la pose comparados respectivamente. Los informes son `joint.json` y `street-grab.log`.

Las transiciones de historia se iniciaron con la bandera nativa de fin de misión puesta una sola vez. El juego reprodujo las secuencias y cargó sus destinos. Los cuatro perfiles pasaron con el binario publicado de Preview 1.

```powershell
python -B build-widescreen-mod-compat/compat.py fixed
python -B build-widescreen-mod-compat/compat.py levels
python -B build-widescreen-mod-compat/characters.py verify
python -B build-widescreen-mod-compat/story.py verify
python -B build-widescreen-mod-compat/joint.py verify
```

### Admisión LAN en la variante de prueba

Se compiló una variante Windows x64 aislada con `NESRECOMP_NET` y transporte LAN, con ICE desactivado. La prueba conectó dos procesos a través de `127.0.0.1`. El anfitrión tenía Widescreen activado para juego local y el invitado lo tenía desactivado. El cargador omitió Widescreen al crear la sesión. Los dos procesos avanzaron al menos 24 fotogramas con un lienzo de 256 × 240. En ambos, la fila Widescreen del menú Mods apareció deshabilitada y un intento de activación mantuvo el modo. El control de prueba también rechazó el cambio. Las preferencias originales siguieron guardadas y una nueva sesión local del anfitrión recuperó 426 × 240 con Widescreen activado.

El ejecutable de prueba está en `build-widescreen-lan-test/Release/Double Dragon II CRT.exe`, SHA-256 `11feaa8620ba07b3f5c0477e48494c5afb70877c6b57c53730358411cfcd6065`. Se configuró con `-DCMAKE_PROJECT_INCLUDE=build-widescreen-mod-compat/enable-lan-test.cmake`, una inclusión local que llama a `nesrecomp_enable_recomp_net(dd2recomp)` al terminar de configurar el proyecto principal. Preview 1 se compiló para juego local. El ensayo se reproduce con `python -B build-widescreen-mod-compat/widescreen_local_only.py verify`. El informe `widescreen-local-only.json` registra la carpeta con los logs y las capturas del menú.

### Recuperación de estados y cambio de modo

| Hito | Resultado verificado en Preview 1 | Informe local en `build-widescreen-mod-compat/` |
| --- | --- | --- |
| Estados 1 · Carga cruzada | Se intercambiaron guardados en ambos sentidos durante la segunda subida del helipuerto y en dos puntos del ascensor de Undersea Base. Coincidió la RAM nativa en los 144 fotogramas reproducidos. El primer fotograma de carga fue idéntico al del control que conserva el modo, en las seis comparaciones. Desde el segundo coincidió también con la reproducción continua. | `state-cross.json` y `state-load-control.json` |
| Estados 2 · Continue | En Mansion of Terror se reprodujo la derrota con la cámara fija. Continue devolvió a la misión 6 con cuatro vidas y recuperó el panorama. Una partida nueva obedeció la selección posterior de misión 8. Original y 16:9 produjeron la misma traza de Continue. | `continue.json` |
| Estados 3 · Rewind y modo | El rewind del ascensor volvió del fotograma 1789 (Y=236) al 1774 (Y=252) y conservó 426 × 240. Con la simulación en pausa, el cambio a Original y el regreso a 16:9 mantuvieron la RAM comparada y recuperaron 256 × 240 y 426 × 240 tras reanudar. Se usó el controlador de vídeo de pruebas de SDL para la ventana porque la sesión no ofrecía un monitor al proceso. | `state-window.json` y `state-menu-keys.json` |

Las cargas de la escalera y el ascensor parten de reproducciones preparadas que retiran enemigos del recorrido. La conmutación ejecutó la misma operación que usa el menú de mods, con el menú abierto. La prueba con las teclas del menú también cambió de 16:9 a Original en pausa sin alterar la RAM comparada. Los comandos se ejecutan desde la raíz.

```powershell
python -B build-widescreen-mod-compat/state_cross.py verify
python -B build-widescreen-mod-compat/state_load_control.py verify
python -B build-widescreen-mod-compat/continue_game.py verify
python -B build-widescreen-mod-compat/state_window.py verify
python -B build-widescreen-mod-compat/state_menu_keys.py verify
```

### Entradas guionizadas de la mansión

- **Hito 1 · Puertas laterales.** Preview 1 pasó dos reproducciones de 163 fotogramas, con Right Arm y con Chin. Se mantuvieron el terreno lateral, el HUD y la traza nativa. El guion coloca a la pareja en X=304 y X=464, dentro de los huecos de las puertas. En cada puerta el sprite aparece en el fotograma 1867 y se mantiene visible en las 14 muestras iniciales. Se conserva ese origen, incluido el de la puerta izquierda que revela la ampliación. Las pruebas parten del mismo guardado con una selección controlada del encuentro.
- **Hito 2 · Plataformas y salida.** Desde el guardado posterior al combate, las entradas de mando completaron el tramo y abrieron la salida en el fotograma 2928. Trap Room cargó en el 3253. Coincidieron los 1.298 fotogramas de traza, las 230 muestras panorámicas de la mansión y tres capturas centradas tras la transición. La selección aislada de los pasos 3 a 5 en el punto de las puertas no activó enemigos. La ruta de mando verificó la progresión real de esos pasos.
- **Hito 3 · Trap Room.** Se revisaron las cinco salas en el binario publicado. Coincidieron 320 fotogramas de traza y 75 capturas de la imagen centrada con márgenes negros, tal como prevé el catálogo.

Los informes están en `build-widescreen-mod-compat/`. Estos comandos repiten los tres hitos desde la raíz.

```powershell
python -B build-widescreen-mod-compat/mansion_laterals.py verify
python -B build-widescreen-mod-compat/mansion_exit.py verify
python -B build-widescreen-mod-compat/trap_room.py verify
```

### Cruces de sprites y armas

- **Bumerán de Undersea Base.** La traza nativa coincidió con Original en 30 fotogramas desde un guardado en pleno vuelo. Se aisló el sprite comparando una copia de la escena con el bumerán oculto y se comprobaron seis fotogramas seguidos. En tres se dibujó a ambos lados de la unión y en los tres siguientes continuó en el plano nativo. El HUD coincidió. Evidencia en `build-widescreen-mod-compat/boomerang.json` y reproducción con `python -B build-widescreen-mod-compat/boomerang.py verify`.
- **Roper con cámara en dirección contraria.** Se repitió WS-08 a 4× con recorte y suavizado sobre Preview 1. El borde del sprite avanzó en una sola dirección durante las 11 muestras y el salto máximo fue de 7 píxeles físicos. Se comprobó que la silueta seguía visible en los 14 fotogramas de la unión. Evidencia en `build-widescreen-mod-compat/roper-moving.json` y reproducción con `python -B build-widescreen-mod-compat/roper_moving.py verify`.

- **Prioridad de sprites junto a la unión.** En una escena preparada de la misión 1 se superpusieron Williams y Roper con dos órdenes de carril. Al invertirlos cambió qué enemigo quedaba delante. Se comprobaron 960 muestras de píxeles con colores distinguibles, incluidas 600 en el margen. En todas coincidió el color visible con la composición de referencia dentro del marco nativo. Evidencia en `build-widescreen-mod-compat/sprite-overlap.json` y reproducción con `python -B build-widescreen-mod-compat/sprite_overlap.py verify`.

### Entrada de los Ninja en The Double Illusion

En la oleada 16 del piso inferior, los dos Ninja nacen en X=751 y 727 en Original, con la cámara fija en X=767. La ampliación anterior los hacía visibles desde el fotograma 3992, a 121 px del borde izquierdo del panorama. El mod coloca ahora la pareja en X=582 y 558, antes del comienzo del panorama en X=598. El cálculo incluye la página inicial del piso inferior, que empieza en X=256. La regla mantiene los 24 px de separación y actúa en el origen de esa oleada, con la altura original Z=64.

Se compararon 139 fotogramas por perfil, con Original y con la imagen panorámica antes del shader a 1× y a 4× con recorte y suavizado. El primer píxel visible pasó a X=0 en los dos perfiles, en los fotogramas 3994 y 4009 respectivamente. El borde delantero avanzó hasta 4 px por fotograma a 1× durante la entrada. Los centros de los dos actores cruzaron la unión nativa en 4084 y 4096 sin saltos de posición superiores a 4 px. Las trazas de Original coincidieron entre compilaciones.

Con pulsaciones de mando desde un guardado anterior al encuentro, las dos reapariciones repitieron X=582 y 558. Los cuatro Ninja cayeron y el motor avanzó a la oleada 17 en el fotograma 5295 y al apagón de la 18 dos fotogramas después. La ruta de Preview 1 llegaba antes a los atacantes. La prueba nueva usó otra secuencia de pulsaciones para completar la oleada. Informes `illusion-ninja-visual.json` e `illusion-ninja-combat.json` y arneses `illusion_ninja_visual.py` e `illusion_ninja_combat.py` en `build-widescreen-mod-compat/`.

Candidato local `build-widescreen-pacing/crt-ninja-entry-07b05c5/Double Dragon II CRT/Double Dragon II CRT.exe`, SHA-256 `07b05c5b398a397f48f84adfeef42dc8859dacf74ee15129e353ed034373ff1b`. Incluye el ajuste de ventana y la entrada de los Ninja. Falta comprobar ambos en una pantalla Windows con CRT Fast. El siguiente caso de entradas corresponde a las oleadas 10 y 11 del mismo piso.

### Presentación y cadencia en Windows

**Perfiles de pantalla.** En el piso inferior de The Double Illusion, Preview 1 produjo la misma imagen antes del shader con imagen directa, CRT Fast y CRT Sharp en ocho comparaciones de Windows. Se comprobaron los ajustes de ventana y pantalla completa sin bordes, tanto a 1× sin recorte ni suavizado como a 4× con recorte y suavizado. La imagen del shader cambió con cada preset y la RAM fue idéntica. Se compararon las capturas de una ventana oculta del renderizador.

**Cadencia de referencia.** Se midieron 111 cuadros de máquina por caso con CRT Fast, VSync apagado y un modo activo de 300 Hz informado por Windows. Las seis variantes conservaron aproximadamente 60 cuadros NES por segundo y la RAM coincidió tras repetir 80 pasos desde el mismo estado. La tabla mide llamadas a presentar de la aplicación, incluidas las interpolaciones.

| Presentación solicitada | Original 4× | 16:9 4× | 16:9 2× |
| --- | ---: | ---: | ---: |
| Nativa | 60,1 | 60,1 | — |
| 240 imágenes/s | 240,4 | 205,5 | 240,4 |
| 300 imágenes/s | 300,5 | 234,4 | 300,4 |

La repetición a 4× produjo 202,2 llamadas por segundo al solicitar 240 con CRT Fast y 213,1 con imagen directa. En 2× se recuperó la cadencia solicitada.

**Candidato de rendimiento.** En 16:9 se reutiliza una fila escalada cuando el raster nativo y el raster desplazado seleccionan las mismas filas que en la salida anterior. Se copian también la opacidad o la cobertura que utiliza el renderizador. Pasaron 276 capturas píxel por píxel, con sus trazas nativas, en escaleras del helipuerto, ascensor, lanzamiento de P2 y The Double Illusion. Pasaron también los 3.000 fotogramas de Original, la introducción de Abobo y la activación y persistencia desde el menú.

| Solicitud a 4× con CRT Fast | Preview 1 | Candidato |
| --- | ---: | ---: |
| 240 imágenes/s | 202,0 | 212,2 |
| 300 imágenes/s | 230,8 | 249,0 |

Las cifras son medias de dos muestras por binario con el orden alternado. La simulación conservó unos 60 cuadros NES por segundo. La mejora aún queda por debajo de ambas cadencias a 4×.

**Prueba de escritura directa del plano.** Se eliminó una copia intermedia en un candidato aislado. Coincidieron 370 capturas, incluidos los casos de puertas, apagón y sala centrada. Pasó también Original en 3.000 fotogramas. La ganancia breve a 240 se redujo en las pasadas de 241 cuadros, de 201,3 a 202,9 llamadas/s en media. La mediana del ensayo prolongado a 300 quedó en 221,7 frente a 222,1 del candidato anterior. La escritura directa se retiró por falta de una mejora sostenida. El binario y las mediciones se conservan en `build-widescreen-pacing/experiment-direct/` y `build-widescreen-mod-compat/presentation-direct-*.json`. Se repiten con `python -B build-widescreen-mod-compat/presentation_direct.py pixels` y `python -B build-widescreen-mod-compat/presentation_direct.py pace-long`.

**Prueba de color y opacidad.** A 4×, desactivar el suavizado de sprites elevó la media de 208,0 a 214,8 llamadas/s al solicitar 240. Con solicitud de 300, la media pasó de 244,6 a 248,7. Se probó reconstruir juntos el color y la opacidad en cada grupo de cuatro píxeles para mantener el suavizado. Coincidieron 370 capturas y los 3.000 fotogramas de Original. La media a 240 pasó de 208,0 a 209,5 y la mediana a 300 de 246,0 a 246,7 en pasadas alternadas de 241 cuadros. La diferencia quedó dentro de la variación de las pasadas. Se archivó el experimento y se mantuvo el candidato de filas repetidas. Informes `presentation-glide-cost.json`, `presentation-glide-pixels.json` y `presentation-glide-pacing-long.json`. Se reproducen con `python -B build-widescreen-mod-compat/presentation_glide.py verify` y con el arnés `presentation_glide_candidate.py` en los modos `pixels` y `pace-long`.

**Ensayo de subida parcial de textura.** Se conservó el último búfer subido y se actualizaron únicamente las filas entre la primera y la última diferencia. Si todas coincidían, se conservó la textura para el mismo pase de CRT Fast. El promedio bajó de 876 a 66–73 filas por imagen intermedia, con una mediana de 0,40–0,53 ms en esta etapa. A 4×, las medias de cadencia pasaron de 210,7 a 232,4 llamadas/s al solicitar 240 y de 245,9 a 267,9 al solicitar 300. Las pruebas igualaron 31 pares de imagen y RAM, incluidas subidas del helipuerto, ascensor, vuelo del lanzamiento, puerta, sala centrada, cambio de modo y pantalla completa.

El ensayo vive en una copia de diagnóstico del renderizador. El binario `build-widescreen-phase-timing/Release/Double Dragon II CRT.dirty-upload.exe` lo activa mediante `DD2_PHASE_DIRTY_UPLOAD` y tiene SHA-256 `7643dfbc048dedd0f6ca4ba88fc9185e356ea7d51611c383f8c24e8488105fd0`. Se reproduce con `python -B build-widescreen-mod-compat/presentation_dirty_upload.py` en los modos `pixels`, `mixed` y `pace`. Informes `presentation-dirty-upload-pixels.json`, `presentation-dirty-upload-mixed.json` y `presentation-dirty-upload-pacing.json`. La rama sigue con la versión normal del renderizador.

**Reutilización del lienzo y planificación de fases.** Se probó reutilizar la composición entre fases del mismo cuadro cuando la cámara y los sprites carecían de movimiento interpolado. Pasaron 160 capturas con fases forzadas, de las cuales la traza confirmó 30 reutilizaciones. Con la subida completa se observaron unos 8 llamados/s adicionales al solicitar 300 y menos de 1 adicional al solicitar 240. Combinada con la subida parcial, la media cayó de 231,8 a 217,0 a 240 y de 270,8 a 255,1 a 300. En el mismo ensayo disminuyó la anticipación mediana del renderizador y se omitieron más fases finales. Pasaron 15 comparaciones adicionales de CRT Fast, el menú y los 3.000 fotogramas de Original. Informes `presentation-static-phase-pixels.json`, `presentation-static-phase-pacing.json`, `presentation-static-phase-combined.json` y `presentation-combined-upload-mixed.json`. Binario `Double Dragon II CRT.static-phase.exe` en el mismo directorio de diagnóstico.

Un ensayo separado con un mínimo fijo de 2 ms de anticipación recuperó fases. La combinación pasó de 216,2 a 230,4 llamadas/s al solicitar 240 y de 255,3 a 276,9 al solicitar 300. Las imágenes intermedias entregadas se adelantaron una mediana de alrededor de 1,25 ms respecto de su instante previsto. Se conservó la subida parcial como el ensayo con mejora estable y la anticipación fija como resultado diagnóstico. La medición siguiente separó el inicio del dibujo y la entrega para recuperar fases dentro del presupuesto de cada cuadro. Informe `presentation-phase-lead.json` y comando `python -B build-widescreen-mod-compat/presentation_phase_lead.py`.

**Entrega temporizada.** Se empezó a dibujar con anticipación y se esperó hasta el instante previsto cuando cabía en el presupuesto. En The Double Illusion, ajustar la entrega redujo el adelanto mediano de aproximadamente 1,3 ms a 0,03 ms frente a la anticipación fija. A 240, dio 227,3 llamadas/s frente a 230,8 con subida parcial sola. A 300, dio 274,2 frente a 267,9. En la mansión, con la cámara pasando de X=198 a X=25 entre los fotogramas 2080 y 2320, se midieron 214,5 y 253,4 frente a 212,7 y 242,1, respectivamente. Los guardados repitieron la misma RAM. La versión normal del mod conserva el planificador de referencia. Informes `presentation-phase-submit-lower.json` y `presentation-phase-submit-mansion.json`. Se repiten con `python -B build-widescreen-mod-compat/presentation_phase_submit.py lower` y la variante `mansion`.

**Perfil distribuido y VSync.** En una extracción limpia de Preview 1, el perfil vigente arrancó a cadencia nativa con pantalla completa sin bordes, CRT Fast y VSync. En ambos encuadres se presentaron 240 de 241 imágenes base y la máquina se mantuvo cerca de 60 cuadros/s con RAM idéntica. Las tasas interpoladas que ofrece el menú son 120, 180 y 240. En la ventana oculta de esta prueba, con VSync activo, las tres produjeron unas 63 a 64 llamadas/s también en Original. Windows informó 300 Hz para el modo de pantalla. A 240, desactivar VSync en una copia del perfil elevó la cuenta a 190 en 16:9 y 237 en Original. En el binario diagnóstico, con VSync activo, la subida de textura tomó 14,2 ms en 16:9 y 14,8 ms en Original. La subida parcial desplazó parte de la espera al dibujo y conservó unas 63 llamadas/s. Falta contrastar los modos interpolados con el CRT físico. En OpenGL, CRT Fast, CRT Sharp y la imagen directa con el mismo backend reprodujeron una espera de unos 14 ms al subir la textura y alrededor de 63 a 64 llamadas/s. La imagen directa con selección automática usó Direct3D y no entregó fases intermedias en esa ventana oculta. En los cuatro casos, la máquina siguió cerca de 60 cuadros/s y la RAM coincidió.

Informes `presentation-preview-defaults.json`, `presentation-preview-menu-rates.json`, `presentation-preview-vsync.json`, `presentation-partial-with-vsync.json` y `presentation-vsync-renderer.json`. Se repiten con `python -B build-widescreen-mod-compat/presentation_preview_defaults.py` y las opciones `--menu-rates`, `--vsync-check`, `--vsync-partial` y `--vsync-renderer`.

**Refresco informado por SDL y doble textura.** SDL informó 300 Hz en el escritorio, el modo activo y la ventana, con intervalo de intercambio OpenGL de 1. Se compararon una y dos texturas en ventana oculta normal y sin bordes. El contador registró 219–220 subidas a la textura adicional por pasada. Con CRT Fast y solicitud de 240 se mantuvieron 63–64 llamadas/s y unos 14 ms para la subida en ambos casos. La RAM y la captura del renderizador coincidieron. Se descartó el búfer doble como corrección de esta espera. El informe `presentation-double-texture.json` se reproduce con `python -B build-widescreen-mod-compat/presentation_double_texture.py`. La comprobación en el CRT físico queda pendiente para evaluar la interpolación fuera de la ventana oculta.

El candidato local está en `build-widescreen-pacing/reference-rows/Double Dragon II CRT.exe`, SHA-256 `ff36edb57b5f0d18a44611763c8275dac9ffea2279581f8b09f58717d67f7a46`. Los informes de la comparación son `presentation-optimized-pixels.json` y `presentation-optimized-pacing.json`. Se repiten con `python -B build-widescreen-mod-compat/presentation_candidate.py pixels` y `python -B build-widescreen-mod-compat/presentation_candidate.py pace`.

**Perfil de compilación.** Se reprodujo el candidato de filas repetidas con el perfil `release` de NESRecomp (`/O2 /Ob2` en MSVC). Frente a `quick` coincidieron 370 imágenes y sus trazas. También pasaron los 3.000 fotogramas de Original, el menú y la introducción de Abobo. A 4× con CRT Fast, la media al solicitar 240 pasó de 208,9 a 210,2 llamadas/s. Para 300, la mediana pasó de 246,7 a 245,3. Se mantuvo la referencia de filas repetidas con `quick`. El binario `build-widescreen-release-profile/Release/Double Dragon II CRT.exe` tiene SHA-256 `a6657910dc42655e6b7346e3f51be60826c14e3f7299a091bac7068ba9925731`. Informes `presentation-release-profile-pixels.json` y `presentation-release-profile-pacing-long.json`. Se repiten con `python -B build-widescreen-mod-compat/presentation_release_profile.py pixels` y la variante `pace-long`.

**Interpolaciones omitidas.** Los registros de 241 cuadros muestran que a 4× se pierde principalmente la última imagen intermedia. En cada pasada con `/O2`, la tercera fase apareció en 128 a 131 cuadros al solicitar 240 y la cuarta en 32 a 52 al solicitar 300. Una presentación intermedia completa tomó alrededor de 3 ms en la mediana. El diagnóstico registró 1,45–1,58 ms para componer y 1,39–1,42 ms para subir la textura a 4×. Preparar el dibujo después de la subida y enviar la presentación costó en conjunto cerca de 0,08 ms de CPU. A 2×, la composición bajó a 0,67–0,68 ms y la subida a 0,38 ms. El candidato sin instrumentar entregó unas 238 y 297 llamadas/s en las muestras de 2×. La medición se hizo con CRT Fast en una ventana oculta y no da el tiempo de ejecución del shader en la GPU. Informes `presentation-phase-timing-4x.json` y `presentation-phase-timing-2x.json`. Se repiten con `python -B build-widescreen-mod-compat/presentation_phase_timing.py --scale 4` y `--scale 2`.

Los informes de Preview 1 son `presentation-presets.json`, `presentation-pacing-windows.json` y `presentation-pacing-isolation.json`, en `build-widescreen-mod-compat/`. La comparación mide la entrega de la aplicación. La presentación física en el monitor de Andrés requiere la prueba acordada.

### Cierre de la verificación automatizada

El candidato de filas repetidas igualó 92 capturas a 4× y sus trazas en diez tramos de la campaña, incluyendo cartelas, apertura de márgenes y créditos. Las capturas de CRT Fast en la mansión y los créditos coincidieron también después del shader. Pasaron los 3.000 fotogramas de Original, los ataques fijos y originales con ambos mandos, el menú y la introducción centrada de Abobo. Informes `presentation-transition-rows.json`, `presentation-transition-rows-crt.json`, `candidate-closure-original.log` y `candidate-closure-controls.log`. Los arneses `presentation_transition_rows.py` y `presentation_transition_rows_crt.py` están en `build-widescreen-mod-compat/`.

La copia local para la comprobación física está en `build-widescreen-pacing/crt-candidate-ff36edb/Double Dragon II CRT/Double Dragon II CRT.exe`, SHA-256 `ff36edb57b5f0d18a44611763c8275dac9ffea2279581f8b09f58717d67f7a46`. Conserva el perfil de Preview 1 con Billy, Widescreen, pantalla completa sin bordes y CRT Fast. Se verificó el arranque de esa copia con VSync y cadencia nativa en una ventana oculta. El lienzo fue de 1.560 × 876, con 240 presentaciones de 241 cuadros. Informe `candidate-crt-boot.json`.

Queda la partida continua de Andrés y la comprobación en el CRT físico, incluidas las puertas y escaleras, el ascensor y los ajustes de interpolación que use. La evidencia de las pruebas por tramos queda como referencia para reproducir cualquier síntoma que aparezca allí.

### Ajuste de ventana durante la partida

Al activar o desactivar Widescreen desde el menú, el tamaño exterior de una ventana normal sigue el aspecto de la nueva imagen. El ajuste conserva su altura cuando cabe en el área útil del monitor. Si el nuevo ancho supera el área útil, reduce ambos ejes y corrige la posición. El adaptador de DD2 espera a que el host confirme el modo para evitar ajustar la ventana al fotograma panorámico transitorio que puede aparecer al volver a Original. Pantalla completa, maximizada y minimizada conservan su propio tamaño durante la conmutación.

Con SDL en modo de prueba y recorte personalizado a 4×, la ventana pasó de 466 × 450 a 801 × 450 y volvió a 466 × 450. Con una altura elegida de 510 pasó a 908 × 510. El caso que excedía el monitor simulado se ajustó a 1.024 × 575. A igual tamaño de ventana, la captura de presentación y la del lienzo coincidieron píxel por píxel con la compilación anterior.

El primer candidato aún saltaba de 801 × 450 a 1.024 × 575 al bajar el volumen. El adaptador sincroniza ahora el tamaño nominal que guarda el host cuando cambia el aspecto. La misma prueba conservó 801 × 450 al pasar el volumen de 100 a 95. En la regresión a 1×, el volumen respetó 533 × 300 y el ajuste explícito de escala llevó la ventana a 426 × 240. Pasaron también la persistencia al reiniciar, los 3.000 fotogramas de Original, los ataques y la introducción de Abobo. Informes `widescreen-window-volume.json`, `widescreen-window-volume-fixed.json`, `widescreen-window-resize-dummy.json`, `window-resize-settings-menu.log` y `window-resize-settings-controls.log` en `build-widescreen-mod-compat/`.

La comprobación se hizo en `build-widescreen-pacing/crt-window-resize-d9bc6dc/Double Dragon II CRT/Double Dragon II CRT.exe`, SHA-256 `d9bc6dc7865baae1a70e2bd9e961e9401ed8ebedbc5c2c11f08e652abbce53cc`. Los [candidatos posteriores](hitos/widescreen-verificacion.md#correcciones-de-los-candidatos-locales) conservan el ajuste y el perfil de Preview 1 con Widescreen y CRT Fast. La sesión de pruebas carecía de una pantalla Windows accesible. Queda la comprobación breve con CRT Fast en ventana durante la partida. Salir de pantalla completa con **F11**, conmutar **Escape → Mods → Display → Widescreen 16:9 (experimental)** en ambos sentidos y comprobar que la ventana sigue el aspecto al volver al juego. En 16:9, bajar un paso el volumen y confirmar que el tamaño se conserva.

## Nueva política de pruebas para este proyecto

El Builder verifica cada cambio en una compilación incremental y conserva la referencia de Original. Los perfiles de prueba y las capturas pre-CRT permiten aislar el compositor. Los registros distinguen un recorrido natural de una preparación que retire enemigos o cargue un estado. La revisión incluye CRT, pantalla completa y rewind cuando el entorno permite comprobarlos. Por reproducción se guarda la versión del ejecutable, la misión y área, el estado inicial, las entradas, el intervalo de fotogramas y el primer síntoma. Se adjuntan la traza de Original y 16:9, las capturas antes y después del shader cuando apliquen y el resultado de cada criterio.

```powershell
cmake --build build-widescreen-throws --config Release --target dd2recomp --parallel 6
$exe = 'build-widescreen-throws/Release/Double Dragon II CRT.exe'
python -B tools/test_widescreen_fallback.py $exe 'build-widescreen-baseline/Release/Double Dragon II CRT.exe'
python -B tools/test_widescreen_pilot.py $exe --street-entries
python -B tools/test_widescreen_pilot.py $exe --street-grab
python -B tools/test_widescreen_pilot.py $exe --scroll-continuity
python -B tools/test_widescreen_pilot.py $exe --expanded-areas
```

## Registro de implementación y verificación

| Hito | Resultado |
| --- | --- |
| WS-01 a WS-04 | Referencia de Original, lectura de tiles y atributos, anclaje inicial y composición opcional. La comparación interior encontró coincidencia exacta en 11.900 muestras de la izquierda y 11.491 de la derecha fuera de sprites. |
| WS-04a a WS-06 | Estabilización de la cámara, entrada visible del primer enemigo y anclaje físico. Se recuperó la cobertura de P1 y se corrigió la línea al retroceder. Andrés validó los fallos visuales corregidos. |
| WS-07 | Williams de la primera oleada nacen en X=442 y 474. Los primeros píxeles se vieron en X=424–425. Los Roper y Williams probados después se desplazaron 85 y 93 píxeles en sus respectivas entradas. |
| WS-08 | En la entrada del Roper mientras la cámara avanza en sentido contrario, la prueba a escala 4 pasó de cinco retrocesos a cero. El mayor salto pasó de 17 a 7 píxeles físicos y coincidió la traza del encuentro. Andrés aprobó el prototipo. |
| Escaleras de Into the Turf | Tres subidas, descensos de comprobación, balcones y llegada a Burnov con los márgenes activos y el HUD centrado. |
| Balcones de Into the Turf | La ciudad se amplía desde la primera página válida y las puertas de Linda y Williams mantienen activos los márgenes durante la animación. |
| Transición del helipuerto | Bajada confirmada por Andrés. Las tres subidas, el vuelo de llegada y la plataforma conservan el encuadre en la reproducción del Builder. |
| Ascensor de Undersea Base | Dos cruces de piso y salida del ascensor. Se comprobó el anclaje de la imagen nativa con los márgenes disponibles, incluido el tramo central sin terreno lateral compatible. |
| Lanzamientos | 240 fotogramas de margen recuperados en las misiones 1 y 4. Recarga comprobada a mitad del vuelo. |
| Cobertura integrada | Descensos y río del bosque, mansión, pasillo de la misión 8 y arena final ampliados. Sala de cintas hasta su salida, helicóptero y cinco salas de trampas centrados. |
| Entradas de Undersea Base y Forest of Death | Roper en X=442/474 y bumerán visible al cruzar la unión. Linda en X=278/302 con avance continuo hasta P1. |

La referencia original y las capturas del piloto están en `build-widescreen-baseline/`, `build-widescreen-ws06-seams/`, `build-widescreen-ws07/` y `build-widescreen-ws08/`. La compilación aprobada por Andrés se archivó en `build-widescreen-expansion/WS-08-approved.exe`.
