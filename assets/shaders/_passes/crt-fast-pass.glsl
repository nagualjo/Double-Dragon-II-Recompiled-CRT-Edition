/*
 * crt-fast-pass.glsl - single-pass CRT presentation for NESRecomp.
 *
 * Combined vertex/fragment shader in the layout the cycle host's
 * cyc_shader.c expects (VertexCoord / TexCoord, Texture / InputSize /
 * OutputSize / TextureSize uniforms). The shader is presentation only: the
 * emulated NES picture is unchanged.
 *
 * This file is part of DD2Recomp and is covered by the project licence.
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

    /* A little horizontal/vertical glow keeps single pixels from looking
     * like hard blocks, without smearing the whole picture. */
    vec3 center = sample_nes(uv);
    vec3 glow = (sample_nes(uv + vec2(px.x, 0.0)) +
                 sample_nes(uv - vec2(px.x, 0.0)) +
                 sample_nes(uv + vec2(0.0, px.y)) +
                 sample_nes(uv - vec2(0.0, px.y))) * 0.25;
    vec3 color = mix(center, max(center, glow * 1.08), 0.22);

    /* 240 NES lines across the picture. Bright at the centre of each source
     * line, falling off toward the gap between lines. */
    float line = uv.y * 240.0;
    float scan = 0.5 + 0.5 * cos(2.0 * PI * (fract(line) - 0.5));
    scan = pow(scan, 0.42);
    color *= mix(1.0, scan, 0.36);

    /* Fine RGB aperture mask on the output raster. */
    float m = mod(floor(gl_FragCoord.x), 3.0);
    vec3 mask = m < 1.0 ? vec3(1.00, 0.88, 0.78)
              : m < 2.0 ? vec3(0.82, 1.00, 0.82)
                        : vec3(0.82, 0.86, 1.00);
    color *= mix(vec3(1.0), mask, 0.10);

    /* Slight warm CRT white point and a gentle vignette. */
    color *= vec3(1.035, 1.005, 0.965);
    vec2 q = uv - 0.5;
    color *= 1.0 - dot(q, q) * 0.085;

    FragColor = vec4(clamp(color, 0.0, 1.0), 1.0);
}
#endif
