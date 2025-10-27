#version 410 core

in vec3 vertexColor; // 从顶点着色器传来的输入变量（名称相同、类型相同）
in vec2 texCoord;
out vec4 fragColor;

uniform sampler2D albedo; // 纹理
uniform sampler2D texture2; // 纹理
uniform vec4 ourColor; // 颜色变量

void main()
{
    fragColor = mix(texture(albedo, texCoord), texture(texture2, texCoord), 0.2);
}
