#version 410 core
layout(location=0) in vec3 pos;

uniform vec3 color; // 光源颜色
uniform mat4 modelMatrix; // 变换矩阵
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

out vec3 fragColor; // 传递给片段着色器的光源位置

void main()
{
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(pos, 1.0);
    fragColor = color; // 将光源颜色传递给片段着色器
}
