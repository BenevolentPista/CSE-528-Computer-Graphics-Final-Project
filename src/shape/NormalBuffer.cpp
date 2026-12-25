#include "shape/Line.h"
#include "shape/NormalBuffer.h"
#include "util/Shader.h"
#include <glad/glad.h>
#include <vector>
#include <glm/glm.hpp>
#include <iostream>
#include <memory>

NormalBuffer::NormalBuffer(
    Shader* pShader,
    std::vector<std::unique_ptr<Renderable>>* pShapes,
    const std::vector<float>& normalBuffer,
    const glm::mat4& model,
    int width,
    int height
)
    : GLShape(pShader, model), pShapes(pShapes), normalBuffer(normalBuffer),
    fbo1(0), tex1(0),
      fbo2(0), tex2(0),
      depthTex(0)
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
        0,                  // attribute index in shader (location = 0)
        2,                  // number of components (x, y)                 
        GL_FLOAT,
        GL_FALSE,           // type  
        4 * sizeof(float),  // stride (each vertex has 4 floats: x y u v)
        (void*)0            // offset in bytes (position starts at beginning)
    );

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(
        1, 
        2, 
        GL_FLOAT, 
        GL_FALSE, 
        4 * sizeof(float), 
        (void*)(2 * sizeof(float)
    ));

    glBindVertexArray(0);
}

// Helper to set up an FBO and texture
void NormalBuffer::setupFBO(GLuint& fbo, GLuint& tex, int width, int height)
{
    // 1). Create a buffer for the data
    if (fbo == 0) glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);

    //  2). Create a buffer for the texture
    if (tex == 0) glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    // Use GL_RGB32F for floating point data
    // GL_NEAREST needed as GL_LINEAR will be incorrect
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB32F, width, height, 0, GL_RGB, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    // BUG: If not specified, then adding to the top of the screen wil cycle back to the bottom
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    // Instruct the FBO to use the texture for color output
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, tex, 0);

    // 3). Depth buffer needed to handle depth in 3D renders
    if (depthTex == 0) glGenTextures(1, &depthTex);
    glBindTexture(GL_TEXTURE_2D, depthTex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, width, height, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    // Instruct the FBO to use this texture for depth
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthTex, 0);

    // Check FBO status
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cerr << "Framebuffer not complete!\n";

    glViewport(0, 0, width, height);
    GLfloat oldClearColor[4];
    glGetFloatv(GL_COLOR_CLEAR_VALUE, oldClearColor);

    // Set clear color to pure BLACK (Transparent) for calculation buffers
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    
    // Clear the buffer
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Restore the original clear color so your main screen stays Teal
    glClearColor(oldClearColor[0], oldClearColor[1], oldClearColor[2], oldClearColor[3]);
}


void NormalBuffer::renderPass1(int width, int height, const glm::mat4 &view, const glm::mat4 &projection)
{
    setupFBO(fbo1, tex1, width, height);

    // DEFINE LIGHTS FOR PASS 1 (+X, +Y, +Z)
    glm::vec3 lightR(1.0f, 0.0f, 0.0f);
    glm::vec3 lightG(0.0f, 1.0f, 0.0f);
    glm::vec3 lightB(0.0f, 0.0f, 1.0f);

    // FIX: Pass view and projection to renderScene
    renderScene(view, projection, lightR, lightG, lightB);
    
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}


void NormalBuffer::renderPass2(int width, int height, const glm::mat4 &view, const glm::mat4 &projection)
{
    setupFBO(fbo2, tex2, width, height);

    // DEFINE LIGHTS FOR PASS 2 (-X, -Y, -Z)
    glm::vec3 lightR(-1.0f, 0.0f, 0.0f);
    glm::vec3 lightG(0.0f, -1.0f, 0.0f);
    glm::vec3 lightB(0.0f, 0.0f, -1.0f);

    // FIX: Pass view and projection to renderScene
    renderScene(view, projection, lightR, lightG, lightB);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}


// FIX: Update signature to accept view and projection
void NormalBuffer::renderScene(const glm::mat4 &view, const glm::mat4 &projection, glm::vec3 r, glm::vec3 g, glm::vec3 b)
{
    for (auto& s : *pShapes)
    {
        if (dynamic_cast<Line*>(s.get())) {
            continue; 
        }

        GLShape* glShape = dynamic_cast<GLShape*>(s.get());
        if (!glShape) continue;

        Shader* currentShader = glShape->getShader();
        currentShader->use();

        currentShader->setVec3("lightDirR", r);
        currentShader->setVec3("lightDirG", g);
        currentShader->setVec3("lightDirB", b);
        currentShader->setMat4("view", view);
        currentShader->setMat4("projection", projection);
        currentShader->setBool("calculatingNormals", true);

        s->render(0.0f);
    }
}


void NormalBuffer::render(
    float timeElapsedSinceLastFrame, 
    int width, 
    int height, 
    glm::mat4 &view, 
    const glm::mat4 &projection, 
    Shader* normalBufferCalculationShader, 
    Shader* normalBufferDisplayShader)
{
    // Prepare for Shader Swapping
    std::vector<Shader*> originalShaders;
    for (auto& s : *pShapes)
    {
        GLShape* glShape = dynamic_cast<GLShape*>(s.get());
        if (glShape) {
            // Save the original shader
            originalShaders.push_back(glShape->getShader()); 
            
            // Swap to the normal buffer shader (pShader of NormalBuffer)
            glShape->getShader()->setBool("calculatingNormals", true);
        }
    }

    // 1. Perform two rendering passes
    renderPass1(width, height, view, projection);
    renderPass2(width, height, view, projection);

    // 2). Restore the shaders
    int i = 0;
    for (auto& s : *pShapes)
    {
        GLShape* glShape = dynamic_cast<GLShape*>(s.get());
        if (glShape) {
            glShape->getShader()->setBool("calculatingNormals", false);
        }
    }

    // Code to render the normal buffer
    // Uncomment to see what it looks like
    // // 2). Checks if FBO1 and FBO2 are populated
    // // Make sure we are rendering to the screen properly
    // glBindFramebuffer(GL_FRAMEBUFFER, 0);
    // glViewport(0, 0, width, height);
    // glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    // normalBufferDisplayShader->use();

    // glActiveTexture(GL_TEXTURE0);
    // glBindTexture(GL_TEXTURE_2D, tex1);
    
    // glActiveTexture(GL_TEXTURE1);
    // glBindTexture(GL_TEXTURE_2D, tex2);

    // // 2. Tell the shader which texture unit to use for each uniform
    // // (Assuming your display shader has uniforms named "texPass1" and "texPass2")
    // normalBufferDisplayShader->setInt("screenTexture1", 0);
    // normalBufferDisplayShader->setInt("screenTexture2", 1);

    // // 3. Bind the fullscreen quad VAO
    // glBindVertexArray(vao);

    // // 4. Draw the quad using a triangle strip (4 vertices)
    // glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

    // // 5. Unbind the VAO (good practice)
    // glBindVertexArray(0);
}


// NOT BEING USED

void NormalBuffer::render(float timeElapsedSinceLastFrame)
{
    // You can forward to the version with width/height if you want:
    int width = 1000;
    int height = 1000;
    // render(timeElapsedSinceLastFrame, width, height);
}