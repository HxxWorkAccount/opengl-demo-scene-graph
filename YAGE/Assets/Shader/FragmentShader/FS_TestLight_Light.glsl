#version 410 core

in vec3 fragColor;
layout (location = 0) out vec4 outputColor;
layout (location = 1) out vec4 brightColor;

void main()
{
    // outputColor = vec4(1.0); // 灯的表面显示为纯白色（不是灯光）
    outputColor = vec4(fragColor, 1.0);

    /* 输出高亮区域 */
    float brightness = dot(outputColor.rgb, vec3(0.2126, 0.7152, 0.0722)); // sRGB 亮度算法
    if(brightness > 1.4)
        brightColor = vec4(outputColor.rgb, 1.0);
    else
        brightColor = vec4(0.0, 0.0, 0.0, 1.0); // 没有高亮区域时输出黑色
} 
