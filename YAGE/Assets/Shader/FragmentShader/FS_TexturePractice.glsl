#version 410 core

in vec3 vertexColor; // 从顶点着色器传来的输入变量（名称相同、类型相同）
in vec2 texCoord;
out vec4 fragColor;

uniform sampler2D albedo; // 纹理
uniform sampler2D texture2; // 纹理
uniform vec4 ourColor; // 颜色变量

void main()
{
    vec2 rotateTexCoord = vec2(texCoord.y, texCoord.x); // 换方向
    vec2 scaledTexCoord = vec2(0.5 + 0.5*(texCoord.x - 0.5), 0.5 + 0.5*(texCoord.y - 0.5)); // 拉伸
    // fragColor = mix(texture(albedo, texCoord), texture(texture2, scaledTexCoord), 0.2);
    fragColor = texture(albedo, scaledTexCoord);
} 
