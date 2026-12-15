#version 330 core

uniform vec3 uColor;
uniform float uAlpha;   // 0 = invisible, 1 = hides everything (with GL_BLEND on)

out vec4 fragColor;

void main()
{
    fragColor = vec4(uColor, uAlpha);
}
