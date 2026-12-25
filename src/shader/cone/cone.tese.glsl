#version 410 core

layout (quads, equal_spacing, ccw) in;

out vec3 ourNormal;
out vec3 ourFragPos;
out vec3 ourColor;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

uniform float baseRadius;
uniform float height;
uniform vec3 color;

// New uniform to switch between Side (0) and Base (1)
uniform int isBase;

const float kPi = 3.14159265358979323846f;

void main()
{
    // 1. Mandatory gl_in reference
    vec4 unused = gl_in[0].gl_Position; 

    // 2. Tessellation Coordinates
    float u = gl_TessCoord.x;
    float v = gl_TessCoord.y;
    
    float phi = 2.0f * kPi * u;
    
    vec3 pos;
    vec3 localNormal;

    // -----------------------------------------------------------
    // LOGIC SWITCH: Check if we are drawing the Base or the Side
    // -----------------------------------------------------------
    if (isBase == 1)
    {
        // --- BASE (Disk at Z=0) ---
        // Map v to radius (0 to R)
        float r = baseRadius * v; 
        
        pos = vec3(
            r * cos(phi),
            r * sin(phi),
            0.0f
        );

        // Normal points straight down
        localNormal = vec3(0.0f, 0.0f, -1.0f);
    }
    else
    {
        // --- SIDE (Cone curved surface) ---
        // v=0 is base, v=1 is tip
        float r = baseRadius * (1.0f - v);
        float z = height * v;

        pos = vec3(
            r * cos(phi),
            r * sin(phi),
            z
        );

        // Calculate Cone Normal
        float slantHeight = sqrt(baseRadius * baseRadius + height * height);
        float radialScale = height / slantHeight; 
        float zScale = baseRadius / slantHeight;

        localNormal = normalize(vec3(
            radialScale * cos(phi),
            radialScale * sin(phi),
            zScale
        ));
    }

    // -------------------
    // 3. Output
    // -------------------
    gl_Position = projection * view * model * vec4(pos, 1.0f);
    
    ourFragPos = vec3(model * vec4(pos, 1.0f));
    ourNormal = normalize(mat3(transpose(inverse(model))) * localNormal);
    ourColor = color;
}