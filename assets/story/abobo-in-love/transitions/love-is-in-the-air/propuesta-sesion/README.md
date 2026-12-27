# Love Is in the Air · Propuesta de sesión para relevo

> **Estado actual:** P01 y P03 ya tienen [nuevos maestros elegidos por el autor](../README.md#maestros-vigentes-de-p01-y-p03). Los tableros, comparativas y pendientes de abajo documentan la sesión anterior.

Esta carpeta conserva sin sobrescribir la carpeta principal los entregables generados para **M2 → M3** (*Love Is in the Air*), junto con la comparativa de los 4 planos y de las dos variantes del plano 3.

## Textos confirmados por el autor (los 4 aprobados)

1. **Plano 01** (*El helicóptero despega*):
   ```text
   "WAIT, MARIAN!"
   "I AM COMING
   FOR YOU!"
   ```
2. **Plano 02** (*El agarre al patín* — ya aprobado en la carpeta superior `../`):
   ```text
   LOVE GAVE ABOBO WINGS.

   G-R-A-S-P!
   ```
3. **Plano 03** (*La realidad*):
   ```text
   UNFORTUNATELY,
   HE STILL COULD NOT FLY.
   ```
4. **Plano 04** (*Entrada a la misión 3*):
   ```text
   MISSION 3
   LOVE IS IN THE AIR
   ```

## Paleta compartida (11 colores)

`#000000` · `#0B1E2E` · `#183A52` · `#495F73` · `#8CA1B3` · `#5E1F11` · `#A64616` · `#E68A24` · `#FFF0BA` · `#155B96` · `#38D2F0`

## Estado de cada archivo

| Archivo | Formato | Estado / nota |
|---|---|---|
| `tablero-4-planos-2x.png` | `1040 × 976` | Vista conjunta `2×`: P01 `v2` (sesión) · P02 (repo) · P03 `v4` (sesión) · P04 (sesión) |
| `comparativa-p03-repo-vs-v4-3x.png` | `1560 × 720` | Comparativa `3×`: P03 del repo (izq.) vs. P03 `v4` (der.) |
| `abobo-m02-m03-p01-maestro.png` | `1152 × 827` (39:28) | **P01 `v2`**: ampliación local por píxel de la cabeza (`1,24×`) porque el generador devolvió HTTP 429 |
| `abobo-m02-m03-p01-maestro-v1.png` | `1152 × 827` (39:28) | **P01 `v1`** respaldo original antes de agrandar la cabeza |
| `abobo-m02-m03-p01-comparativa-cabeza-v1-v2.png` | `560 × 240` | Comparativa directa de la cabeza en P01 (`v1` izq. vs. `v2` der.) |
| `abobo-m02-m03-p01-arte-156x112.png` | `156 × 112` (11 col.) | Reducción `Box` (promediado por área) de P01 `v2` |
| `abobo-m02-m03-p01-arte-vecino.png` | `156 × 112` (11 col.) | Alternativa vecino más próximo de P01 `v2` |
| `abobo-m02-m03-p01-comparativa-4x.png` | `1248 × 448` | Comparativa `4×` de P01 `v2` (`vecino` izq. vs. `Box` der.) |
| `abobo-m02-m03-p01-cartela-256x240.png` | `256 × 240` (11 col.) | Cartela P01 `v2` con arte en `x=50, y=40` y texto aprobado (`cyc_chat_font.inc`, `#FFF0BA`) |
| `abobo-m02-m03-p01-cartela-4x.png` | `1024 × 960` | Ampliación `4×` de P01 `v2` |
| `abobo-m02-m03-p03-maestro.png` | `1152 × 827` (39:28) | **P03 `v4`**: variante con cabeza agrandada (`+15–20 %`) generada en sesión |
| `abobo-m02-m03-p03-arte-156x112.png` | `156 × 112` (11 col.) | Reducción `Box` de P03 `v4` |
| `abobo-m02-m03-p03-cartela-256x240.png` | `256 × 240` (11 col.) | Cartela P03 `v4` con `UNFORTUNATELY,` / `HE STILL COULD NOT FLY.` |
| `abobo-m02-m03-p03-cartela-4x.png` | `1024 × 960` | Ampliación `4×` de P03 `v4` |
| `abobo-m02-m03-p03-comparativa-4x.png` | `1248 × 448` | Comparativa `4×` de P03 `v4` (`vecino` izq. vs. `Box` der.) |
| `abobo-m02-m03-p04-titulo-256x240.png` | `256 × 240` (2 col.) | Cartela negra `MISSION 3` / `LOVE IS IN THE AIR` (`#F5D98B`, `y=102 / 126`) |
| `abobo-m02-m03-p04-titulo-4x.png` | `1024 × 960` | Ampliación `4×` de P04 |
| `paleta-11.png` | `11 × 1` | Paleta compartida exacta de 11 colores |

## Pendientes exactos para la siguiente IA

1. **Revisar P01 `v2` con el autor:** confirmar si sirve la ampliación local de la cabeza (`abobo-m02-m03-p01-maestro.png`) o si conviene redibujar la cabeza/escena con IA partiendo de `abobo-m02-m03-p01-maestro-v1.png` y `abobo-estudio-v02.png`. También notar dos detalles menores del maestro P01: la punta superior derecha del rotor roza el borde superior tras el recorte 39:28, y la `"H"` del helipuerto quedó en ámbar.
2. **Elegir variante definitiva de P03:** comparar `comparativa-p03-repo-vs-v4-3x.png` y confirmar si se conserva `../abobo-m02-m03-p03-*` o se sustituye por `abobo-m02-m03-p03-*` (`v4`).
3. **Unificar fuente de texto (`8 × 8`)** si el autor lo desea: P02 en `../` usa glifos extraídos de *Love Takes Flight*; P01, P03 `v4` y P04 en esta carpeta usan `nesrecomp/runner/cyc/cyc_chat_font.inc` (`#FFF0BA` en P01/P03 y `#F5D98B` en P04).
4. **Aprobar P04 y mover las 4 cartelas finales** a `../` antes de integrar en `CMakeLists.txt` y probar en el juego con shader **CRT Fast**.
