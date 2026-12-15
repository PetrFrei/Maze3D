#version 330 core

// A full-screen overlay: the positions are already in NDC (-1..1), so no matrices.
layout(location = 0) in vec3 aPosition;

void main()
{
    gl_Position = vec4(aPosition.xy, 0.0, 1.0);
}
