#version 410 core
layout(location=0) in vec3 pos;

out vec3 texCoord;

uniform mat4 viewMatrix; // 世界空间 -> 相机空间
uniform mat4 projectionMatrix; // 相机空间 -> 裁剪空间

void main()
{
    texCoord = pos; // 立方体贴图的纹理坐标直接使用顶点位置
    mat4 view = mat4(mat3(viewMatrix));
    vec4 clipPos = projectionMatrix * view * vec4(pos, 1.0);
    // 让天空盒的 z 值等于 w，这样透视除法后深度为 1.0，始终在最远端
    gl_Position = clipPos.xyww;
}
