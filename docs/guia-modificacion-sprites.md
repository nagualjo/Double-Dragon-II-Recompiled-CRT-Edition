# Guía de modificación de sprites

## Método del proyecto

**Clonar una pose que ya funciona y después modificarla por partes.** Siempre
que exista una animación adecuada, se parte de sus piezas, posiciones y ritmo.
En un cambio de color, la copia puede ser una variante del MOD que reutiliza
las piezas que ya carga el juego y aplica otra asignación de colores al dibujar.

La escalera de Chin es el primer caso verificado. Parte de las dos poses de
Billy y conserva el agarre de manos, el apoyo de pies y la silueta. Esta base
permite corregir un color o una prenda sin tener que resolver de nuevo todo el
movimiento.

## Construir la variante

1. **Buscar la acción en el personaje original.** Revisa sus poses nativas
   y captura las fases en el juego. Usa la animación del cartucho si contiene
   el gesto completo, como ocurre con Linda y Right Arm en la escalera.
2. **Elegir la pose base para una variante.** Si hace falta una variante,
   captura las fases de la pose base y el personaje original como referencia. Identifica
   el punto de apoyo de manos y pies, el centro del cuerpo y sus dimensiones.
3. **Aplicar primero la paleta.** Separa piel, cabello, ropa, botas y accesorios.
   Asigna a cada pieza los tonos nativos del personaje. Conserva el significado
   del contorno y el fondo transparente. Compara la asignación en P1 y P2,
   porque el juego puede usar grupos de color distintos para las mismas piezas.
4. **Cambiar detalles por partes.** Ajusta sobre la variante las prendas,
   el cabello o el equipo que necesite el personaje. Revisa que un detalle
   conserve tamaño, color y posición relativos al cuerpo entre las fases.
5. **Ajustar la complexión si hace falta.** Modifica el ancho de hombros, el
   torso o la longitud de una extremidad según el personaje. Vuelve a comprobar
   el apoyo de las manos y los pies, el espacio entre piezas y el recorte
   en la escena real. Si un cuerpo más grande requiere ajustes, hazlos en
   cada fase alrededor de los puntos de contacto.
6. **Guardar la variante y su referencia.** Registra la pose fuente, el
   personaje, la acción, las piezas cambiadas, los tonos elegidos y las
   capturas de revisión. Decide el siguiente personaje cuando esta variante
   cumpla los criterios aplicables.

## Auditar y corregir

- Compara a la misma escala la pose fuente, el personaje nativo y la variante.
  Inspecciona las fases en movimiento y las zonas sensibles ampliadas.
- Para un cambio de color, comprueba que la geometría coincide con la pose
  fuente. Para un cambio de ropa o tamaño, comprueba que la nueva silueta
  representa al personaje y que el gesto sigue encajando en la escena.
- Revisa todas las fases en juego y ambos puestos cuando la acción esté
  disponible para dos jugadores. Si aparece un defecto, localiza si viene
  de una pieza, del color o de su posición. Corrígelo y repite la prueba que
  falló y las comprobaciones relacionadas.
- Guarda el resultado verificado y los límites pendientes. Mantén un
  personaje por vez durante este tramo del proyecto.

## Caso reproducible · Chin en escalera

La variante se integra en [`mods/characters.c`](../mods/characters.c). Allí
`chin_stock_ladder` conserva la pose original y `dd2_character_color` reasigna
los colores según la pieza. La tabla resume la asignación comprobada.

| Material | Índices NES opacos |
| --- | --- |
| Ropa verde | `0F`, `19`, `29` |
| Botas negras con detalle verde | `0F`, `0F`, `19` |
| Piel y cabello | `0F`, `16`, `36` |

El primer intento dio ropa naranja a P2. Al asignar el color por pieza en
vez de usar el grupo del jugador, ambas fases conservaron las diez piezas
de la pose fuente y pasaron los 1.784 píxeles de color comprobados en P1 y P2.
La [auditoría de Chin](combat-visual-audit.md#h15--escalera-de-chin) registra
también el recorrido en la escalera real.

Con una compilación local y el cartucho USA Rev 1, se reproduce así.

```powershell
$exe = "build-characters/Release/Double Dragon II CRT.exe"
python -B tools/test_chin_ladder.py $exe
python -B tools/test_real_ladders.py $exe
```
