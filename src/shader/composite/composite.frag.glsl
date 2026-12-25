// Compositing Fragment Shader
#version 330 core

// Texture coordinates from Vertex Shader
in vec2 TexCoords;

// Uniforms for the three source textures
uniform sampler2D ambientMap;
uniform sampler2D litMap;
uniform sampler2D outlineMap;

// Output color
out vec4 color;

void main()
{
    vec3 ambientColor = texture(ambientMap, TexCoords).rgb;
    vec3 litColor = texture(litMap, TexCoords).rgb;
    float outlineR = texture(outlineMap, TexCoords).r;
    vec3 outlineValue = vec3(outlineR, outlineR, outlineR);

    vec3 combinedLighting = ambientColor + litColor;
    vec3 finalColor = combinedLighting * outlineValue;

    color = vec4(finalColor, 1.0);
    // color = vec4(ambientColor, 1.0);
    // color = vec4(outlineValue, 1.0);
    // color = vec4(litColor, 1.0);
}