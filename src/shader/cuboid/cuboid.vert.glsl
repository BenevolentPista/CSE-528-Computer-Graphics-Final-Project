#version 450 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;

out vec3 ourFragPos;
out vec3 ourNormal;
out vec3 ourColor;

uniform mat4 projection;
uniform mat4 view;
uniform mat4 model;
uniform vec3 center;
uniform vec3 color;

void main()
{
    // Apply the local vertex position to the object center
    vec3 worldPos = aPos + center; 
    
    ourFragPos = vec3(model * vec4(worldPos, 1.0));
    
    // Calculate Normal Matrix to handle non-uniform scaling
    mat3 normalMatrix = transpose(inverse(mat3(model)));
    ourNormal = normalize(normalMatrix * aNormal);
    
    ourColor = color;
    
    gl_Position = projection * view * vec4(ourFragPos, 1.0);
}