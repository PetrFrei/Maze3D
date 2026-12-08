#version 330 core

  in vec2 vUV;
  out vec4 fragColor;

  void main()
  {
      fragColor = vec4(vUV, 0.5, 1.0);
  }