#version 410 core

layout (location = 0) in vec2 a_Pos;
layout (location = 1) in vec2 a_TexCoord;

// CHANGE THIS NAME to match the fragment shader
out vec2 TexCoords; 

void main()
{
    TexCoords = a_TexCoord;
    gl_Position = vec4(a_Pos.x, a_Pos.y, 0.0, 1.0);
}