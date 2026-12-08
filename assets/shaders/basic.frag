#version 330 core

  in vec3 vColor;          // same name and type as the vertex `out`, already interpolated
  out vec4 fragColor;      // the pixel colour

  void main()
  {
      fragColor = vec4(vColor, 1.0);
  }