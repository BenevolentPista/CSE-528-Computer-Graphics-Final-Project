#include "shape/Cone.h"
#include "util/Shader.h" // Assuming Shader is your utility class

Cone::Cone(
    Shader * pShader,
    float baseRadius,
    float height,
    const glm::vec3 & color,
    const glm::mat4 & model
)
    : GLShape(pShader, model),
      baseRadius(baseRadius),
      height(height),
      color(color)
{
    // ... (Your existing VAO/VBO setup for a single vertex patch remains the same) ...
    // Placeholder attribute array "layout (position = 0) in float null"
    // from Sphere.cpp should be reused here.
}


void Cone::render(float timeElapsedSinceLastFrame)
{
    pShader->use();
    pShader->setMat4("model", model);
    pShader->setFloat("baseRadius", baseRadius);
    pShader->setFloat("height", height);
    pShader->setVec3("color", color);

    // IMPORTANT: Disable culling so we can see the "inside" of the base from the bottom
    glDisable(GL_CULL_FACE);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    
    glPatchParameteri(GL_PATCH_VERTICES, 1);

    // --- DRAW 1: The Cone Side ---
    pShader->setInt("isBase", 0); 
    glDrawArrays(GL_PATCHES, 0, 1);
    
    // --- DRAW 2: The Flat Base ---
    pShader->setInt("isBase", 1);
    glDrawArrays(GL_PATCHES, 0, 1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}