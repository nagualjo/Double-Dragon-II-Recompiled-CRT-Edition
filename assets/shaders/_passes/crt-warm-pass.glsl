/*
 * crt-warm-pass.glsl - warm composite-style CRT presentation for NESRecomp.
 *
 * Simulates the colour bleed and softer beam of a consumer TV over composite
 * video, with restrained scanlines. Combined vertex/fragment shader for the
 * cycle host's cyc_shader.c.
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

vec3 sample_nes(vec2 uv)
{
    return texture(Texture, uv).rgb;
}

vec3 rgb2yiq(vec3 c)
{
    return vec3(dot(c, vec3(0.299, 0.587, 0.114)),
                dot(c, vec3(0.596, -0.274, -0.322)),
                dot(c, vec3(0.211, -0.523, 0.312)));
}

vec3 yiq2rgb(vec3 c)
{
    return vec3(c.x + 0.956 * c.y + 0.621 * c.z,
                c.x - 0.272 * c.y - 0.647 * c.z,
                c.x - 1.106 * c.y + 1.703 * c.z);
}

void main()
{
    vec2 uv = vTexCoord;
    vec2 px = vec2(1.0 / 256.0, 1.0 / 240.0);

    /* Composite-style horizontal chroma bleed: luma stays sharper than
     * chroma, which is what gives old TVs their characteristic edge colour. */
    vec3 left  = sample_nes(uv - vec2(px.x * 1.5, 0.0));
    vec3 right = sample_nes(uv + vec2(px.x * 1.5, 0.0));
    vec3 l = rgb2yiq(left), c = rgb2yiq(sample_nes(uv)), r = rgb2yiq(right);
    vec3 yiq = vec3(c.x,
                    (l.y + 2.0 * c.y + r.y) * 0.25,
                    (l.z + 2.0 * c.z + r.z) * 0.25);
    vec3 color = yiq2rgb(yiq);

    /* A touch of beam spread, then scanlines. */
    color = mix(color, (color + yiq2rgb(rgb2yiq(sample_nes(uv + vec2(0.0, px.y)))) +
                        yiq2rgb(rgb2yiq(sample_nes(uv - vec2(0.0, px.y))))) / 3.0, 0.18);

    float line = uv.y * 240.0;
    float scan = 0.5 + 0.5 * cos(2.0 * PI * (fract(line) - 0.5));
    scan = pow(scan, 0.50);
    color *= mix(1.0, scan, 0.28);

    float m = mod(floor(gl_FragCoord.x), 3.0);
    vec3 mask = m < 1.0 ? vec3(1.00, 0.89, 0.79)
              : m < 2.0 ? vec3(0.84, 1.00, 0.84)
                        : vec3(0.84, 0.88, 1.00);
    color *= mix(vec3(1.0), mask, 0.08);

    color *= vec3(1.075, 1.015, 0.92);
    color = pow(max(color, 0.0), vec3(0.96));
    vec2 q = uv - 0.5;
    color *= 1.0 - dot(q, q) * 0.12;

    FragColor = vec4(clamp(color, 0.0, 1.0), 1.0);
}
#endif
