# Guía maestra de implementación · Widescreen 16:9 para DD2 CRT

El prototipo de la calle de la misión 1 y la primera bajada del helipuerto superaron las pruebas de Andrés. El Builder comprobó después las escaleras de la misión 1, las tres subidas del helipuerto hasta la plataforma y el ascensor de Undersea Base. La compilación vigente y el estado de las pruebas se registran en [PROGRESS.md](../PROGRESS.md#widescreen-169--estado-actual).

## Funcionamiento aprobado

- **Activación.** Usar **Escape → Mods → Display → Widescreen 16:9 (experimental)**. El paquete público Preview 1 arranca con la opción activada, Billy, pantalla completa sin bordes y CRT Fast. Las compilaciones de desarrollo conservan el ajuste inicial desactivado. En Original, la captura nativa, la presentación y la traza coincidieron con la referencia de 3.000 fotogramas.
- **Presentación.** Un lienzo de 426 × 240 a escala 1 y sin recorte muestra 85 píxeles adicionales por lado cuando el plano nativo está centrado. Al llegar al extremo del mapa, la vista se ancla al terreno. El HUD conserva su posición centrada. Las escenas sin terreno admisible usan el plano centrado, incluidos los menús y las salas estrechas.
- **Entradas.** En oleadas aprobadas, el mod ajusta la X de los enemigos antes de su primer tick de IA para que aparezcan desde un extremo. La IA nativa los lleva a P1. El mod conserva el guion, la altura y las colisiones. Al cambiar de modo o cargar una partida, los actores existentes conservan su posición actual.
- **Movimiento de P1.** La ampliación del área jugable queda aplazada. Durante una oleada con cámara fija, la simulación sigue limitando a P1 al marco nativo. En la primera calle se midió el intervalo X=16–239 con la cámara en X=0.

## B. Investigación y evidencia

El cargador nativo consulta el índice de área en `$0422`, resuelve su tabla de páginas en `$C933` y abre el descriptor de cada página en `$C9D8`. Cada descriptor identifica el banco PRG, la tabla de punteros de filas, los atributos, la paleta y el juego de patrones. El visor lee los datos de la ROM local mediante el acceso de solo lectura del motor. La traza del piloto relacionó las lecturas del productor en `$C280–$C290` con la subida de columnas en `$C720`. [Orden y traza de WS-01](widescreen-builder-ws01.md#5-resultado-del-builder--ws-01-verificado).

Super Mario Bros. NESRecomp aportó referencias de costuras, control por escena y validación del terreno. Mega Man 2 NESRecomp aportó referencias para separar anclaje de cámara, presentación de sprites y activación de actores. El catálogo de DD2 se verifica mediante capturas y trazas de este juego. [Diseño de Super Mario](https://github.com/mstan/SuperMarioBrosNESRecomp/blob/235a073b41d9aa35689d2c8170a6a60f2b1376a2/docs/WIDESCREEN.md) · [Diseño de Mega Man 2](https://github.com/mstan/MegaMan2NESRecomp/blob/af3be0da17f7b1072d8be26a369d5425ab92dfb1/docs/WIDESCREEN.md) · [Desensamblado consultado de DD2](https://github.com/cyneprepou4uk/NES-Games-Disassembly/tree/df2c8e55e7f13e5792482527db9e7c9e4a84c6e1/Double%20Dragon%20II).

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
| 3 · Battle in the Chopper | Presentación centrada comprobada en el interior del helicóptero. | Guion nativo. |
| 4 · Undersea Base | Tramo superior, ascensor y salida inferior de la primera área. La sala de cintas y su salida se presentan centradas. | Los primeros Roper nacen en X=442 y 474. Su bumerán cruza desde el margen hacia el encuadre nativo. |
| 5 · Forest of Death | Tramo superior de 1.024 px y río de 768 px, con continuidad en la caída y en la subida posterior. La máquina de vapor conserva la imagen centrada hasta la salida. | Linda nace en X=278 y 302. El segundo valor es el límite que admite la IA antes del desnivel. Ambas entradas se dibujan en el margen desde el comienzo. |
| 6 · Mansion of Terror | Tres páginas de 768 px. Se preservan las llamas y plataformas animadas del centro, incluido el segundo tramo. | Guion nativo. |
| 7 · Trap Room | Presentación centrada comprobada en las cinco salas. | Guion nativo. |
| 8 · The Double Illusion | Tramo superior hasta X=511, bajada al piso inferior y avance hasta el extremo de cámara en X=767. | Primera oleada de Chin. Los dos actores nacen en X=442 y 474, frente a X=272 y 296 en Original, con la misma altura. Se comprobó el contacto con P1. |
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

### Combate final y créditos

La prueba partió de un guardado preparado de Supreme Master antes de confirmar la cartela de la misión 9. Las entradas de mando acercaron a P1 a Marion en X=176 y carril 80, confirmaron el diálogo y derrotaron al Shadow Warrior con su vida nativa. Original y 16:9 produjeron la misma traza en 12.200 fotogramas. El desenlace empezó en el fotograma 14632, los créditos en el 17539 y la pantalla final en el 20912.

Cuando el guion oscurece por completo el fondo del rescate o de la arena, el compositor conserva la posición centrada de los actores. En el destello gris del golpe final conserva el ancho de la arena y compone el terreno con la máscara de color de la PPU. Se compararon 132 muestras del duelo, incluidas 124 panorámicas y ocho apagones centrados. En 27 muestras el jefe se vio en el margen derecho. Ocho capturas del epílogo, los créditos y la pantalla final coincidieron con Original centrado. También pasaron los 3.000 fotogramas de referencia y la regresión del agarre de Roper con Billy y Abobo.

La compilación de este hito está en `build-widescreen-finale/Release/Double Dragon II CRT.exe`. El informe está en `build-widescreen-finale/evidence/mission9-cleared-verification.json`. `mission9_verify_to_credits.py` y `mission9_verify_presentation.py`, en `build-widescreen-throws/evidence/`, repiten el recorrido y las comparaciones de imagen.

## Trabajo pendiente y orden de implementación

| Orden | Hito | Trabajo pendiente | Criterio de cierre |
| --- | --- | --- | --- |
| 1 | Validación de pantalla | Reproducir las tres subidas de la misión 2, las puertas de la azotea de la misión 1 y el ascensor de la misión 4 con CRT en la configuración de Andrés. | Confirmar continuidad de márgenes, HUD centrado y sprites completos en las uniones. |

El Builder ejecuta las pruebas autónomas de cada cambio. Andrés aporta la comprobación en su configuración de CRT. La ampliación del movimiento de P1 durante los bloqueos de cámara sigue aplazada según la decisión de alcance anterior.

## Nueva política de pruebas para este proyecto

El Builder verifica cada cambio en una compilación incremental y conserva la referencia de Original. Los perfiles de prueba y las capturas pre-CRT permiten aislar el compositor. Los registros distinguen un recorrido natural de una preparación que retire enemigos o cargue un estado. La revisión incluye CRT, pantalla completa y rewind cuando el entorno permite comprobarlos.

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
