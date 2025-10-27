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

in vec3 normal;
in vec3 fragPos;
in vec2 texCoord;

out vec4 fragColor;

uniform vec3 viewWorldPos;
uniform Material material;
uniform ParallelLight parallelLight;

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
    // float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 halfDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(n, halfDir), 0.0), material.shininess);
    // vec3 specular = light.specular * spec * vec3(texture(material.specular, texCoord));
    vec3 specular = light.specular * spec * 0.7;

    return (ambient + diffuse + specular);
}

void main()
{
    vec3 norm = normalize(normal);
    fragColor = vec4(calcParallelLight(parallelLight, norm), 1.0);
}
