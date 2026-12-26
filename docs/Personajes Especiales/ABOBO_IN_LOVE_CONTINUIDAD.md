# ABOBO IN LOVE --- Biblia narrativa y protocolo de continuidad

Versión 0.3 --- 19 de diciembre de 2026

## Punto de reanudación · Love Is in the Air (Misión 2 → 3)

Hito integrado. Al terminar la Misión 2 con Abobo en P1 y Story routes activo, se reproducen P01, P02, P03 y P04 antes de cargar la Misión 3. P01 y P03 usan los maestros entregados por Andrés. P02 conserva el agarre aprobado y P04 muestra el título de la misión.

La revisión con duración doble midió **334 / 270 / 336 / 266 fotogramas** a 60 Hz. Se comprobó la secuencia con CRT Fast, la carga de una partida guardada durante P01, el comportamiento de Start y la entrada a la Misión 3. La prueba activó el evento de fin de fase. Queda pendiente una partida manual completa.

- [Cartelas, maestros y evidencia](../../assets/story/abobo-in-love/transitions/love-is-in-the-air/README.md)
- Paquete de revisión: `Double.Dragon.II.Love.Is.in.the.Air-Windows-x64-duracion-doble.zip`.
- Siguiente punto: retomar el guion de la campaña para la transición posterior a la Misión 3.

## Punto de reanudación · Windows v2.5 y revisión de Abobo

La edición Windows v2.5 ya incluye la introducción de *Abobo in Love*.
El [guion de campaña](ABOBO_IN_LOVE_GUION.md) recoge la versión de trabajo
para las tarjetas y el desenlace. Los apartados numerados conservan el
plan original de la biblia v0.3.

