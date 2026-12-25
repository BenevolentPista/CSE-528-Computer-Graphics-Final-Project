#include "shape/Cuboid.h"
#include "util/Shader.h"
#include <vector>

Cuboid::Cuboid(
    Shader * pShader, 
    const glm::vec3 & center, 
    float length, 
    float breadth, 
    float height, 
    const glm::vec3 & color, 
    const glm::mat4 & model
)
    : GLShape(pShader, model), center(center), length(length), breadth(breadth), height(height), color(color)
{
    // 1. Calculate half dimensions
    float x = length / 2.0f;
    float y = breadth / 2.0f;
    float z = height / 2.0f;

    // 2. Define vertices (Position + Normal)
    // We need 36 vertices because normals are different for each face.
    // Format: PosX, PosY, PosZ, NormX, NormY, NormZ
    std::vector<float> vertices = {
        // Front face (+Z)
        -x, -y,  z,  0.0f,  0.0f,  1.0f,
         x, -y,  z,  0.0f,  0.0f,  1.0f,
         x,  y,  z,  0.0f,  0.0f,  1.0f,
         x,  y,  z,  0.0f,  0.0f,  1.0f,
        -x,  y,  z,  0.0f,  0.0f,  1.0f,
        -x, -y,  z,  0.0f,  0.0f,  1.0f,

        // Back face (-Z)
        -x, -y, -z,  0.0f,  0.0f, -1.0f,
        -x,  y, -z,  0.0f,  0.0f, -1.0f,
         x,  y, -z,  0.0f,  0.0f, -1.0f,
         x,  y, -z,  0.0f,  0.0f, -1.0f,
         x, -y, -z,  0.0f,  0.0f, -1.0f,
        -x, -y, -z,  0.0f,  0.0f, -1.0f,

        // Left face (-X)
        -x,  y,  z, -1.0f,  0.0f,  0.0f,
        -x,  y, -z, -1.0f,  0.0f,  0.0f,
        -x, -y, -z, -1.0f,  0.0f,  0.0f,
        -x, -y, -z, -1.0f,  0.0f,  0.0f,
        -x, -y,  z, -1.0f,  0.0f,  0.0f,
        -x,  y,  z, -1.0f,  0.0f,  0.0f,

        // Right face (+X)
        x,  y,  z,  1.0f,  0.0f,  0.0f,
        x, -y, -z,  1.0f,  0.0f,  0.0f,
        x,  y, -z,  1.0f,  0.0f,  0.0f,
        x, -y, -z,  1.0f,  0.0f,  0.0f,
        x,  y,  z,  1.0f,  0.0f,  0.0f,
        x, -y,  z,  1.0f,  0.0f,  0.0f,

        // Top face (+Y)
        -x,  y, -z,  0.0f,  1.0f,  0.0f,
        -x,  y,  z,  0.0f,  1.0f,  0.0f,
         x,  y,  z,  0.0f,  1.0f,  0.0f,
         x,  y,  z,  0.0f,  1.0f,  0.0f,
         x,  y, -z,  0.0f,  1.0f,  0.0f,
        -x,  y, -z,  0.0f,  1.0f,  0.0f,

        // Bottom face (-Y)
        -x, -y, -z,  0.0f, -1.0f,  0.0f,
         x, -y, -z,  0.0f, -1.0f,  0.0f,
         x, -y,  z,  0.0f, -1.0f,  0.0f,
         x, -y,  z,  0.0f, -1.0f,  0.0f,
        -x, -y,  z,  0.0f, -1.0f,  0.0f,
        -x, -y, -z,  0.0f, -1.0f,  0.0f,
    };

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    
    // Upload the data
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    // Attribute 0: Position (3 floats)
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);

    // Attribute 1: Normal (3 floats)
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Cuboid::render(float timeElapsedSinceLastFrame)
{
    pShader->use();
    pShader->setMat4("model", model);
    
    // We don't need to pass length/breadth/height to shader anymore, 
    // because the vertices are already in the correct positions in the VBO.
    // But we do need center (unless you bake center into the vertices above) and color.
    pShader->setVec3("center", center);
    pShader->setVec3("color", color);

    glBindVertexArray(vao);
    // Draw 36 vertices (triangles)
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);
}