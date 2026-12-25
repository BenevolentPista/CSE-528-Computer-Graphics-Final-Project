#include "app/App.h"
#include "shape/Line.h"
#include "shape/ShadowMap.h"
#include "shape/Sphere.h"
#include "shape/Cuboid.h"
#include "util/Shader.h"
#include <glad/glad.h>
#include <vector>
#include <glm/glm.hpp>
#include <iostream>
#include <memory>

ShadowMap::ShadowMap(
    Shader* pShader,
    std::vector<std::unique_ptr<Renderable>>* pShapes,
    const glm::mat4& model,
    int width,
    int height
)
    : GLShape(pShader, model), pShapes(pShapes)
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
void ShadowMap::setupFBO(GLuint &fbo, GLuint &tex, int width, int height)
{
    // Create a buffer for the data
    glGenFramebuffers(1, &fbo);

    // Create the depth texture
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, width, height, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

    float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

    // Attach texture to the FBO
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, tex, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

// Note: Ensure your ShadowMap.h defines depthFbos and depthTexs correctly
void ShadowMap::render(
    float t, 
    int width,
    int height,
    int ind,
    const glm::mat4 &lightView, 
    const glm::mat4 &lightProj,
    int sceneNumber)
{
    int count = 0;
    int sphereCount = 0;

    // 1). Setup shaders
    glm::mat4 lightSpaceMatrix = lightProj * lightView;

    // 2). Setup frame buffers
    glViewport(0, 0, width, height);
    glBindFramebuffer(GL_FRAMEBUFFER, depthFbos[ind]);
    glClear(GL_DEPTH_BUFFER_BIT);

    // 3). CONFIGURE CULLING AND BIAS    
    // Use Standard Back-Face Culling (Render Front Faces).
    // This ensures the shadow silhouette matches the visual object exactly.
    // glEnable(GL_CULL_FACE);
    // glCullFace(GL_BACK);
    // Enable Polygon Offset (Slope-Scale Bias) to prevent Shadow Acne.
    // This pushes the generated depth values slightly "away" from the light,
    // solving acne without "shrinking" the object like normal bias can.
    // glEnable(GL_POLYGON_OFFSET_FILL);
    // glPolygonOffset(1.1f, 4.0f); 

    // 4). Render
    for (auto& s : *pShapes)
    {
        if (dynamic_cast<Line*>(s.get())) {
            continue; 
        }

        if (dynamic_cast<Cuboid*>(s.get())) {
            count++;
        }

        GLShape* glShape = dynamic_cast<GLShape*>(s.get());
        if (glShape) {
            Shader* currentShader = glShape->getShader();
            currentShader->use();
            currentShader->setBool("calculatingShadowMap", true);
            currentShader->setMat4("view", lightView);
            currentShader->setMat4("projection", lightProj);

            if ((sceneNumber == 1 || sceneNumber == 3) && dynamic_cast<Sphere*>(s.get()))
            {
                if (sceneNumber == 3)
                    currentShader->setFloat("shadowGeometryScale", 1.02);
                currentShader->setBool("isShadowPass", true);
            }
            
            // Render
            s->render(t);

            if ((sceneNumber == 1 || sceneNumber == 3) && dynamic_cast<Sphere*>(s.get()))
            {
                if (sceneNumber == 3)
                    currentShader->setFloat("shadowGeometryScale", 1.02);
                currentShader->setBool("isShadowPass", false);
            }
        }
    }

    // 5). RESTORE STATE
    // glCullFace(GL_BACK);     // Restore standard culling
    // glDisable(GL_CULL_FACE); // Disable culling if your main loop expects it off
    // glDisable(GL_POLYGON_OFFSET_FILL);

    // 6). Restore Original Shaders
    int i = 0;
    for (auto& s : *pShapes)
    {
        if (dynamic_cast<Line*>(s.get())) {
            continue; 
        }

        GLShape* glShape = dynamic_cast<GLShape*>(s.get());
        if (glShape) {
            glShape->getShader()->use();
            glShape->getShader()->setBool("calculatingShadowMap", false);
        }
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

// NOT USED
void ShadowMap::render(float timeElapsedSinceLastFrame)
{
    // Placeholder
}