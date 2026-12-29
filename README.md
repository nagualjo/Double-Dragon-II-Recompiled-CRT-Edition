# Double Dragon II Recompiled · CRT Edition

<p align="center">
  <strong>Vuelve a las calles de Double Dragon II. Esta vez puedes ver venir la pelea.</strong><br>
  <em>Return to the streets of Double Dragon II. This time, you can see the fight coming.</em>
</p>

<p align="center">
  <strong>3WW MODE · ¡ESTO ES LA TERCERA GUERRA MUNDIAL!</strong><br>
  ¿DD2 te pareció demasiado sencillo? El triple de enemigos. ¡El triple de diversión!<br>
  <em>World War III hits the streets. Was DD2 too easy? Triple the enemies. Triple the fun.</em>
</p>

<a name="download"></a>

<p align="center">
  <a href="https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/releases/latest"><strong>Descarga oficial para Windows x64 / Official Windows x64 download</strong></a>
</p>

<p align="center">
  <a href="#español">Español</a> · <a href="#english">English</a> · <a href="#galería--gallery">Galería / Gallery</a> · <a href="docs/hitos/README.md">Historia técnica / Engineering history</a><br>
  ROM de NES requerida / Requires a NES ROM · <strong>USA Rev 1</strong>
</p>

<p align="center">
  <img src="packaging/widescreen-preview-street.png" alt="Billy y un Roper frente a frente en la primera calle, con el escenario ampliado y el HUD centrado / Billy faces a Roper on the first street with expanded scenery and a centered HUD" width="900">
</p>

<p align="center"><em>Into the Turf · Captura de juego / Gameplay capture · Widescreen 16:9</em></p>

## Español

*Double Dragon II: The Revenge* de NES, recompilado para PC. Pelea con Billy y Jimmy, invita a un segundo jugador en local o ponte del otro lado del combate con seis rivales jugables. La capa **CRT Edition** añade suavizado de cámara y personajes, filtros de tubo y una vista panorámica opcional.

