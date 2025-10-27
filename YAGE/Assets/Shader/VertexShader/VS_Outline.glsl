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
    float outlineSize = 0.1; // 外轮廓线的大小，可以根据需要调整

    // 沿顶点法线方向将顶点位置向外推
    // TODO == hxx 这个效果如果遇到棱角分明的模型（如：正方体），会有问题
    vec4 scaledPos = vec4(pos + inNormal * outlineSize, 1.0);

    gl_Position = projectionMatrix * viewMatrix * modelMatrix * scaledPos;
    fragPos = vec3(modelMatrix * vec4(pos, 1.0)); // 顶点的世界坐标
    normal = mat3(transpose(inverse(modelMatrix))) * inNormal;
    texCoord = uv;
}
