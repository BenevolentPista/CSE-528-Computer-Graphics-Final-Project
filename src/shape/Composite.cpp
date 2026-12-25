#include "shape/Composite.h"
#include "shape/Line.h"
#include "shape/NormalBuffer.h"
#include "shape/Outline.h"
#include "util/Shader.h"
#include <glad/glad.h>
#include <vector>
#include <glm/glm.hpp>
#include <iostream>
#include <memory>

Composite::Composite(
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

void Composite::render(
    int width,
    int height,
    GLuint ambient, 
    GLuint shadows, 
    GLuint outline)
{
    // std::cout << "Rendering Composite\n";

    // 0. Use the final Composite shader
    pShader->use();

    // 1. Bind all the textures from the geometry passes
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, ambient);
    pShader->setInt("ambientMap", 0);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, shadows);
    pShader->setInt("litMap", 1);
    
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, outline);
    pShader->setInt("outlineMap", 2);

    // 2. Render the fullscreen quad to the screen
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
void Composite::render(float timeElapsedSinceLastFrame)
{
    // You can forward to the version with width/height if you want:
    int width = 1000;
    int height = 1000;
    // render(timeElapsedSinceLastFrame, width, height);
}