[Jugar](#instalación-y-primer-arranque) · [3WW Mode](#3ww-es) · [Mods](#mods-y-añadidos) · [Controles](#controles) · [Compilar](#compilar-desde-el-código-fuente)

### Instalación y primer arranque

<a name="requisito-de-rom"></a>

**Necesitas Windows x64 y tu propio volcado de *Double Dragon II: The Revenge* para NES, USA Rev 1.** El ZIP se distribuye sin ROM. El launcher comprueba la revisión antes de habilitar **PLAY**.

1. Abre la [descarga](#download), elige el ZIP con `Windows-x64` en el nombre bajo **Assets** y extrae la carpeta completa. Deja el ejecutable junto a `assets`, `mods/packages` y las DLL.
2. Abre **Double Dragon II CRT.exe** y selecciona tu archivo `.nes` en **Dashboard**. Para jugar en pareja, asigna el segundo mando en **Controller** antes de pulsar **PLAY**.
3. En la pantalla de título, elige **1P PLAY** o **2P PLAY**. **Esc** o **RB** abre el menú durante la partida.

La edición oficial **3WW Mode** arranca con el mod activo, Widescreen 16:9, CRT Fast y pantalla completa sin bordes. P1 empieza con Abobo y Story Routes. El ajuste para el mando Xbox por Bluetooth se aplica al abrir el ejecutable.

### MODS y añadidos

| Añadido | Desde | Qué cambia al jugar |
| --- | --- | --- |
| [**3WW Mode**](#3ww-es) | Edición 3WW | Las bandas mandan refuerzos desde la primera calle. Triplica el total de enemigos en 55 encuentros, en solitario o en cooperativo local. |
| [**Widescreen 16:9**](#modo-panorámico) | v1.0 del mod | La calle se abre a ambos lados. Ves acercarse oleadas seleccionadas desde los extremos y puedes seguir un lanzamiento más allá del encuadre original. |
| [**Fixed attack buttons**](#botones-de-ataque-fijos) | v2.2 | Gira en medio de la pelea y conserva el golpe en la misma mano. **A** da el puñetazo y **B** la patada hacia atrás con Billy y Jimmy. |
| [**Level select**](#selector-de-niveles) | v2.3 | Empieza en cualquiera de las nueve misiones. Ve directo al helipuerto, vuelve al bosque o repite el tramo que quieres dominar. |
| [**Character select**](#selector-de-personajes) | v2.4 | Seis antiguos rivales pasan a tu mando. Cada uno tiene dos ataques normales y un especial. Elige a dos distintos para jugar en pareja o repite luchador. |
| [**Story Routes**](#rutas-narrativas) | v2.5 | P1 decide la historia que comparten los dos jugadores. Al elegir a Abobo, aparecen escenas propias que enlazan sus primeras misiones. |
| [**Abobo in Love**](#abobo-in-love) | Desde v2.5 | El secuestro de Marian, contado desde el lado de Abobo. Seis ilustraciones abren *Love Hurts* y dos transiciones inéditas acompañan el camino hasta la misión 3. |

<a name="3ww-es"></a>

#### 3WW Mode · La tercera guerra mundial

Las bandas han tomado la ciudad. Derribas a los primeros Williams, das un paso hacia la derecha y ya vienen los siguientes. La primera pelea crece de **3 a 9 enemigos en solitario** y de **4 a 12 en cooperativo local**. Cuando se abre una puerta, deja a alguien cubriendo la salida.

<p align="center">
  <a href="assets/images/3ww-mode-street.png"><img src="assets/images/3ww-mode-street.png" alt="Billy y Jimmy combaten a los Williams durante el último grupo de la primera oleada de 3WW" width="812"></a>
</p>

Los refuerzos llegan en **55 encuentros** de las misiones 1 a 8, incluidas nueve oleadas con puertas. Entran conforme se liberan puestos, con hasta dos rivales activos a la vez. Los dobles y el combate final conservan su secuencia original. Si quieres volver a las oleadas clásicas, apaga **3WW Mode** en **Esc → Mods → Gameplay** antes de iniciar la partida. [Diseño y pruebas de 3WW](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/blob/3ww-preview-1/docs/3ww-mode.md).

#### Modo panorámico

<p align="center">
  <a href="assets/images/widescreen-mode.png"><img src="assets/images/widescreen-mode.png" alt="Menú Mods con Widescreen 16:9 activado" width="720"></a>
</p>

En **Esc → Mods → Display**, elige **Widescreen 16:9** u **Original**. El lienzo de 426 × 240 muestra 85 píxeles más a cada lado cuando la vista original está centrada. El terreno sale del propio mapa y el HUD queda en su sitio. Las salas estrechas, las cartelas y los créditos conservan su encuadre. Preview 1 tiene recorridos y límites documentados por misión. [Del piloto a Preview 1](docs/hitos/widescreen-piloto.md) · [Cobertura por escena](docs/widescreen-maestro.md#cobertura-de-la-ampliación) · [Verificación ampliada](docs/hitos/widescreen-verificacion.md).

#### Selector de personajes

<p align="center">
  <a href="assets/images/character-select-menu.png"><img src="assets/images/character-select-menu.png" alt="Desplegable Player 1 character con Billy y los seis rivales jugables" width="720"></a>
</p>

Antes de confirmar **1P PLAY** o **2P PLAY**, activa **Character select** en **Esc → Mods** y elige el luchador de P1 o P2. Las partidas nuevas toman esa elección. **Continue** y los guardados recuperan la pareja de la partida. Los seis pueden usar armas y agarrar rivales aturdidos. Pulsa **Arriba + un botón de ataque** para el especial y **A+B** para saltar.

| Luchador | Primer ataque | Segundo ataque | Especial |
| --- | --- | --- | --- |
| Linda | Puñetazo | Patada | Codazo |
| Chin Taimei | Golpe con arma | Patada baja | Voltereta con cambio de carril |
| Ninja Boss | Puñetazo | Patada | Estrella ninja |
| Abobo | Puñetazo | Patada en avance | Puñetazo fuerte |
| Burnov | Puñetazo | Puñetazo fuerte | Embestida |
| Right Arm | Puñetazo | Segundo golpe | Embestida |

Un luchador especial en cualquiera de los puestos abre las nueve misiones en cualquier dificultad. En **2P B**, los ataques también pueden alcanzar a tu compañero. [Movimientos y pruebas](docs/character-select.md) · [Auditoría visual del combate](docs/combat-visual-audit.md).

#### Rutas narrativas

<p align="center">
  <a href="assets/images/story-routes-menu.png"><img src="assets/images/story-routes-menu.png" alt="Menú Mods del launcher con Story routes seleccionado" width="720"></a>
</p>

Activa **Story routes** en **Mods** antes de empezar. El luchador de **P1** determina las escenas que verá el equipo, también en cooperativo. **Continue** y los guardados recuperan la ruta ya iniciada. [Cómo se elige, guarda y recupera la ruta](docs/story-routes.md).

#### Abobo in Love

<p align="center">
  <img src="assets/story/abobo-in-love/transitions/love-is-in-the-air/abobo-m02-m03-p03-vigente-cartela-256x240.png" alt="Cartela de Love Is in the Air donde Abobo cuelga del patín de un helicóptero" width="384">
</p>

Marian ha sido secuestrada para tenderle una trampa a Billy. Cuando Abobo se entera, decide enfrentarse a su propia banda. Ponlo en **P1**, activa **Story Routes** e inicia una partida nueva en la primera misión para ver la introducción.

Las ilustraciones se leen en cartelas de **256 × 240**, con texto compuesto con los glifos del cartucho. **Love Takes Flight** lleva a Abobo de la calle al helipuerto y **Love Is in the Air** enlaza el helipuerto con el interior del helicóptero. Es la primera ruta ilustrada de *Six Paths of Revenge*. Los otros cinco luchadores comparten por ahora la historia original. [Arte, guion e integración](docs/hitos/abobo-in-love.md) · [Guía de campañas](docs/Personajes%20Especiales/README.md).

#### Botones de ataque fijos

<p align="center">
  <a href="assets/images/fixed-attack-buttons.png"><img src="assets/images/fixed-attack-buttons.png" alt="Menú en juego con Fixed attack buttons activado" width="650"></a>
</p>

Activa **Fixed attack buttons** en **Esc → Mods** para ambos jugadores. Con Billy y Jimmy, **A** golpea hacia delante y **B** patea hacia atrás. Pulsa los dos botones para saltar o **A** al levantarte para ejecutar el uppercut. Con luchadores especiales, **A** y **B** mantienen el primer y el segundo ataque de su repertorio. [Cómo se verificaron los botones y el uppercut](docs/fixed-controls.md#botones-de-ataque-fijos-para-dd2).

#### Selector de niveles

<p align="center">
  <a href="assets/images/level-select.png"><img src="assets/images/level-select.png" alt="Desplegable Starting mission con las nueve misiones y Forest of Death resaltada" width="650"></a>
</p>

Activa **Level select** en **Esc → Mods**, abre **Starting mission** y elige una misión con la cruceta o las flechas. Confirma y empieza una partida nueva desde la pantalla de título. **Continue** y los guardados conservan el progreso de su partida. [Las nueve misiones, sus áreas y las pruebas del mod](docs/level-select.md#selector-de-niveles-para-dd2).

<a name="ajustes-en-juego"></a>

### CRT Edition y ajustes de imagen

<p align="center">
  <a href="assets/images/launcher-display.jpg"><img src="assets/images/launcher-display.jpg" alt="Ajustes Display del launcher para elegir el filtro CRT y el modo de pantalla" width="430"></a>
  <a href="assets/images/runtime-menu.jpg"><img src="assets/images/runtime-menu.jpg" alt="Ajustes Smooth scrolling del menú en juego para suavizado y cadencia de presentación" width="430"></a>
</p>

- **Cámara y personajes más suaves.** El fondo y los sprites pueden desplazarse por fracciones de píxel entre cuadros de la NES. En **Esc → Smooth scrolling** puedes elegir el suavizado y solicitar 120, 180 o 240 imágenes de presentación por segundo. La simulación sigue cerca de 60 Hz, y la cadencia de pantalla depende del equipo y de sus ajustes.
- **Una pelea más legible.** En **Esc → Picture**, el modo sin parpadeo dibuja todos los sprites, la línea del HUD permanece estable y el recorte oculta los bordes de desplazamiento. También puedes ajustar el recorte para que se vea más del cuadro.
- **Elige el tubo.** En **Settings → Display → Shader**, **CRT Fast** añade líneas y una máscara RGB ligera, **Soft** difunde el brillo, **Warm** recuerda al vídeo compuesto y **Sharp** acentúa los píxeles. **None** muestra la imagen directa. [Presets y requisitos gráficos](assets/shaders/README.md).
- **Vuelve al salto que querías clavar.** Guarda el estado de la partida en una de las doce ranuras o retrocede con rewind. Puedes cambiar pantalla completa, escala entera y VSync desde los ajustes.

### Controles

| Acción | Teclado | Mando Xbox |
| --- | --- | --- |
| Moverse | Flechas | Cruceta o stick izquierdo |
| A / B de NES | Z / X | A / X |
| Select / Start | `\` / Enter | Back / Start |
| Menú | Esc | RB |
| Guardar o cargar / Rewind | F7 / F8 | Back + L3 / Back + R3 |
| Avance rápido | Mantener Tab | Mantener RT |
| Pantalla completa / Captura | F11 / F12 | Configurable |

Puedes reasignar los botones en **Controller** antes de jugar. Si usas dos mandos, asigna el segundo a **Player 2** en esa página. [Manual completo de Windows](packaging/windows/README.txt).

### Detrás del port

El proyecto empezó con el deseo de volver a jugar un favorito de la infancia. **NESRecomp** traduce el programa 6502 del cartucho a C y modela la PPU, la APU y el resto del hardware de NES. El compositor presenta la imagen que resulta de esa ejecución. Los mods se aplican al jugar y el archivo `.nes` permanece intacto.

La historia técnica reúne once hitos, desde las primeras mediciones de cámara hasta la composición panorámica. Incluye las tablas de misiones del desensamblado, comparaciones de trazas y el trabajo de desarrollo asistido por IA. [Índice técnico](docs/hitos/README.md) · [Arquitectura](docs/architecture.md) · [Caso de estudio de Widescreen](docs/portafolio-dd2-widescreen.md) · [Estado actual](PROGRESS.md).

¿Encontraste algo que podamos mejorar? Incluye el nombre de la compilación, la misión, lo que hiciste y, si afecta a la imagen, el shader y el modo de pantalla. [Reportar un fallo o proponer una mejora](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/issues/new/choose).

---

## English

*Double Dragon II: The Revenge* for NES, recompiled for PC. Fight as Billy and Jimmy, bring a friend for local co-op, or step into the fight as one of six former rivals. **CRT Edition** adds smoother camera and character motion, tube-style filters and an optional widescreen view.

[Play](#installation--first-launch) · [3WW Mode](#3ww-en) · [Mods](#mods-and-additions) · [Controls](#controls) · [Build](#building-from-source)

### Installation & first launch

<a name="rom-requirement"></a>

**You need Windows x64 and your own *Double Dragon II: The Revenge* NES dump, USA Rev 1.** The ZIP ships without a ROM. The launcher checks the revision before enabling **PLAY**.

1. Open the [download](#download), pick the ZIP with `Windows-x64` in its name under **Assets**, and extract the whole folder. Keep the executable with `assets`, `mods/packages` and the DLLs.
2. Open **Double Dragon II CRT.exe** and select your `.nes` file in **Dashboard**. For co-op, assign the second controller under **Controller** before choosing **PLAY**.
3. Choose **1P PLAY** or **2P PLAY** on the title screen. Press **Esc** or **RB** to open the in-game menu.

The official **3WW Mode** edition starts with the mod enabled, 16:9 Widescreen, CRT Fast and borderless fullscreen. P1 starts as Abobo with Story Routes. The Xbox Bluetooth controller fix loads when you open the executable.

### Mods and additions

| Addition | Since | What changes in play |
| --- | --- | --- |
| [**3WW Mode**](#3ww-en) | 3WW Edition | The gangs call in reinforcements from the first street. Triple the enemy count across 55 encounters in solo play or local co-op. |
| [**Widescreen 16:9**](#widescreen-mode) | Mod v1.0 | The street opens up on both sides. Watch selected waves enter from the edges and follow a throw beyond the original frame. |
| [**Fixed attack buttons**](#fixed-attack-buttons) | v2.2 | Turn in the middle of a fight and keep the same attack buttons. For Billy and Jimmy, **A** punches and **B** kicks backward. |
| [**Level select**](#level-select) | v2.3 | Start on any of the nine missions. Head straight for the heliport, return to the forest or practise the section you want to master. |
| [**Character select**](#character-select) | v2.4 | Six former rivals take the lead. Each brings two regular attacks and a special. Bring two different fighters to co-op or choose the same one twice. |
| [**Story Routes**](#story-routes) | v2.5 | P1 chooses the story for both players. Pick Abobo to see his own scenes between the early missions. |
| [**Abobo in Love**](#abobo-in-love-1) | Since v2.5 | See Marian's kidnapping from Abobo's side. Six illustrations open *Love Hurts*, followed by two original transitions on the way to Mission 3. |

<a name="3ww-en"></a>

#### 3WW Mode · World War III

The gangs have taken the city. Drop the first Williams, take a step down the street and the next ones are already on their way. The opening fight jumps from **3 to 9 enemies solo** and **4 to 12 in local co-op**. When a door opens, have someone cover it.

<p align="center">
  <a href="assets/images/3ww-mode-street.png"><img src="assets/images/3ww-mode-street.png" alt="Billy and Jimmy fight the Williams during the last group of 3WW's opening wave" width="812"></a>
</p>

Reinforcements arrive in **55 encounters** across Missions 1–8, including nine door waves. They enter as slots free up, with up to two enemies active at once. The mirror fights and final boss keep their original sequences. To return to classic waves, turn off **3WW Mode** under **Esc → Mods → Gameplay** before starting a game. [3WW design and tests](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/blob/3ww-preview-1/docs/3ww-mode.md).

#### Widescreen mode

<p align="center">
  <a href="assets/images/widescreen-mode.png"><img src="assets/images/widescreen-mode.png" alt="In-game Mods menu with Widescreen 16:9 enabled" width="720"></a>
</p>

Under **Esc → Mods → Display**, select **Widescreen 16:9** or **Original**. The 426 × 240 canvas adds 85 pixels on each side when the original view is centered. Scenery comes from the game's own map and the HUD stays centered. Narrow rooms, title cards and credits keep their framing. Preview 1's tested routes and scene limits are recorded in the project notes. [Pilot to Preview 1](docs/hitos/widescreen-piloto.md) · [Scene coverage](docs/widescreen-maestro.md#cobertura-de-la-ampliación) · [Extended verification](docs/hitos/widescreen-verificacion.md).

#### Character select

<p align="center">
  <a href="assets/images/character-select-menu.png"><img src="assets/images/character-select-menu.png" alt="Player 1 character dropdown showing Billy and the six playable rivals" width="720"></a>
</p>

Enable **Character select** under **Esc → Mods**, then choose a fighter for P1 or P2 before confirming **1P PLAY** or **2P PLAY**. The selection applies to new games. **Continue** and saved games restore the pair already in play. All six fighters can use weapons and grab stunned enemies. Press **Up + one attack button** for the special and **A+B** to jump.

| Fighter | First attack | Second attack | Special |
| --- | --- | --- | --- |
| Linda | Punch | Kick | Elbow |
| Chin Taimei | Weapon strike | Low kick | Flip across lanes |
| Ninja Boss | Punch | Kick | Ninja star |
| Abobo | Punch | Advancing kick | Heavy punch |
| Burnov | Punch | Heavy punch | Shoulder charge |
| Right Arm | Punch | Follow-up strike | Shoulder charge |

A special fighter in either slot opens all nine missions on any difficulty. In **2P B**, your attacks can also hit your partner. [Move tests](docs/character-select.md) · [Combat visual audit](docs/combat-visual-audit.en.md).

#### Story Routes

<p align="center">
  <a href="assets/images/story-routes-menu.png"><img src="assets/images/story-routes-menu.png" alt="Launcher Mods menu with Story routes selected" width="720"></a>
</p>

Enable **Story routes** under **Mods** before starting. **P1's** fighter determines which scenes the team sees, including in local co-op. **Continue** and saved games restore the route already in progress. [How route selection and saves work](docs/story-routes.md).

#### Abobo in Love

<p align="center">
  <img src="assets/story/abobo-in-love/transitions/love-is-in-the-air/abobo-m02-m03-p03-vigente-cartela-256x240.png" alt="Love Is in the Air story card with Abobo hanging from a helicopter skid" width="384">
</p>

Marian has been kidnapped to lure Billy into a trap. When Abobo hears the news, he turns against his own gang. Choose him as **P1**, enable **Story Routes** and start a new game on Mission 1 to see his opening.

The illustrations appear on **256 × 240** cards set in the cartridge's own glyphs. **Love Takes Flight** leads from the street to the heliport. **Love Is in the Air** takes over at the end of Mission 2 and leads into the helicopter. This is the first illustrated route in *Six Paths of Revenge*. The other five fighters currently share the original story. [Artwork, script and integration](docs/hitos/abobo-in-love.md) · [Campaign guide](docs/Personajes%20Especiales/README.md).

#### Fixed attack buttons

<p align="center">
  <a href="assets/images/fixed-attack-buttons.png"><img src="assets/images/fixed-attack-buttons.png" alt="In-game menu with Fixed attack buttons enabled" width="650"></a>
</p>

Turn on **Fixed attack buttons** under **Esc → Mods** for both players. With Billy and Jimmy, **A** punches forward and **B** kicks backward. Press both to jump, or press **A** while rising for the uppercut. For special fighters, **A** and **B** keep their first and second attacks. [Button and uppercut verification](docs/fixed-controls.md).

#### Level select

<p align="center">
  <a href="assets/images/level-select.png"><img src="assets/images/level-select.png" alt="Starting mission dropdown showing all nine missions with Forest of Death highlighted" width="650"></a>
</p>

Enable **Level select** under **Esc → Mods** and open **Starting mission**. Choose a mission with the D-pad or arrows, confirm it and start a new game from the title screen. **Continue** and saved games keep their existing progress. [Mission and area table](docs/level-select.md).

<a name="in-game-settings"></a>

### CRT Edition and picture settings

<p align="center">
  <a href="assets/images/launcher-display.jpg"><img src="assets/images/launcher-display.jpg" alt="Launcher Display settings for CRT filters and window mode" width="430"></a>
  <a href="assets/images/runtime-menu.jpg"><img src="assets/images/runtime-menu.jpg" alt="In-game Smooth scrolling settings for smoothing and presentation rate" width="430"></a>
</p>

- **Smoother camera and characters.** Scenery and sprites can move by fractions of a pixel between NES frames. Under **Esc → Smooth scrolling**, choose your smoothing options and request 120, 180 or 240 display pictures per second. The NES simulation stays near 60 Hz, and the display rate depends on hardware and settings.
- **A clearer fight.** Under **Esc → Picture**, flicker reduction keeps sprites visible, the HUD line stays steady and overscan cropping hides the scrolling edges. Adjust the crop to see more of the picture.
- **Pick your CRT look.** Under **Settings → Display → Shader**, **CRT Fast** adds lightweight scanlines and an RGB mask, **Soft** diffuses the glow, **Warm** evokes composite video and **Sharp** crisps up the pixels. Choose **None** for the direct picture. [Presets and graphics requirements](assets/shaders/README.md).
- **Take another shot at that jump.** Use the twelve save-state slots or rewind through the action. Fullscreen, integer scaling and VSync are available from the settings.

### Controls

| Action | Keyboard | Xbox controller |
| --- | --- | --- |
| Move | Arrow keys | D-pad or left stick |
| NES A / B | Z / X | A / X |
| Select / Start | `\` / Enter | Back / Start |
| In-game menu | Esc | RB |
| Save or load / Rewind | F7 / F8 | Back + L3 / Back + R3 |
| Fast-forward | Hold Tab | Hold RT |
| Fullscreen / Screenshot | F11 / F12 | Configurable |

Rebind buttons in **Controller** before playing. For local co-op, assign the second controller to **Player 2** on that page. [Full Windows manual](packaging/windows/README.txt).

### Behind the port

The project began with a desire to revisit a childhood favourite. **NESRecomp** translates the cartridge's 6502 program to C and models the NES hardware around it, including the PPU and APU. The compositor presents the result. Mods apply at runtime and leave the `.nes` file intact.

The engineering history covers eleven milestones, from the first camera measurements to the panoramic compositor. It connects the annotated disassembly, the frame comparisons and the AI-assisted development work. [Project history](docs/hitos/README.md) · [Architecture](docs/architecture.md) · [Widescreen case study](docs/portafolio-dd2-widescreen.md) · [Current progress](PROGRESS.md).

Found something we can improve? Include your build, the mission, what you did and, for picture issues, your shader and display mode. [Report a bug or suggest an improvement](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/issues/new/choose).

---

## Galería / Gallery

<p align="center">
  <a href="docs/hitos/abobo-in-love.md"><img src="assets/images/el-secuestro-marian.png" alt="Ilustración de Marian junto a una puerta, del arte de Abobo in Love / Abobo in Love artwork of Marian at a doorway" width="390"></a>
  <a href="docs/Personajes%20Especiales/ABOBO_IN_LOVE_DIRECCION_GRAFICA.md"><img src="assets/story/abobo-in-love/intro/01-el-secuestro-redibujo-nes-256x240.png" alt="La ilustración de Marian integrada en su cartela de NES de 256 por 240 píxeles / Marian's artwork fitted into its 256 by 240 NES title card" width="292"></a>
</p>

<p align="center"><em>El secuestro de Marian · Del arte de campaña a la cartela de NES / From campaign art to the NES title card</em></p>

<p align="center">
  <img src="assets/images/character-select.png" alt="Linda, Chin Taimei, Ninja Boss, Abobo, Burnov y Right Arm, los seis rivales jugables / The six playable rivals" width="850">
</p>

<a name="compilar-desde-el-código-fuente"></a>
<a name="building-from-source"></a>

## Compilar en Windows / Build on Windows

**Requisitos / Requirements** · Git, CMake 4.2+, Python 3.11+, Visual Studio 2026 Build Tools x64 con C++ / with C++, ROM NES USA Rev 1. [Generador de Visual Studio / Visual Studio generator](https://cmake.org/cmake/help/latest/generator/Visual%20Studio%2018%202026.html).

```powershell
git clone --branch 3ww-preview-1 --recursive https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition.git
Set-Location Double-Dragon-II-Recompiled-CRT-Edition
cmake -S . -B build -G "Visual Studio 18 2026" -A x64 "-DDD2_ROM=C:/Games/ROMs/dd2.nes"
cmake --build build --config Release --target dd2recomp --parallel 4
```

El comando obtiene el código del ZIP oficial de 3WW. Sustituye la ruta de ejemplo por la de tu ROM. La primera configuración ejecuta el recompilador y deja los recursos, las DLL y los manifiestos junto al EXE. Si ya tienes `dd2.nes` en la raíz, omite `-DDD2_ROM`.

The command checks out the source for the official 3WW ZIP. Replace the example ROM path with yours. The first configure step runs the recompiler. The build stages assets, DLLs and manifests alongside the EXE. If you already have `dd2.nes` at the root, omit `-DDD2_ROM`.

**Ejecutable / Executable** · `build/Release/Double Dragon II CRT.exe`

<a name="estado-de-las-plataformas"></a>
<a name="platform-status"></a>

**Plataformas / Platforms** · Windows x64 cuenta con compilación y ejecución validadas. Linux y macOS quedan pendientes de validación en este port. / Windows x64 is validated for build and runtime. Linux and macOS remain unvalidated for this port. [Historial de compilación y distribución](docs/hitos/compilacion-y-distribucion.md).

<details>
<summary>Opciones avanzadas y pruebas / Advanced options and tests</summary>

Las opciones de consola afectan a una sola ejecución. / Command-line overrides apply to a single run.

| Opción / Option | Uso / Use |
| --- | --- |
| `--smooth 0–2`, `--char-smooth 0–1` | Suavizado de cámara y personajes / Camera and character smoothing |
| `--present-rate N`, `--present-scale K` | Imágenes por segundo y escala interna / Presentation rate and internal scale |
| `--overscan T,B,L,R` | Recorte superior, inferior, izquierdo y derecho / Top, bottom, left and right crop |
| `--no-sprite-limit 0–1`, `--hud-split-fix 0–1` | Parpadeo de sprites y unión del HUD / Sprite flicker and HUD split |
| `--smooth-margin N`, `--smooth-ease 0–1` | Margen y aceleración del suavizado / Smoothing margin and easing |
| `--scroll-log FILE`, `--oam-log FILE`, `--scroll-line N` | Diagnóstico de scroll y sprites / Scroll and sprite diagnostics |

```powershell
python -B tools/test_fixed_attacks.py "build/Release/Double Dragon II CRT.exe" --rom "C:/Games/ROMs/dd2.nes"
```

La prueba usa la ROM local y un perfil aislado para comparar los ataques y los 3.000 fotogramas de referencia de Original. Con una captura local `capture.txt`, CMake también compila el bloque que el juego copia a RAM. / The test uses the local ROM and an isolated profile to check attacks and the 3,000-frame Original baseline. A local `capture.txt` also lets CMake compile the block copied into RAM. [Receta de captura / Capture recipe](tools/capture.sh) · [Método de verificación](docs/hitos/continuidad-y-verificacion.md).

</details>

## Créditos y licencia / Credits and license

- **Technōs Japan** desarrolló el juego original. Double Dragon y sus marcas pertenecen a sus respectivos titulares. / Technōs Japan developed the original game. Double Dragon and its marks belong to their respective owners.
- **gabbycat4** inició [DD2Recomp](https://github.com/gabbycat4/DD2Recomp), la base de esta edición. / gabbycat4 created the original recompilation this edition builds on.
- **Matthew Stanley** creó [NESRecomp](https://github.com/mstan/nesrecomp) y [recomp-ui](https://github.com/mstan/recomp-ui), el motor y la interfaz usados por el port. / Matthew Stanley created the engine and UI used by the port.

CRT Edition es un proyecto de aficionados independiente. El código propio y los shaders se publican bajo **PolyForm Noncommercial 1.0.0**. / CRT Edition is an independent fan project. Its original code and shaders are published under **PolyForm Noncommercial 1.0.0**. [Licencia / License](LICENSE) · [Aviso / Notice](NOTICE).
