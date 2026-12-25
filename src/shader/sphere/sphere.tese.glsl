#version 410 core

// CHANGE THIS LINE: 'ccw' -> 'cw'
// The mathematical mapping wraps the sphere "inwards", so we generate 
// vertices in Clockwise (cw) order to counteract this and produce a 
// standard Counter-Clockwise (ccw) surface normal.
layout (quads, equal_spacing, cw) in; 

out vec3 ourNormal;
out vec3 ourFragPos;
out vec3 ourColor;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

uniform vec3 center;
uniform float radius;
uniform vec3 color;

// Used for fixing shadow issue in scene-1
uniform bool isShadowPass;
uniform float shadowGeometryScale = 1.02;

const float kPi = 3.14159265358979323846f;

void main()
{
    // ... (Keep the rest of your code exactly the same) ...
    vec4 WC = gl_in[0].gl_Position;

    float u = gl_TessCoord.x;
    float v = gl_TessCoord.y;

    float phi = 2.0f * kPi * u;
    float theta = kPi * v;

    vec3 pos = center + vec3(radius * sin(theta) * cos(phi), radius * sin(theta) * sin(phi), radius * cos(theta));
    if (isShadowPass)
    {
        vec4 scaledPos = vec4(pos.xyz * shadowGeometryScale, 1.0);
        gl_Position = projection * view * model * scaledPos;
    }
    else
    {
        gl_Position = projection * view * model * vec4(pos, 1.0f);
    }

    ourFragPos = vec3(model * vec4(pos, 1.0f));

    vec3 localNormal = normalize(pos - center);
    ourNormal = normalize(mat3(transpose(inverse(model))) * localNormal);
    ourColor = color;
}