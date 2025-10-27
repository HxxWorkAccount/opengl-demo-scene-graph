#version 410 core

in vec3 vertexColor; // 从顶点着色器传来的输入变量（名称相同、类型相同）
in vec2 texCoord;
out vec4 fragColor;

uniform sampler2D albedo;

void main()
{
    fragColor = texture(albedo, texCoord);
} 
