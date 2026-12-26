# Love Is in the Air · Transición M2 → M3 (aprobados)

Carpeta de arte aprobado para la transición **misión 2 → misión 3** (*Love Is in the Air · Battle in the Chopper*), secuencia de **4 pantallas** (mismo formato `156 × 112` en `256 × 240` que *Love Takes Flight*):

1. **Plano 01** — El grito (`"WAIT, MARIAN!"` / `"I AM COMING` / `FOR YOU!"`) — *textos aprobados; propuesta `v2` en [propuesta-sesion/](propuesta-sesion/README.md) (pendiente de revisión visual final o redibujo IA de la cabeza)*
2. **Plano 02** — El agarre (`LOVE GAVE ABOBO WINGS.` / `G-R-A-S-P!`) — **aprobado** (`Box`, 9 colores; sin integrar aún en `CMakeLists.txt`)
3. **Plano 03** — La realidad (`UNFORTUNATELY,` / `HE STILL COULD NOT FLY.`) — **dos variantes preservadas** (`Box`, 11 colores: la versión aprobada en esta carpeta y la variante `v4` en [propuesta-sesion/](propuesta-sesion/README.md); pendiente confirmar cuál se integra)
4. **Plano 04** — Cartela de título negra (`MISSION 3` / `LOVE IS IN THE AIR`) — *textos aprobados; cartela `256 × 240` lista en [propuesta-sesion/](propuesta-sesion/README.md), pendiente de revisión final*

## Plano 02 · El agarre al patín (aprobado)

| Archivo | Formato | Rol |
|---|---|---|
| `abobo-m02-m03-p02-maestro.png` | `1152 × 827` (39:28) | Arte maestro recortado sin deformación desde `1152 × 864` |
| `abobo-m02-m03-p02-arte-156x112.png` | `156 × 112` (9 col.) | Arte limpio seleccionado (`Box` / promediado por área) |
| `abobo-m02-m03-p02-arte-vecino-156x112.png` | `156 × 112` (9 col.) | Alternativa por vecino más próximo (`2.414` px distintos) |
| `abobo-m02-m03-p02-cartela-256x240.png` | `256 × 240` (9 col.) | Cartela `Box` (arte en `x=50, y=40` y texto extraído de *Love Takes Flight*) |
| `abobo-m02-m03-p02-cartela-vecino-256x240.png` | `256 × 240` (9 col.) | Cartela alternativa (`vecino`) |
| `abobo-m02-m03-p02-cartela-4x.png` | `1024 × 960` | Ampliación exacta `4×` (`Box`) |
| `abobo-m02-m03-p02-comparativa-4x.png` | `1248 × 448` | Comparativa `4×` (izq. vecino, der. `Box`) |

- **Referencias usadas:** `abobo-m02-m03-p03-maestro.png` (patín, luz, paleta y densidad) y `abobo-estudio-v02.png` (manos, piel y tramado).
- **Paleta (9 colores, subconjunto exacto de Plano 3 sin los dos cian):** `#000000`, `#0B1E2E`, `#183A52`, `#495F73`, `#8CA1B3`, `#5E1F11`, `#A64616`, `#E68A24`, `#FFF0BA`.
- **Verificación:** `AE = 0` entre el recorte `156x112+50+40` de `cartela-256x240.png` y `arte-156x112.png`.
- **Texto (glifos `8 × 8` extraídos de las cartelas de *Love Takes Flight*, salvo `-` y `!` creados al mismo peso):**
  ```text
  LOVE GAVE ABOBO WINGS.

  G-R-A-S-P!
  ```
  ES: *El amor le dio alas a Abobo. ¡G-R-A-S-P!*

## Plano 03 · Abobo colgado del helicóptero (aprobado)

| Archivo | Formato | Rol |
|---|---|---|
| `abobo-m02-m03-p03-maestro.png` | `1152 × 827` (39:28) | Arte maestro recortado sin deformación desde `1152 × 864` |
| `abobo-m02-m03-p03-arte-156x112.png` | `156 × 112` (11 col.) | Arte limpio seleccionado (`Box` / promediado por área) |
| `abobo-m02-m03-p03-arte-vecino-156x112.png` | `156 × 112` (11 col.) | Alternativa por vecino más próximo |
| `abobo-m02-m03-p03-cartela-256x240.png` | `256 × 240` (11 col.) | Cartela aprobada (`Box`, arte en `x=50, y=40` y texto separado) |
| `abobo-m02-m03-p03-cartela-vecino-256x240.png` | `256 × 240` (11 col.) | Cartela alternativa (`vecino`) |
| `abobo-m02-m03-p03-cartela-4x.png` | `1024 × 960` | Ampliación exacta `4×` |
| `abobo-m02-m03-p03-comparativa-4x.png` | `1248 × 448` | Comparativa `4×` (izq. vecino, der. `Box`) |

- **Referencias usadas:** `abobo-estudio-v02.png` (identidad facial, bigote, torso, pantalón cian y tramado) y `01-victoria-garaje.png` (espalda, brazos, pantalón cian y luz).
- **Paleta (11 colores):** `#000000`, `#0B1E2E`, `#183A52`, `#495F73`, `#8CA1B3`, `#155B96`, `#38D2F0`, `#5E1F11`, `#A64616`, `#E68A24`, `#FFF0BA`.
- **Verificación:** `AE = 0` entre el recorte `156x112+50+40` de `cartela-256x240.png` y `arte-156x112.png`.
- **Texto:**
  ```text
  UNFORTUNATELY,
  HE STILL COULD NOT FLY.
  ```
  ES: *Desafortunadamente, seguía sin poder volar.*
