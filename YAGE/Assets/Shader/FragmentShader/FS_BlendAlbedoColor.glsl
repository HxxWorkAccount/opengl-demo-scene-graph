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
};

in vec3 normal;
in vec3 fragPos;
in vec2 texCoord;

out vec4 fragColor;

uniform vec3 viewWorldPos;
uniform Material material;
uniform ParallelLight parallelLight;
uniform PointLight pointLight;
uniform SpotLight spotLight;

vec3 calcParallelLight(ParallelLight light, vec3 n) {
    vec4 albedoColor = texture(material.albedo, texCoord);
    /* 环境光 */
    vec3 ambient = light.ambient * albedoColor.rgb;

    /* 漫反射 */
    vec3 lightDir = normalize(-light.direction);
    float diff = max(dot(n, lightDir), 0.0);
    vec3 diffuse = light.diffuse * diff * albedoColor.rgb;

    /* 反射 */
    vec3 reflectDir = reflect(-lightDir, n);
    vec3 viewDir = normalize(viewWorldPos - fragPos);
    // float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 halfDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(n, halfDir), 0.0), material.shininess);
    vec3 specular = light.specular * spec * vec3(texture(material.specular, texCoord));

    return (ambient + diffuse + specular) * albedoColor.a;
}

vec3 calcPointLight(PointLight light, vec3 n) {
    vec4 albedoColor = texture(material.albedo, texCoord);
    /* 环境光 */
    vec3 ambient = light.ambient * albedoColor.rgb;

    /* 漫反射 */
    vec3 lightDir = normalize(light.position - fragPos);
    float diff = max(dot(n, lightDir), 0.0);
    vec3 diffuse = light.diffuse * diff * albedoColor.rgb;

    /* 反射 */
    vec3 reflectDir = reflect(-lightDir, n);
    vec3 viewDir = normalize(viewWorldPos - fragPos);
    // float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 halfDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(n, halfDir), 0.0), material.shininess);
    vec3 specular = light.specular * spec * vec3(texture(material.specular, texCoord));

    /* 衰减 */
    float dist = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));

    return (ambient + diffuse + specular) * attenuation * albedoColor.a;
}

vec3 calcSpotLight(SpotLight light, vec3 n) {
    vec4 albedoColor = texture(material.albedo, texCoord);
    /* 环境光 */
    vec3 ambient = light.ambient * albedoColor.rgb;

    /* 漫反射 */
    vec3 lightDir = normalize(light.position - fragPos);
    float diff = max(dot(n, lightDir), 0.0);
    vec3 diffuse = light.diffuse * diff * albedoColor.rgb;

    /* 反射 */
    vec3 reflectDir = reflect(-lightDir, n);
    vec3 viewDir = normalize(viewWorldPos - fragPos);
    // float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 halfDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(n, halfDir), 0.0), material.shininess);
    vec3 specular = light.specular * spec * vec3(texture(material.specular, texCoord));

    /* 衰减 */
    float dist = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));

    /* 聚光 */
    float theta = dot(lightDir, normalize(-light.direction));
    float epsilon = light.innerCutOff - light.outerCutOff;
    float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);

    return (ambient + diffuse + specular) * attenuation * intensity * albedoColor.a;
}

void main()
{
    vec3 norm = normalize(normal);
    vec4 albedoColor = texture(material.albedo, texCoord);
    if (albedoColor.a < 0.1)
            discard;
    vec3 finalColor = vec3(0.0);
    float alpha = albedoColor.a;
    finalColor += calcParallelLight(parallelLight, norm);
    // finalColor += calcPointLight(pointLight, norm);
    // finalColor += calcSpotLight(spotLight, norm);
    fragColor = vec4(finalColor, alpha); // 输出颜色
    // fragColor = texture(material.albedo, texCoord);
}
