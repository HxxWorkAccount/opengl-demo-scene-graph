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
    /* 环境光 */
    vec3 ambient = light.ambient * vec3(texture(material.albedo, texCoord));

    /* 漫反射 */
    vec3 lightDir = normalize(-light.direction);
    float diff = max(dot(n, lightDir), 0.0);
    vec3 diffuse = light.diffuse * diff * vec3(texture(material.albedo, texCoord));

    /* 反射 */
    vec3 reflectDir = reflect(-lightDir, n);
    vec3 viewDir = normalize(viewWorldPos - fragPos);

    // Phong 反射
    // float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    // Blinn-Phong 反射
    vec3 halfDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(n, halfDir), 0.0), material.shininess);

    // vec3 specular = light.specular * spec * vec3(texture(material.specular, texCoord));
    vec3 specular = light.specular * spec * 0.7;

    return (ambient + diffuse + specular);
}

vec3 calcPointLight(PointLight light, vec3 n) {
    /* 环境光 */
    vec3 ambient = light.ambient * vec3(texture(material.albedo, texCoord));

    /* 漫反射 */
    vec3 lightDir = normalize(light.position - fragPos);
    float diff = max(dot(n, lightDir), 0.0);
    vec3 diffuse = light.diffuse * diff * vec3(texture(material.albedo, texCoord));

    /* 反射 */
    vec3 reflectDir = reflect(-lightDir, n);
    vec3 viewDir = normalize(viewWorldPos - fragPos);
    vec3 halfDir = normalize(lightDir + viewDir);
    // float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    float spec = pow(max(dot(n, halfDir), 0.0), material.shininess);
    vec3 specular = light.specular * spec * vec3(texture(material.specular, texCoord));

    /* 衰减 */
    float dist = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));

    return (ambient + diffuse + specular) * attenuation;
}

vec3 calcSpotLight(SpotLight light, vec3 n) {
    /* 环境光 */
    vec3 ambient = light.ambient * vec3(texture(material.albedo, texCoord));

    /* 漫反射 */
    vec3 lightDir = normalize(light.position - fragPos);
    float diff = max(dot(n, lightDir), 0.0);
    vec3 diffuse = light.diffuse * diff * vec3(texture(material.albedo, texCoord));

    /* 反射 */
    vec3 reflectDir = reflect(-lightDir, n);
    vec3 viewDir = normalize(viewWorldPos - fragPos);
    vec3 halfDir = normalize(lightDir + viewDir);
    // float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    float spec = pow(max(dot(n, halfDir), 0.0), material.shininess);
    vec3 specular = light.specular * spec * vec3(texture(material.specular, texCoord));

    /* 衰减 */
    float dist = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));

    /* 聚光 */
    float theta = dot(lightDir, normalize(-light.direction));
    float epsilon = light.innerCutOff - light.outerCutOff;
    float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);

    return (ambient + diffuse + specular) * attenuation * intensity;
    // return (ambient + diffuse + specular) * attenuation;
}

void main()
{
    vec3 norm = normalize(normal);

    vec3 finalColor = vec3(0.0);
    finalColor += calcParallelLight(parallelLight, norm);
    // finalColor += calcPointLight(pointLight, norm);
    // finalColor += calcSpotLight(spotLight, norm);
    fragColor = vec4(finalColor, 1.0); // 输出颜色
}
