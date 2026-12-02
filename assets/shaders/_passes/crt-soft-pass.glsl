/*
 * crt-soft-pass.glsl - softer CRT presentation for NESRecomp.
 *
 * Wider phosphor blur, gentler scanlines and a warm composite tint. Combined
 * vertex/fragment shader for the cycle host's cyc_shader.c.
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

void main()
{
    vec2 uv = vTexCoord;
    vec2 px = vec2(1.0 / 256.0, 1.0 / 240.0);

    /* Horizontal phosphor spread, as on a consumer TV. */
    vec3 c = sample_nes(uv) * 0.40;
    c += sample_nes(uv + vec2(px.x, 0.0)) * 0.18;
    c += sample_nes(uv - vec2(px.x, 0.0)) * 0.18;
    c += sample_nes(uv + vec2(px.x * 2.0, 0.0)) * 0.08;
    c += sample_nes(uv - vec2(px.x * 2.0, 0.0)) * 0.08;
    c += sample_nes(uv + vec2(0.0, px.y)) * 0.04;
    c += sample_nes(uv - vec2(0.0, px.y)) * 0.04;

    float line = uv.y * 240.0;
    float scan = 0.5 + 0.5 * cos(2.0 * PI * (fract(line) - 0.5));
    scan = pow(scan, 0.55);
    c *= mix(1.0, scan, 0.24);

    float m = mod(floor(gl_FragCoord.x), 3.0);
    vec3 mask = m < 1.0 ? vec3(1.00, 0.90, 0.80)
              : m < 2.0 ? vec3(0.85, 1.00, 0.85)
                        : vec3(0.85, 0.88, 1.00);
    c *= mix(vec3(1.0), mask, 0.07);

    c *= vec3(1.06, 1.005, 0.93);
    c = pow(max(c, 0.0), vec3(0.94));
    vec2 q = uv - 0.5;
    c *= 1.0 - dot(q, q) * 0.10;

    FragColor = vec4(clamp(c, 0.0, 1.0), 1.0);
}
#endif
