#version 410 core
layout(location=0) in vec3 pos;
layout(location=1) in vec3 inNormal;
layout(location=2) in vec2 uv;
layout(location=5) in mat4 instanceMatrix;

out vec3 normal;
out vec3 fragPos;
out vec2 texCoord;

uniform mat4 viewMatrix; // 世界空间 -> 相机空间
uniform mat4 projectionMatrix; // 相机空间 -> 裁剪空间

void main()
{
    gl_Position = projectionMatrix * viewMatrix * instanceMatrix * vec4(pos, 1.0);
    fragPos = vec3(instanceMatrix * vec4(pos, 1.0)); // 顶点的世界坐标
    normal = mat3(transpose(inverse(instanceMatrix))) * inNormal;
    texCoord = uv;
}
