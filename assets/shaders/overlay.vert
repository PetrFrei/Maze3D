#version 330 core

// Flat 2D shapes drawn over the 3D view: the fade and the minimap.
layout(location = 0) in vec3 aPosition;

// Straight to clip space. The identity for the fade (its quad is already in NDC);
// orthographic projection * placement for the minimap.
uniform mat4 uTransform;

void main()
{
    gl_Position = uTransform * vec4(aPosition, 1.0);
}
