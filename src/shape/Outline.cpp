#include "shape/Line.h"
#include "shape/NormalBuffer.h"
#include "shape/Outline.h"
#include "util/Shader.h"
#include <glad/glad.h>
#include <vector>
#include <glm/glm.hpp>
#include <iostream>
#include <memory>

Outline::Outline(
    Shader* pShader,
    const glm::mat4 & model,
    int width,
    int height
)
    : GLShape(pShader, model)
{
    // Create fullscreen quad
    float quadVertices[] = {
        // positions   // texCoords
        -1.0f, -1.0f,  0.0f, 0.0f,
         1.0f, -1.0f,  1.0f, 0.0f,
        -1.0f,  1.0f,  0.0f, 1.0f,
         1.0f,  1.0f,  1.0f, 1.0f
    };

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);
    
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        0,
        2, 
        GL_FLOAT, 
        GL_FALSE, 
        4 * sizeof(float), 
        (void*)0);
    
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(
        1, 
        2, 
        GL_FLOAT, 
        GL_FALSE, 
        4 * sizeof(float), 
        (void*)(2 * sizeof(float)));
    
    glBindVertexArray(0);
}

void Outline::render(
    int width,
    int height,
    GLuint texPass1, 
    GLuint texPass2, 
    GLuint depthTexture)
{
    // std::cout << "Rendering outline\n";

    // 0. Use the final outline shader
    pShader->use();

    // 1. Bind all the textures from the geometry passes
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texPass1);
    pShader->setInt("texPass1", 0);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, texPass2);
    pShader->setInt("texPass2", 1);
    
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, depthTexture);
    pShader->setInt("depthTexture", 2);

    // 2. Set uniforms for outline detection
    // You must add these uniforms to your shader class!
    pShader->setFloat("k_p", 0.0001f); // Silhouette threshold
    pShader->setFloat("k_a", 0.2f);   // Crease threshold
    pShader->setVec2("pixelSize", 1.0f / width, 1.0f / height); // (1/width, 1/height)

    // 3. Render the fullscreen quad to the screen
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glBindVertexArray(0);

    // Unbind textures
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, 0);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, 0);
}

// NOT BEING USED
void Outline::render(float timeElapsedSinceLastFrame)
{
    // You can forward to the version with width/height if you want:
    int width = 1000;
    int height = 1000;
    // render(timeElapsedSinceLastFrame, width, height);
}