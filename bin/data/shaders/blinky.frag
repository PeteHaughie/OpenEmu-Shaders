OF_GLSL_SHADER_HEADER

in vec2 vTexCoord;
in vec2 tex_0;
in vec2 tex_60;
in vec2 tex_120;
in vec2 tex_180;
in vec2 tex_240;
in vec2 tex_300;

out vec4 FragColor;

uniform sampler2D Source;
uniform vec4 SourceSize; // z = 1/width, w = 1/height

void main() {
   vec4 tex_mid = texture(Source, vTexCoord);
   vec4 tex0    = texture(Source, tex_0);
   vec4 tex60   = texture(Source, tex_60);
   vec4 tex120  = texture(Source, tex_120);
   vec4 tex180  = texture(Source, tex_180);
   vec4 tex240  = texture(Source, tex_240);
   vec4 tex300  = texture(Source, tex_300);
   vec4 minimum = min(min(min(tex0, tex60), min(tex120, tex180)), min(tex240, tex300));
   vec4 maximum = max(max(max(tex0, tex60), max(tex120, tex180)), max(tex240, tex300));
   vec4 diff = 1.0 - exp(-(maximum - minimum));
   FragColor = mix(tex_mid, diff, 0.9);
}
