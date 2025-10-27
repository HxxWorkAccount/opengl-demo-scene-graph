#version 410 core

struct Material {
    float shininess;
    bool enableAlbedo;
    bool enableSpecular;
    bool enableNormal;
    sampler2D albedo;
    sampler2D specular;
    sampler2D normal;
};

struct ParallelLight {
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    mat4 viewMatrix;
    mat4 projectionMatrix;
};

struct PointLight {
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float constant; 
    float linear;   
    float quadratic;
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

in vec3 normal;
in vec3 fragPos;
in vec2 texCoord;
in mat3 tbn;
in mat3 inverseTbn;

layout (location = 0) out vec4 fragColor;
layout (location = 1) out vec4 brightColor;

uniform vec3 viewWorldPos;
uniform Material material;

uniform ParallelLight parallelLight;
uniform sampler2D parallelLightShadowMap; // 不能当参数传递
in vec4 parallelLightClipCoords;

uniform PointLight pointLight;

uniform SpotLight spotLight;
uniform sampler2D spotLightShadowMap;
in vec4 spotLightClipCoords;

float calcParallelLightShadow() {
    float bias = 0.0003; // 因为 PCF 所以要用更深的偏移
    vec3 projCoords = parallelLightClipCoords.xyz / parallelLightClipCoords.w; // 透除，转为 NDC（-1~1）
    projCoords = projCoords * 0.5 + 0.5; // 规范化转换到 [0, 1] 范围

    float currentDepth = projCoords.z; // 当前片元的深度值
    float shadow = 0.0;

    // PCF: 3x3 kernel
    vec2 texelSize = 1.0 / textureSize(parallelLightShadowMap, 0);
    for(int x = -1; x <= 1; ++x) {
        for(int y = -1; y <= 1; ++y) {
            float shadowDepth = texture(parallelLightShadowMap, projCoords.xy + vec2(x, y) * texelSize).r;
            if(projCoords.z <= 1.0)
                shadow += (currentDepth - bias) > shadowDepth ? 1.0 : 0.0;
        }
    }
    shadow /= 9.0;
    return shadow;
}
vec3 calcParallelLight(ParallelLight light, vec3 n) {
    /* 环境光 */
    vec3 ambient = light.ambient * vec3(texture(material.albedo, texCoord));

    /* 漫反射 */
    vec3 lightDir = normalize(-light.direction);
    float diff = max(dot(n, lightDir), 0.0);
    vec3 diffuse = light.diffuse * diff;
    if (material.enableAlbedo)
        diffuse = diffuse * vec3(texture(material.albedo, texCoord));
    else
        diffuse = diffuse * vec3(0.7);

    /* 反射 */
    vec3 reflectDir = reflect(-lightDir, n);
    vec3 viewDir = normalize(viewWorldPos - fragPos);
    // float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 halfDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(n, halfDir), 0.0), material.shininess);
    vec3 specular = light.specular * spec;
    if (material.enableSpecular)
        specular = specular * vec3(texture(material.specular, texCoord));
    else
        specular = specular * 0.7;

    /* 阴影 */
    float shadow = calcParallelLightShadow();

    // return (ambient + diffuse + specular);
    return ambient + (diffuse + specular) * (1.0 - shadow);
    // return vec3(texture(parallelLightShadowMap, texCoord).r); // 测试阴影贴图是否传递成功
}

vec3 calcPointLight(PointLight light, vec3 n) {
    /* 环境光 */
    vec3 ambient = light.ambient * vec3(texture(material.albedo, texCoord));

    /* 漫反射 */
    vec3 lightDir = normalize(light.position - fragPos);
    float diff = max(dot(n, lightDir), 0.0);
    vec3 diffuse = light.diffuse * diff;
    if (material.enableAlbedo)
        diffuse = diffuse * vec3(texture(material.albedo, texCoord));
    else
        diffuse = diffuse * vec3(0.7);

    /* 反射 */
    vec3 reflectDir = reflect(-lightDir, n);
    vec3 viewDir = normalize(viewWorldPos - fragPos);
    // float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 halfDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(n, halfDir), 0.0), material.shininess);
    vec3 specular = light.specular * spec;
    if (material.enableSpecular)
        specular = specular * vec3(texture(material.specular, texCoord));
    else
        specular = specular * 0.7;

    /* 衰减 */
    float dist = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));

    return (ambient + diffuse + specular) * attenuation;
}

