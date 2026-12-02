/*
 * crt-sharp-pass.glsl - crisp CRT presentation for NESRecomp.
 *
 * Keeps source pixels hard, adds thin scanlines and a fine aperture mask for
 * players who prefer the clean look over phosphor blur.
 */

#ifdef VERTEX
in vec2 VertexCoord;
in vec2 TexCoord;
out vec2 vTexCoord;
void main()
{
    gl_Position = vec4(VertexCoord * 2.0 - 1.0, 0.0, 1.0);
    vTexCoord = TexCoord;
}
#endif

#ifdef FRAGMENT
uniform sampler2D Texture;
uniform vec2 InputSize;
uniform vec2 OutputSize;
uniform vec2 TextureSize;

in vec2 vTexCoord;
out vec4 FragColor;

const float PI = 3.14159265;

void main()
{
    vec2 uv = vTexCoord;
    vec3 color = texture(Texture, uv).rgb;

    /* Thin, high-contrast beam: mostly bright with a narrow dark gap. */
    float line = uv.y * 240.0;
    float scan = 0.5 + 0.5 * cos(2.0 * PI * (fract(line) - 0.5));
    scan = pow(scan, 0.28);
    color *= mix(1.0, scan, 0.42);

    float m = mod(floor(gl_FragCoord.x), 3.0);
    vec3 mask = m < 1.0 ? vec3(1.00, 0.86, 0.76)
              : m < 2.0 ? vec3(0.80, 1.00, 0.80)
                        : vec3(0.80, 0.85, 1.00);
    color *= mix(vec3(1.0), mask, 0.12);

    color *= vec3(1.015, 1.0, 0.985);
    vec2 q = uv - 0.5;
    color *= 1.0 - dot(q, q) * 0.06;

    FragColor = vec4(clamp(color, 0.0, 1.0), 1.0);
}
#endif
