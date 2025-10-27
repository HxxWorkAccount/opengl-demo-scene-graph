#version 410 core

in vec3 normal;
in vec3 fragPos;
in vec2 texCoord;

layout (location = 1) out vec4 brightColor;

uniform sampler2D image;

void main()
{
    brightColor = texture(image, texCoord);
}
