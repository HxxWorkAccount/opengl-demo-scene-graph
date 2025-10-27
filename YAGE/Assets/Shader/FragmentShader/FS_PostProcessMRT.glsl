#version 410 core

in vec3 normal;
in vec3 fragPos;
in vec2 texCoord;

out vec4 fragColor;

uniform float exposure;
uniform vec3 viewWorldPos;
uniform sampler2D sceneTexture;
uniform sampler2D brightTexture;
uniform sampler2D sceneDepthTexture;

float linearizeDepth(float depth) { // depth 是 [0, 1] 的深度值
    float near = 0.1;  // 近裁剪面
    float far = 150.0; // 远裁剪面
    float ndcZ = depth * 2.0 - 1.0; // 将 [0, 1] 转换为 [-1, 1] 的 NDC 坐标
    float originZ = (2.0 * near * far) / ((far + near) - (far - near) * ndcZ);
    return originZ / far; // 将原始深度值转换为线性深度，这里还原为近似值即可（无视 near）
}

void main()
{
    // （调试）直接渲染颜色
    // fragColor = texture(sceneTexture, texCoord);

    // （调试）渲染深度值
    // float depth = texture(sceneDepthTexture, texCoord).r;
    // fragColor = vec4(vec3(depth), 1.0); // 正交深度
    // fragColor = vec4(vec3(linearizeDepth(depth)), 1.0); // 透视深度（还原为线性，避免看不清）

    vec3 hdrColor = texture(sceneTexture, texCoord).rgb;
    // vec3 hdrColor = texture(brightTexture, texCoord).rgb;
    vec3 blurBrightColor = texture(brightTexture, texCoord).rgb;

    /* （后处理）Bloom */
    hdrColor += blurBrightColor; // 将模糊的高亮颜色添加到 HDR 颜色中

    /* （后处理）HDR 色调映射 */
    // Reinhard 色调映射
    // vec3 mapped = hdrColor / (hdrColor + vec3(1.0));
    // 曝光控制的色调映射
    vec3 mapped = vec3(1.0) - exp(-hdrColor * exposure);

    /* （后处理）Gamma 校正（不知道哪里校正了，再做就会变灰白色，先关了(￣ ‘i ￣;)） */
    // const float gamma = 2.2;
    // mapped = pow(mapped, vec3(1.0 / gamma));

    fragColor = vec4(mapped, 1.0);
}
