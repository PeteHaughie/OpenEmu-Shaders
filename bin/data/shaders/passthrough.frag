OF_GLSL_SHADER_HEADER

// this is how we receive the texture
uniform sampler2D tex0;

in vec2 texCoordVarying;
out vec4 outputColor;

void main() {
  outputColor = texture(tex0, texCoordVarying);
}
