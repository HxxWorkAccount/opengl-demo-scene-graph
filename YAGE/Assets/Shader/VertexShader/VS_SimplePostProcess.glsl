#version 410 core
layout(location=0) in vec3 pos;
layout(location=1) in vec3 inNormal;
layout(location=2) in vec2 uv;

out vec2 texCoord;

void main()
{
    // 后处理，覆盖全屏幕
    gl_Position = vec4(2 * pos.x, 2 * pos.y, 0.0, 1.0);
    texCoord = uv;
}
