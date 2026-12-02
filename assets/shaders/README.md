# Display shader presets

These single-pass GLSL presets are staged beside the game as `assets/shaders`
and listed by the NESRecomp launcher's **Shader** row (Display section). The
choice is stored in `config.ini` under `[Display] Shader` and survives
restarts.

| Preset | Look |
|---|---|
| `crt-fast.glslp` | Fast scanlines + RGB mask + a little glow; nearest source sampling. |
| `crt-soft.glslp` | Wider phosphor blur, gentle scanlines and a warm tint. |
| `crt-warm.glslp` | Composite-style chroma bleed with warm white point. |
| `crt-sharp.glslp` | Hard pixels, thin high-contrast scanlines, fine mask. |

The `_passes/` directory is an implementation detail: the launcher ignores
paths whose components start with `_`. Each pass is a combined
vertex/fragment shader in the layout expected by the cycle host
(`VertexCoord`/`TexCoord`, `Texture`, `InputSize`, `TextureSize`,
`OutputSize`). They are presentation only and never alter the emulated NES
picture.

Selecting **None** in the launcher returns to the normal SDL output path.
Screenshots (F12) and launcher/menu overlays keep their original appearance.
An unavailable preset or a renderer that is not desktop OpenGL 3.3 falls
back to SDL presentation instead of failing.

These presets are part of DD2Recomp and covered by the project licence.
