// TODO hxx 和 TargetLight 的 shader 合并一下
#version 410 core
layout(location=0) in vec3 pos;
layout(location=1) in vec3 inNormal;
layout(location=2) in vec2 uv;

out vec3 normal;
out vec3 fragPos;
out vec2 texCoord;

uniform mat4 modelMatrix; // 局部空间 -> 世界空间
uniform mat4 inverseModelMatrix; // 世界空间 -> 局部空间
uniform mat4 viewMatrix; // 世界空间 -> 相机空间
uniform mat4 projectionMatrix; // 相机空间 -> 裁剪空间

void main()
{
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(pos, 1.0);
    fragPos = vec3(modelMatrix * vec4(pos, 1.0)); // 顶点的世界坐标
    normal = mat3(transpose(inverse(modelMatrix))) * inNormal;
    texCoord = uv;
}
