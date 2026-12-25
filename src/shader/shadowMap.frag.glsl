#version 330 core
in vec2 TexCoord;
out vec4 FragColor;

uniform sampler2D depthMap;

uniform float near;
uniform float far;

float LinearizeDepth(float depth)
{
    float z = depth * 2.0 - 1.0; // back to NDC
    return (2.0 * near * far) / (far + near - z * (far - near));
}

void main()
{
    float depthValue = texture(depthMap, TexCoord).r;
    // float depthValue = texture(depthMap, vec2(TexCoord.x, 1.0 - TexCoord.y)).r;

    float linearDepth = LinearizeDepth(depthValue) / far;
    
    FragColor = vec4(vec3(linearDepth), 1.0);
    // FragColor = vec4(vec3(depthValue), 1.0);
}
