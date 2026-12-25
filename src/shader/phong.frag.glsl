#version 410 core

in vec3 ourFragPos;
in vec3 ourNormal;
in vec3 ourColor;

out vec4 fragColor;

uniform vec3 viewPos;
uniform vec3 ambientLightColor;
uniform bool renderShadows;

struct Light {
    vec3 position;
    vec3 color;
};

// Maximum lights matching your C++ definitions
#define MAX_LIGHTS 5
uniform Light lights[MAX_LIGHTS];
uniform int lightCount;

// Used for drawing shadows w.r.t a light source
uniform sampler2D shadowMaps[MAX_LIGHTS];
uniform mat4 lightSpaceMatrices[MAX_LIGHTS];

uniform bool celShading;
uniform bool calculatingNormals;
uniform bool calculatingShadowMap = false;

uniform vec3 lightDirR; // (1, 0, 0)
uniform vec3 lightDirG; // (0, 1, 0)
uniform vec3 lightDirB; // (0, 0, 1)

// Function to calculate shadow factor
// Returns 1.0 if in shadow, 0.0 if not
// Function to calculate shadow factor
// Returns 1.0 if in shadow, 0.0 if not (or values in between for soft edges)
float ShadowCalculation(vec4 fragPosLightSpace, int lightIndex, vec3 normal, vec3 lightDir)
{
    // Old is how I am rendering the shadows without using PCF
    // Currently set to true for debugging purposes
    bool old = false;

    // 1. Perform perspective divide
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;
    
    // 2. Transform to [0,1] range
    projCoords = projCoords * 0.5 + 0.5;

    // Keep shadow at 0.0 if outside the far_plane region
    if(projCoords.z > 1.0)
        return 0.0;

    // 3. Get depth of current fragment
    float currentDepth = projCoords.z;

    // 4. Calculate Bias
    // float DiffuseFactor = dot(normal, -lightDir);
    // float bias = 0.00000001;
    // float bias = mix(0.001, 0.0, DiffuseFactor);

    // float bias = max(0.05 * (1.0 - dot(normal, lightDir)), 0.005);
    float bias = max(0.005 * (1.0 - dot(normal, lightDir)), 0.005);

    if(old)
    {        
        // 3. Get closest depth value from light's perspective (from texture)
        // Note: dynamic indexing of samplers (shadowMaps[lightIndex]) requires GLSL 4.0+
        float closestDepth = texture(shadowMaps[lightIndex], projCoords.xy).r; 
        
        // 5. Apply Bias to prevent "Shadow Acne"
        // (Artifacts where the surface shadows itself due to resolution limits)
        // float bias = max(0.005 * (1.0 - dot(normal, lightDir)), 0.005);

        // 6. Compare (The algorithm from the paper Section 2.3.2)
        // "If z_l > z_s ... the point is in shadow"
        float shadow = currentDepth - bias > closestDepth ? 1.0 : 0.0;

        return shadow;
    }
    else
    {                
        // --- PCF (Percentage-Closest Filtering) START ---

        float shadow = 0.0;
        
        // Calculate size of a single texel (pixel in the texture)
        // textureSize requires GLSL 1.30+, available in your 4.10 version
        vec2 texelSize = 1.0 / textureSize(shadowMaps[lightIndex], 0);
        
        // Loop through a 3x3 kernel (surrounding pixels)
        for(int x = -1; x <= 1; ++x)
        {
            for(int y = -1; y <= 1; ++y)
            {
                // Sample the depth map at the offset
                float pcfDepth = texture(shadowMaps[lightIndex], projCoords.xy + vec2(x, y) * texelSize).r; 
                
                // Accumulate shadow factor (1.0 if occluded, 0.0 if lit)
                shadow += currentDepth - bias > pcfDepth ? 1.0 : 0.0;        
            }    
        }
        
        // Average the results (9 samples total)
        shadow /= 9.0;
        
        // --- PCF END ---

        return shadow;
    }
}

void main()
{
    // In a shadow map, there's no need to output the color of the pixel
    if (!calculatingShadowMap)
    {
        // Code for phong shading
        if (!calculatingNormals)
        {
            vec3 lighting = vec3(0.0f);
            vec3 norm = normalize(ourNormal);
            if (!gl_FrontFacing) {
                norm = -norm; 
            }
            vec3 viewDir = normalize(viewPos - ourFragPos);

            // 1. Ambient (Global, applied once or accumulated, usually once is cleaner)
            // The paper suggests ambient is always present.
            float ambientStrength = 0.4f;
            vec3 ambient = ambientStrength * ambientLightColor;
            lighting += ambient;

            // Loop through lights
            for(int i = 0; i < lightCount; i++)
            {
                vec3 lightPos = lights[i].position;
                vec3 lightColor = lights[i].color;
                vec3 lightDir = normalize(lights[i].position - vec3(0.0, 0.0, 0.0));

                // --- Diffuse ---
                float diff;
                if(celShading)
                    diff = step(0.0f, dot(norm, lightDir));
                else
                    diff = max(dot(norm, lightDir), 0.0f);
                vec3 diffuse = diff * lightColor;

                // --- Specular ---
                float specularStrength = 0.5f;
                vec3 reflectDir = reflect(-lightDir, norm);
                float spec = pow(max(dot(viewDir, reflectDir), 0.0f), 32);
                vec3 specular = specularStrength * spec * lightColor;

                float shadow = 0.0f;
                if (renderShadows)
                {
                    // --- Shadow Calculation ---
                    // 1. Transform World Position to this Light's Space
                    vec4 fragPosLightSpace = lightSpaceMatrices[i] * vec4(ourFragPos, 1.0);
                    
                    // 2. Calculate if in shadow (1.0 = shadow, 0.0 = lit)
                    shadow = ShadowCalculation(fragPosLightSpace, i, norm, lightDir);
                }

                // 3. Apply Shadow
                // If in shadow, we remove Diffuse and Specular. 
                // (1.0 - shadow) results in 0.0 if shadowed, 1.0 if lit.
                lighting += (1.0 - shadow) * (diffuse + specular);
            }

            fragColor = vec4(lighting * ourColor, 1.0f);
        }
        // Code for calculating the normal buffer
        else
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
            fragColor = vec4(max(diffuseR, 0.0), max(diffuseG, 0.0), max(diffuseB, 0.0), 1.0);
        }
    }
}