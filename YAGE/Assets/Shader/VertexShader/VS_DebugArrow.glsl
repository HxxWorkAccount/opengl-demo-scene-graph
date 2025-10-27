#version 410 core
layout(location=0) in vec3 pos; // 局部坐标
layout(location=5) in mat4 instanceMatrix;
layout(location=9) in vec3 color; // 箭头颜色

out vec3 arrowColor; // 输出到片段着色器的颜色

uniform mat4 viewMatrix;  // 世界空间 -> 相机空间
uniform mat4 projectionMatrix; // 相机空间 -> 裁剪空间

void main()
{
    gl_Position = projectionMatrix * viewMatrix * instanceMatrix * vec4(pos, 1.0);
    // vec3 testPos = vec3(pos.x + gl_InstanceID * 0.1f, pos.y, pos.z); // 测试位置偏移
    // gl_Position = projectionMatrix * viewMatrix * vec4(testPos, 1.0);
    arrowColor = color;
}
