#version 410 core

in vec3 texCoord; // 3D 纹理坐标

out vec4 fragColor;

uniform samplerCube cubeMap;

void main()
{
    fragColor = texture(cubeMap, texCoord);
} 
