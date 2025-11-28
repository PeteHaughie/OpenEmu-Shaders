OF_GLSL_SHADER_HEADER

// use OF-conventional attribute names so ofMesh texcoords/positions bind correctly
in vec4 position;
in vec2 texcoord;

out vec2 vTexCoord;
out vec2 tex_0;
out vec2 tex_60;
out vec2 tex_120;
out vec2 tex_180;
out vec2 tex_240;
out vec2 tex_300;

uniform mat4 modelViewProjectionMatrix;
uniform vec4 SourceSize; // z,w = 1/size (texel size)
uniform uint FrameCount;

void main() {
      vec2 one = SourceSize.zw;
      float angle = float(FrameCount) / 20.0;
      float scale = 1.0 + 0.2 * sin(0.5 * angle);
      mat2 rotate = scale * mat2(cos(angle), sin(angle), -sin(angle), cos(angle));

      gl_Position = modelViewProjectionMatrix * position;

      vTexCoord = texcoord;
      tex_0 = texcoord + one * (rotate * vec2(1.0, 0.0));
      tex_60 = texcoord + one * (rotate * vec2(0.5, 0.7));
      tex_120 = texcoord + one * (rotate * vec2(-0.5, 0.7));
      tex_180 = texcoord + one * (rotate * vec2(-1.0, 0.0));
      tex_240 = texcoord + one * (rotate * vec2(-0.5, -0.7));
      tex_300 = texcoord + one * (rotate * vec2(0.5, -0.7));
}