- **H14, agarres.** Bolo muestra a Abobo en P1 durante la sujeción, la
  elevación y el lanzamiento. La prueba en la misión 3 compara ambos
  sentidos con Billy y verifica los 8 puntos de daño y la misma trayectoria.
  Burnov usa las poses A y C. Se verificó el contacto del guante con Abobo
  en las misiones 1 y 7. [Pruebas de combate](../combat-visual-audit.md#h14--agarres-enemigos-en-abobo-in-love).
- **H15, escalera de Abobo.** El juego usa las dos fases editadas por Andrés
  con la paleta oscura y el lienzo de 32 × 56. La prueba de la escalera
  de la misión 1 cubrió las dos fases en P1 y P2.
  [Verificación visual](../combat-visual-audit.md#h15--escalera-de-abobo).
- **Revisión local.** El ejecutable de Windows está en
  `build-abobo-intro/Revision agarres Abobo/`. Las capturas de Bolo y Burnov
  están en `build-abobo-intro/verification-abobo-enemy-grabs/`.
- **Siguiente validación.** Jugar la campaña completa con Abobo en P1 y
  anotar misión, dirección del enemigo y momento de cualquier fallo de
  sprite. Consultar [PROGRESS.md](../../PROGRESS.md) para retomar el estado
  técnico y los pendientes de otros personajes.

## 1. Contexto y objetivo

Proyecto base: https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition

Campaña alternativa para Double Dragon II de NES recompilado para PC. Abobo será el protagonista de una comedia romántica de acción. Es la primera de seis campañas alternativas previstas. Se trabajará sobre la recompilación, no sobre un ROM hack tradicional.

Según el autor, el selector de personajes ya está implementado y se ha comprobado que se pueden superponer textos a las tarjetas de inicio de misión. No se ha auditado aquí el código ni verificado la rama local. No reconstruir estas funciones innecesariamente. La extracción de tarjetas originales se hará en Codex.

## 2. Dirección creativa aprobada

-   Título: ABOBO IN LOVE. Subtítulo propuesto: A Double Dragon Love Story.
-   Eslogan: ONE MAN. ONE FLOWER. TWO FISTS.
-   Abobo es bobo, bruto, ingenuo, cegado por el amor y extraordinariamente poderoso. Tiene grandes músculos, gran corazón y cerebro pequeño. Cree que el amor lo salvará y atribuye sus hazañas al poder del amor (THE POWER OF LOVE).
-   Abobo nunca sabe que protagoniza una comedia. Él cree vivir una epopeya romántica; los demás viven una película de acción. Narración solemne, imágenes absurdas, sin romper la cuarta pared ni referencias modernas.
-   Marian fue amable con él en las calles. Él confundió la bondad con amor verdadero. No son pareja; ella ama a Billy. Su rechazo debe ser amable y Abobo debe aceptarlo.
-   No pretende salvar el mundo ni destruir el crimen: quiere que liberen a Marian y sueña con conquistarla. Inicialmente cree que puede hablar con su jefe. La rebelión surge del rechazo de su petición.
-   Mantener inicialmente escenarios, orden y estética NES. Una tarjeta por misión, con introducción y desenlace de varias pantallas. Texto breve e ilustración dentro de una sola pantalla por tarjeta. Ajustar al formato real, no asumir capacidad de texto.

## 3. Portada --- concepto acordado

Abobo al estilo King Kong, gigantesco y musculoso, sosteniendo a Marian en una mano. Su expresión es enamorada y heroica; Marian está desconcertada. Propuesta: rosa en la otra mano, Billy y Jimmy abajo, helicópteros, edificios en llamas y cielo rojo. La exageración de escala es artística, no un cambio de tamaño en gameplay. Posible corazón en el logotipo. Versión de portada del mod y adaptación pixel art para pantalla de título. Texto: ABOBO IN LOVE / A DOUBLE DRAGON LOVE STORY / PRESS START. Detalles de composición pendientes de producción.

## 4. Introducción v0.2 --- APROBADA

Comenzar por el secuestro, no por el encuentro cronológico. Flashback y regreso al presente. Cinco pantallas; la extensión exacta se ajustará tras extraer las referencias.

### INTRO 01 --- El secuestro

Imagen: Marian secuestrada por los Shadow Warriors. Oscura, dramática, cercana a la intro original. Aún no revelar la comedia.

``` text
ONE DAY, THE SHADOW
WARRIORS KIDNAPPED
A YOUNG WOMAN
NAMED MARIAN.
```

ES: Un día, los Shadow Warriors secuestraron a una joven llamada Marian.

### INTRO 02 --- El secreto (gag aprobado)

Imagen: Abobo comiendo en el escondite de la banda. Un compañero le comunica la noticia. Abobo abre los ojos y deja caer una hamburguesa enorme; ingredientes suspendidos en el aire, envoltorios y comida sobre la mesa. El compañero no entiende su reacción. Capturar el instante exacto. El chiste es visual.

``` text
WHEN ABOBO HEARD
THE NEWS, HIS HEART
ALMOST STOPPED.

MARIAN?!
```

ES: Cuando Abobo escuchó la noticia, su corazón casi se detuvo. ¡¿Marian?!

### INTRO 03 --- El recuerdo

Imagen: flashback, paleta diferenciada. Marian encuentra a Abobo herido en un callejón y le pone una pequeña tirita en la frente. Él se sonroja.

``` text
MONTHS AGO, MARIAN
HAD FOUND ABOBO
WOUNDED IN AN ALLEY.

SHE HAD HELPED HIM.
```

ES: Meses atrás, Marian había encontrado a Abobo herido en un callejón. Ella lo había ayudado.

### INTRO 04 --- La gran confusión

Imagen: Marian sonríe amablemente; en la imaginación de Abobo, corazones, campanas de boda, casa y jardín. Contraste entre realidad y fantasía.

``` text
TO MARIAN, IT WAS
AN ACT OF KINDNESS.

TO ABOBO...
IT WAS TRUE LOVE.
```

ES: Para Marian, fue un gesto de bondad. Para Abobo... fue amor verdadero.

### INTRO 05 --- La decisión

Imagen: vuelta al presente. Abobo se levanta, aprieta los puños y sale; sus compañeros están desconcertados. Cree sinceramente que el jefe comprenderá sus sentimientos.

``` text
ABOBO WOULD ASK
HIS BOSS TO FREE HER.

HE WAS SURE
HE WOULD UNDERSTAND.
```

ES: Abobo pediría a su jefe que la liberara. Estaba seguro de que lo comprendería.

## 5. Tarjetas de misión

Una tarjeta al inicio de cada misión; las tarjetas 02--09 funcionan también como transición tras completar la anterior. No duplicar tarjetas de inicio y final. Nueve misiones según la estructura discutida; verificar nombres, escenarios, transiciones y dificultades en la versión local. Las dos primeras tarjetas están aprobadas narrativamente; las demás son borradores de trabajo.

### 01 --- LOVE HURTS (Into the Turf) --- APROBADA

Imagen: Abobo ante las instalaciones de la banda; compañeros bloquean la entrada. Solo quiere hablar con el jefe. Golpea a sus compañeros porque no lo dejan pasar; aún no se considera un traidor.

``` text
ABOBO JUST WANTED
TO TALK TO HIS BOSS.

NOBODY WOULD
LET HIM IN.
```

ES: Abobo solo quería hablar con su jefe. Nadie le permitía entrar.

### 02 --- LOVE TAKES FLIGHT (At the Heliport) --- APROBADA

Imagen: compañeros derrotados; un subordinado comunica por radio la negativa del jefe y el traslado al helipuerto. Abobo dimite. Evitar mostrar al jefe final prematuramente.

``` text
THE BOSS SAID NO.

MARIAN WAS BEING
TAKEN TO THE HELIPORT.

ABOBO RESIGNED.
```

ES: El jefe dijo que no. Marian estaba siendo trasladada al helipuerto. Abobo presentó su dimisión.

### 03 --- LOVE IS IN THE AIR (Battle in the Chopper)

Imagen: Abobo agarrado al helicóptero con expresión heroica y piernas agitadas por el viento.

``` text
LOVE GAVE ABOBO WINGS.

UNFORTUNATELY,
HE STILL COULD NOT FLY.
```

ES: El amor le dio alas a Abobo. Desafortunadamente, seguía sin poder volar.

### 04 --- DEEP IN LOVE (Undersea Base)

Imagen: Abobo interroga al piloto, que señala nerviosamente un mapa de la isla. Marian no iba en el helicóptero; la pista conduce a la isla. Abobo conoce las instalaciones que antes protegía.

``` text
WRONG HELICOPTER.

RIGHT ISLAND.

ABOBO WAS GETTING
CLOSER TO HIS BRIDE.
```

ES: Helicóptero equivocado. Isla correcta. Abobo estaba acercándose a su futura esposa (en su imaginación).

### 05 --- A FLOWER FOR MARIAN (Forest of Death)

Imagen: Abobo arrodillado ante una diminuta flor roja mientras se aproximan enemigos. La flor será un motivo recurrente; debe sobrevivir intacta a la aventura.

``` text
ABOBO HAD FORGOTTEN
SOMETHING IMPORTANT.

A GENTLEMAN
ALWAYS BRINGS FLOWERS.
```

ES: Abobo había olvidado algo importante. Un caballero siempre lleva flores.

### 06 --- CASTLE OF LOVE (Mansion of Terror)

Imagen: mansión siniestra; en su imaginación, Abobo es un caballero medieval montado sobre un caballo demasiado pequeño.

``` text
EVERY PRINCESS
NEEDS A HERO.

MARIAN WAS ABOUT
TO GET A VERY BIG ONE.
```

ES: Toda princesa necesita un héroe. Marian estaba a punto de recibir uno muy grande.

### 07 --- LOVE IS PAIN (Trap Room)

Imagen: Abobo sudando ante un precipicio o plataformas móviles, protegiendo su flor. Chiste sobre la dificultad de los saltos originales.

``` text
ABOBO WOULD DIE
FOR MARIAN.

BUT HE WOULD RATHER
NOT JUMP FOR HER.
```

ES: Abobo moriría por Marian. Pero preferiría no tener que saltar por ella.

### 08 --- LOVE TRIANGLE (The Double Illusion)

Imagen: Billy frente a Abobo, que esconde la flor. Billy cree que Abobo participa en el secuestro; Abobo cree que Billy quiere arruinar su momento heroico. Propuesta pendiente: Billy como jefe especial sustituyendo los dobles originales, solo si resulta viable. Alternativa: mantener los dobles e interpretar la escena como ilusión del rival.

``` text
ABOBO HAD FACED
MANY TERRIBLE ENEMIES.

BUT NOW HE FACED
HIS WORST NIGHTMARE.

MARIAN'S BOYFRIEND.
```

ES: Abobo se había enfrentado a muchos enemigos terribles. Pero ahora se enfrentaba a su peor pesadilla: el novio de Marian.

### 09 --- THE FINAL DATE (Final Confrontation?)

Imagen: antiguo jefe en su trono; Abobo herido, ropa destrozada, flor intacta.

``` text
ONE LAST ENEMY.

ONE PERFECT FLOWER.

ABOBO WAS READY
FOR HIS FIRST DATE.
```

ES: Un último enemigo. Una flor perfecta. Abobo estaba preparado para su primera cita.

## 6. Desenlace --- concepto aprobado; textos y montaje pendientes

Abobo derrota al jefe, rescata a Marian y le entrega la flor. Se declara (posiblemente le pide matrimonio). Marian agradece su ayuda pero no corresponde a sus sentimientos. Se marcha con Billy. Abobo acepta el rechazo. La derrota sentimental contrasta con su victoria física.

### FINAL 01 --- El héroe

Imagen: Abobo arrodillado, sonrojado, ofreciendo la flor.

``` text
ABOBO DEFEATED
THE SHADOW WARRIORS.

HE SAVED MARIAN.

AND FINALLY ASKED
HER TO MARRY HIM.
```

ES: Abobo derrotó a los Shadow Warriors. Salvó a Marian. Y finalmente le pidió matrimonio.

### FINAL 02 --- La respuesta

Imagen: Marian sonríe con amabilidad y pone una mano sobre su hombro.

``` text
THANK YOU, ABOBO.
YOU ARE A GOOD FRIEND.
```

ES: Gracias, Abobo. Eres un buen amigo. Variante propuesta: THANK YOU, ABOBO. / YOU ARE LIKE / A BROTHER TO ME.

### FINAL 03 --- La derrota definitiva

Imagen: lágrima enorme, corazón roto; Marian se marcha con Billy.

``` text
ABOBO HAD NEVER
SUFFERED SUCH
A TERRIBLE DEFEAT.

HE WAS STILL SINGLE.
```

ES: Abobo jamás había sufrido una derrota tan terrible. Seguía soltero. Variante de montaje: THE POWER OF LOVE HAD FAILED. / GAME OVER. Posible barra de vida vacía y sonido de derrota, solo como gag; nunca perder progreso real.

### EPÍLOGO --- A NEW BEGINNING (gag final APROBADO)

Abobo está deprimido en una hamburguesería, sin apetito. Linda aparece y pregunta si está soltero. Abobo se sonroja y deja caer otra hamburguesa, repitiendo la escena de la introducción. No confirmar una relación: dejar abierta la posibilidad. El principio y el final se reflejan visualmente.

``` text
HEY, BIG GUY...

ARE YOU SINGLE?
```

ES: Oye, grandullón... ¿Estás soltero? Remate aprobado como concepto: THE POWER OF LOVE RETURNS! Posible CONTINUE? / THE END...? como efecto narrativo, pendiente de decidir. Abobo puede derrotar a cualquiera, pero nunca consigue terminarse una hamburguesa cuando se enamora.

## 7. Dirección artística y recursos

Pixel art cinematográfico fiel a NES, contraste dramático y humor visual. Referencias: King Kong, La Bella y la Bestia, cine de acción de los 80, escenas cinematográficas de Ninja Gaiden. Resolución de referencia NES 256×240, área visible NTSC habitual 256×224, tiles 8×8; verificar dimensiones efectivas, recorte, relación de aspecto y fuente en la recompilación. No imponer una plantilla sin medir las capturas. Textos ingleses en mayúsculas, traducción española de referencia. Mantener texto separado de imagen si el sistema existente lo permite. La flor aparece desde misión 5; opcional icono HUD sin función jugable. Posibles animaciones discretas, música romántica de 8 bits y ataque especial THE POWER OF LOVE, todos opcionales.

## 8. Estado técnico y próximos hitos

Confirmado por el autor: selector de personajes y superposición de textos. Pendiente de comprobar: reemplazo de ilustraciones, intro y finales por personaje, títulos, eventos de transición, Billy como enemigo, reordenación de pantallas, recursos externos y persistencia de selección. No dar por implementado un cargador de mods. La estructura de archivos y un Story Manager externo son ideas, no requisitos aprobados. Preservar campaña original y CRT, controles, guardado y demás funcionalidades existentes. No modificar ROM ni distribuir recursos del juego sin autorización adecuada. Verificar licencia del repositorio antes de distribuir.

Hito 0: inspección local de solo lectura, rama, estado git, arquitectura, documentación y protocolo de continuidad existente. No sobrescribir cambios del usuario. Hito 1: extraer capturas originales exactas de intro, nueve tarjetas de inicio y final; PNG sin filtro ni escalado si es posible. Guardar referencias localmente y registrar origen, versión, resolución, evento, límites de texto, zona de imagen, fuente, paleta y controles. Comprobar diferencias por dificultad (en el original occidental se discutió que Practice/Warrior/Supreme Master limitan el recorrido; verificar en esta compilación). No inventar capturas ni confundir gameplay con tarjetas. Hito 2: presentar plantilla medida y plan mínimo de integración; solicitar aprobación antes de cambios de código. Comenzar por las cinco pantallas de introducción aprobadas. Crear ilustraciones solo cuando el usuario decida comenzar producción. Hito 3: prototipo de una tarjeta, comprobar legibilidad, navegación, CRT, transiciones y que no afecta campaña original. Luego extender a intro completa. Hito 4: tarjetas de misión 01--09, revisar borradores con usuario; final y epílogo; pruebas de regresión. Documentar cambios, pruebas y pendientes en cada hito.

Inventario provisional: 1 portada + 5 intro + 9 misiones + 3 desenlace + 1 epílogo = 19 pantallas, sin contar posibles pantallas adicionales de cierre. No es un límite técnico ni una obligación de producirlas todas ahora.

## 9. Instrucción de arranque para Codex

Lee este archivo completo como documento de continuidad. Respeta las decisiones aprobadas y distingue los borradores. Inspecciona el repositorio local y su protocolo de continuidad antes de actuar. En esta sesión comienza únicamente por el hito 0 y el plan de extracción del hito 1; no implementes la campaña ni modifiques el ejecutable sin mi autorización. Informa de qué existe realmente, dónde están las funciones pertinentes, cómo obtener las tarjetas originales y qué limitaciones has comprobado. No repitas trabajos ya hechos. Propón el siguiente hito y espera mi aprobación. Mantén este documento actualizado cuando yo apruebe cambios.
