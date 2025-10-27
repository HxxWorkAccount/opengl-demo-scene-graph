#version 410 core

in vec3 normal;
in vec3 fragPos;
in vec2 texCoord;

out vec4 outputColor;

uniform bool horizontal;
uniform sampler2D image;

void main()
{             
    // outputColor = texture(image, texCoord); // test
    float weight[9] = float[] (0.227027, 0.1945946, 0.1216216, 0.054054, 0.016216, 0.008, 0.004, 0.002, 0.001);
    // float weight[5] = float[] (0.227027, 0.1945946, 0.1216216, 0.054054, 0.016216);

    // vec2 texOffset = 1.0 / textureSize(image, 0); // gets size of single texel
    vec2 texOffset = 1.0 / textureSize(image, 0); // gets size of single texel
    vec3 result = texture(image, texCoord).rgb * weight[0]; // current fragment's contribution
    if(horizontal) {
        for(int i = 1; i < 9; ++i) {
            result += texture(image, texCoord + vec2(texOffset.x * i, 0.0)).rgb * weight[i];
            result += texture(image, texCoord - vec2(texOffset.x * i, 0.0)).rgb * weight[i];
        }
    } else {
        for(int i = 1; i < 9; ++i) {
            result += texture(image, texCoord + vec2(0.0, texOffset.y * i)).rgb * weight[i];
            result += texture(image, texCoord - vec2(0.0, texOffset.y * i)).rgb * weight[i];
        }
    }
    outputColor = vec4(result, 1.0);
}
