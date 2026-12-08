#version 330 core

  layout(location = 0) in vec3 aPosition;   // attribute slot 0 of the VAO
  layout(location = 1) in vec3 aColor;      // attribute slot 1

  out vec3 vColor;                          // passed on to the fragment shader

  void main()
  {
      vColor = aColor;
      gl_Position = vec4(aPosition, 1.0);   // no camera yet: coordinates go to the screen as-is
  }