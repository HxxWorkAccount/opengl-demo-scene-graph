#version 410 core

in vec3 arrowColor;
out vec4 fragColor;

void main()
{
    fragColor = vec4(arrowColor, 1.0);
}
