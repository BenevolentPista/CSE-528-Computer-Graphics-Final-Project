#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal; // Assuming normal is at location 1

out vec3 WorldNormal;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    // Transform vertex to clip space
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    
    // Transform normal to world space
    // Use the inverse transpose of the model-view matrix for correct normal transformation
    // If only model is available: 
    WorldNormal = mat3(transpose(inverse(model))) * aNormal;
}