OF_GLSL_SHADER_HEADER

uniform sampler2D Source;
uniform vec2 SourceSize; // width, height
uniform int FrameCount;

uniform float Curvature; // 0.0..1.0
uniform float ScanlineIntensity; // 0.0..1.0
uniform float DotMask; // 0.0..1.0

in vec2 texCoordVarying;
out vec4 outputColor;

void main() {
    vec2 uv = texCoordVarying;

    // simple barrel-like curvature warp
    vec2 centered = uv * 2.0 - 1.0;
    float r = length(centered);
    float k = Curvature * 0.6; // scale effect
    float rd = r + k * r * r;
    vec2 warped = (r > 1e-5) ? centered * (rd / r) : centered;
    vec2 sampleUV = mix(uv, warped * 0.5 + 0.5, Curvature);

    // sample the source texture
    vec4 col = texture(Source, sampleUV);

    // simple scanline modulation
    float scan = sin((sampleUV.y * SourceSize.y) * 3.14159265);
    float scanMod = 1.0 - ScanlineIntensity * (0.5 + 0.5 * scan);
    col.rgb *= scanMod;

    // dot mask (simple alternating tint)
    vec2 pixel = floor(sampleUV * SourceSize);
    float parity = mod(pixel.x + pixel.y, 2.0);
    vec3 dotMaskA = vec3(1.0, 1.0 - DotMask, 1.0);
    vec3 dotMaskB = vec3(1.0 - DotMask, 1.0, 1.0 - DotMask);
    vec3 mask = mix(dotMaskA, dotMaskB, step(0.5, parity));
    col.rgb *= mask;

    // vignette / corner darkening
    float dist = distance(uv, vec2(0.5));
    float vign = smoothstep(0.9, 0.5, dist);
    vign = 1.0 - vign * 0.8; // keep some brightness
    col.rgb *= vign;

    outputColor = col;
}
