#version 410 core

struct ParallelLight {
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    mat4 viewMatrix;
    mat4 projectionMatrix;
};

struct SpotLight {
    vec3 position;
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float constant;
    float linear;
    float quadratic;
    float innerCutOff;
    float outerCutOff;
    mat4 viewMatrix;
    mat4 projectionMatrix;
};

layout(location=0) in vec3 pos;
layout(location=1) in vec3 inNormal;
layout(location=2) in vec2 uv;
layout(location=3) in vec3 tangent;
layout(location=4) in vec3 bitangent;

out vec3 normal;
out vec3 fragPos;
out vec2 texCoord;
out mat3 tbn;        // 切线空间 -> 世界空间
out mat3 inverseTbn; // 世界空间 -> 切线空间

uniform ParallelLight parallelLight;
out vec4 parallelLightClipCoords;

uniform SpotLight spotLight;
out vec4 spotLightClipCoords;

uniform mat4 modelMatrix; // 局部空间 -> 世界空间
uniform mat4 inverseModelMatrix; // 世界空间 -> 局部空间
uniform mat4 viewMatrix; // 世界空间 -> 相机空间
uniform mat4 projectionMatrix; // 相机空间 -> 裁剪空间

void main()
{
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(pos, 1.0);
    fragPos = vec3(modelMatrix * vec4(pos, 1.0)); // 顶点的世界坐标
    parallelLightClipCoords = parallelLight.projectionMatrix * parallelLight.viewMatrix * vec4(fragPos, 1.0);
    spotLightClipCoords = spotLight.projectionMatrix * spotLight.viewMatrix * vec4(fragPos, 1.0);
    normal = mat3(transpose(inverseModelMatrix)) * inNormal;
    texCoord = uv;

    vec3 N = normalize(vec3(modelMatrix * vec4(inNormal, 0.0))); 
    vec3 T = normalize(vec3(modelMatrix * vec4(tangent, 0.0)));
    vec3 B = normalize(vec3(modelMatrix * vec4(bitangent, 0.0)));
    // T = normalize(T - dot(T, N) * N); // 切线与法线正交化，似乎会出现手性问题，还是用 CPU 计算好的吧（处理了手性）
    // vec3 B = cross(T, N);
    tbn = mat3(T, B, N); // 切线空间 -> 世界空间
    inverseTbn = transpose(tbn); // 世界空间 -> 切线空间，正交矩阵转置等于逆矩阵
}
