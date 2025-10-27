#version 410 core

layout(location=0) in vec3 pos;
layout(location=1) in vec3 color;
layout(location=2) in vec2 uv; // 顶点着色器输入的纹理坐标

out vec3 vertexColor;
out vec2 texCoord; // 用于传递纹理坐标到片段着色器

uniform mat4 modelMatrix; // 变换矩阵
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

void main()
{
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(pos, 1.0); // 裁剪空间坐标，OpenGL 会做齐次除法
    vertexColor = color;
    texCoord = uv;
}