float calcSpotLightShadow() {
    float bias = 0.0001;
    vec3 projCoords = spotLightClipCoords.xyz / spotLightClipCoords.w; // 透除，转为 NDC（-1~1）
    projCoords = projCoords * 0.5 + 0.5; // 规范化转换到 [0, 1] 范围

    float currentDepth = projCoords.z; // 当前片元的深度值
    float shadow = 0.0;

    // PCF: 3x3 kernel
    vec2 texelSize = 1.0 / textureSize(spotLightShadowMap, 0);
    for(int x = -1; x <= 1; ++x) {
        for(int y = -1; y <= 1; ++y) {
            float shadowDepth = texture(spotLightShadowMap, projCoords.xy + vec2(x, y) * texelSize).r;
            if(projCoords.z <= 1.0)
                shadow += (currentDepth - bias) > shadowDepth ? 1.0 : 0.0;
        }
    }
    shadow /= 9.0;
    return shadow;
}
vec3 calcSpotLight(SpotLight light, vec3 n) {
    /* 环境光 */
    vec3 ambient = light.ambient * vec3(texture(material.albedo, texCoord));

    /* 漫反射 */
    vec3 lightDir = normalize(light.position - fragPos);
    float diff = max(dot(n, lightDir), 0.0);
    vec3 diffuse = light.diffuse * diff;
    if (material.enableAlbedo)
        diffuse = diffuse * vec3(texture(material.albedo, texCoord));
    else
        diffuse = diffuse * vec3(0.7);

    /* 反射 */
    vec3 reflectDir = reflect(-lightDir, n);
    vec3 viewDir = normalize(viewWorldPos - fragPos);
    // float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 halfDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(n, halfDir), 0.0), material.shininess);
    vec3 specular = light.specular * spec;
    if (material.enableSpecular)
        specular = specular * vec3(texture(material.specular, texCoord));
    else
        specular = specular * 0.7;

    /* 衰减 */
    float dist = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));

    /* 聚光 */
    float theta = dot(lightDir, normalize(-light.direction));
    float epsilon = light.innerCutOff - light.outerCutOff;
    float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);

    /* 阴影 */
    float shadow = calcSpotLightShadow();
    return (ambient + (diffuse + specular) * (1 - shadow)) * attenuation * intensity;
    // return (ambient + diffuse + specular) * attenuation * intensity;
}

void main()
{
    /* 计算法线 */
    vec3 norm; // 透视插值后要重新计算
    if (material.enableNormal) {
        vec3 texNormal = texture(material.normal, texCoord).rgb;
        texNormal = normalize(texNormal * 2.0 - 1.0); // 映射到 [-1, 1]
        texNormal.y *= -1.0; // 因为法线贴图是上下翻转读取的，这导致 y 值也翻转了
        norm = normalize(tbn * texNormal); // 切线空间 -> 世界空间
    } else {
        norm = normalize(normal); // 透视插值后要重新计算
    }

    vec3 finalColor = vec3(0.0);
    finalColor += calcParallelLight(parallelLight, norm);
    finalColor += calcPointLight(pointLight, norm);
    // finalColor += calcSpotLight(spotLight, norm);
    fragColor = vec4(finalColor, 1.0); // 输出颜色

    /* 输出高亮区域 */
    float brightness = dot(fragColor.rgb, vec3(0.2126, 0.7152, 0.0722)); // sRGB 亮度算法
    if(brightness > 1.4)
        brightColor = vec4(fragColor.rgb, 1.0);
    else
        brightColor = vec4(0.0, 0.0, 0.0, 1.0); // 没有高亮区域时输出黑色

    // 临时替换 main 函数中的内容来调试
    // fragColor = vec4(norm * 0.5 + 0.5, 1.0); // 查看法线是否正确
    // fragColor = vec4(normalize(-parallelLight.direction) * 0.5 + 0.5, 1.0); // 查看光照方向
}
