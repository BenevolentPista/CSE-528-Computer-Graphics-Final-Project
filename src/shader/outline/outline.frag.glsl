#version 410 core
out vec4 final_Color;

in vec2 v_TexCoord;

// Textures from NormalBuffer.cpp
uniform sampler2D texPass1;
uniform sampler2D texPass2;
uniform sampler2D depthTexture;

// Screen resolution
uniform vec2 pixelSize;

// Outline thresholds
uniform float k_p = 0.001; // Depth silhouette threshold
uniform float k_a = 0.2;   // Normal crease threshold

// Outline thickness in pixels.
uniform float thickness = 2.5; 

// Helper function to get the paper's "normal" value at a point
vec3 getNormalVector(vec2 coord)
{
    vec3 I1 = texture(texPass1, coord).rgb;
    vec3 I2 = texture(texPass2, coord).rgb;

    vec3 N_encoded = I1 - I2;
    // Check if the vector length is near zero to avoid dividing by zero (NaN)
    if (dot(N_encoded, N_encoded) < 0.0001) 
    {
        return vec3(0.0, 0.0, 0.0);
    }

    return normalize(N_encoded);
}

void main()
{
    // --- Define offsets based on thickness ---
    vec2 h_offset = vec2(pixelSize.x * thickness, 0.0);
    vec2 v_offset = vec2(0.0, pixelSize.y * thickness);

    // --- 1. Silhouette Detection (Z-Buffer) ---
    float center_Depth = texture(depthTexture, v_TexCoord).r;
    float d_R = texture(depthTexture, v_TexCoord + h_offset).r;
    float d_L = texture(depthTexture, v_TexCoord - h_offset).r;
    float d_T = texture(depthTexture, v_TexCoord + v_offset).r;
    float d_B = texture(depthTexture, v_TexCoord - v_offset).r;
    
    float depth_grad_h = max(abs(d_R - center_Depth), abs(d_L - center_Depth));
    float depth_grad_v = max(abs(d_T - center_Depth), abs(d_B - center_Depth));
    float depth_Gradient = max(depth_grad_h, depth_grad_v);
    
    // --- 2. Crease Edge Detection (Normal Buffer) ---
    vec3 center_Normal = getNormalVector(v_TexCoord);
    vec3 n_R = getNormalVector(v_TexCoord + h_offset);
    vec3 n_L = getNormalVector(v_TexCoord - h_offset);
    vec3 n_T = getNormalVector(v_TexCoord + v_offset);
    vec3 n_B = getNormalVector(v_TexCoord - v_offset);

    float normal_grad_h = max(length(n_R - center_Normal), length(n_L - center_Normal));
    float normal_grad_v = max(length(n_T - center_Normal), length(n_B - center_Normal));
    float normal_Gradient = max(normal_grad_h, normal_grad_v);

    // --- 3. Combine and Threshold ---
    // Smoothstep creates a smoother transition for antialiasing the line edge
    float silhouette = smoothstep(k_p, k_p + 0.001, depth_Gradient);
    float crease = smoothstep(k_a, k_a + 0.1, normal_Gradient);
    
    // Total outline strength (where 1.0 is a strong outline)
    float outlineStrength = max(silhouette, crease);
    
    // We want the final texture to be (1.0 - outlineStrength)
    // This results in:
    // - 0.0 (Black) where there is an outline (1.0 - 1.0)
    // - 1.0 (White) where there is no outline (1.0 - 0.0)
    float outlineBufferValue = 1.0 - outlineStrength;

    // Output the resulting value. Since we initialized the FBO with GL_R8, 
    // writing to all channels is usually fine, but specifying one is cleanest.
    final_Color = vec4(outlineBufferValue, outlineBufferValue, outlineBufferValue, 1.0);
}