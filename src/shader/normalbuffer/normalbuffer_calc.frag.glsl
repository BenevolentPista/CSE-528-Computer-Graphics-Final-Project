#version 410 core

in vec3 ourNormal;
in vec3 ourFragPos;
in vec3 ourColor;

out vec4 FragColor;

uniform vec3 lightDirR; // (1, 0, 0)
uniform vec3 lightDirG; // (0, 1, 0)
uniform vec3 lightDirB; // (0, 0, 1)

void main()
{
    vec3 N = normalize(ourNormal);
    vec3 Lr = normalize(lightDirR);
    vec3 Lg = normalize(lightDirG);
    vec3 Lb = normalize(lightDirB);

    // N.x, N.y, N.z (if uniforms are set as above)
    float diffuseR = dot(N, Lr);
    float diffuseG = dot(N, Lg);
    float diffuseB = dot(N, Lb);

    // This is your equation: vec4(max(nx,0), max(ny,0), max(nz,0), 1.0)
    FragColor = vec4(max(diffuseR, 0.0), max(diffuseG, 0.0), max(diffuseB, 0.0), 1.0);
}