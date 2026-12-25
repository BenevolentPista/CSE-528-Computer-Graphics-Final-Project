#version 330 core

out vec4 FragColor;
in vec2 TexCoords;

uniform sampler2D screenTexture1;
uniform sampler2D screenTexture2;

void main()
{
    // Sample the textures
    vec3 colorI1 = texture(screenTexture1, TexCoords).rgb;
    vec3 colorI2 = texture(screenTexture2, TexCoords).rgb;

    // USE ABS()
    // Since we subtract opposing lights (e.g., Right - Left),
    // one side will always be negative. We need the absolute difference.
    vec3 diff = abs(colorI1 - colorI2);

    // FragColor = vec4(colorI1, 1.0);
    // FragColor = vec4(colorI2, 1.0);
    FragColor = vec4(diff, 1.0);
}