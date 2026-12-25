#version 450 core

layout (points) in;
// We output 12 triangles (triangle_strip is most efficient per face, but lets do separate triangles for clarity)
layout (triangle_strip, max_vertices = 24) out; 

uniform mat4 projection;
uniform mat4 view;
uniform mat4 model;

uniform vec3 center;
uniform float length;
uniform float breadth;
uniform float height;
uniform vec3 color;

out vec3 ourFragPos;
out vec3 ourNormal;
out vec3 ourColor;

void emitPoint(vec3 pos, vec3 normal) {
    ourFragPos = vec3(model * vec4(pos, 1.0));
    mat3 normalMatrix = transpose(inverse(mat3(model)));
    ourNormal = normalize(normalMatrix * normal);
    ourColor = color;
    gl_Position = projection * view * vec4(ourFragPos, 1.0);
    EmitVertex();
}

void createFace(vec3 centerPos, vec3 up, vec3 right, vec3 normal) {
    // Generate a quad (2 triangles) using a triangle strip
    // 4 vertices per face needed for a strip
    
    vec3 v1 = centerPos - right - up; // Bottom Left
    vec3 v2 = centerPos + right - up; // Bottom Right
    vec3 v3 = centerPos - right + up; // Top Left
    vec3 v4 = centerPos + right + up; // Top Right

    emitPoint(v1, normal);
    emitPoint(v2, normal);
    emitPoint(v3, normal);
    emitPoint(v4, normal);
    
    EndPrimitive();
}

void main() {    
    float x = length / 2.0;
    float y = breadth / 2.0;
    float z = height / 2.0;

    // Front Face (+Z)
    createFace(center + vec3(0,0,z), vec3(0,y,0), vec3(x,0,0), vec3(0,0,1));
    
    // Back Face (-Z)
    createFace(center + vec3(0,0,-z), vec3(0,y,0), vec3(-x,0,0), vec3(0,0,-1));
    
    // ... Repeat for other 4 faces ...
    // Note: You must ensure max_vertices is high enough (4 verts * 6 faces = 24)
}