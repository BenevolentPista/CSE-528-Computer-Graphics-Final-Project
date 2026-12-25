#include "shape/ZBuffer.h"
#include "util/Shader.h"

ZBuffer::ZBuffer(
        Shader * pShader,
        const std::vector<float> & depthBuffer,
        const glm::mat4 & model
)
        : GLShape(pShader, model), depthBuffer(depthBuffer)
{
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

    glEnableVertexAttribArray(0);  // Enable attribute location 0 (positions)
    glVertexAttribPointer(
        0,                        // attribute index in shader (location = 0)
        2,                        // number of components (x, y)
        GL_FLOAT,                 // type
        GL_FALSE,                 // don't normalize
        4 * sizeof(float),        // stride (each vertex has 4 floats: x y u v)
        (void*)0                  // offset in bytes (position starts at beginning)
    );

    glEnableVertexAttribArray(1);  // Enable attribute for texture coordinates
    glVertexAttribPointer(
        1,                        // attribute index in shader (location = 1)
        2,                        // number of components (u, v)
        GL_FLOAT,
        GL_FALSE,
        4 * sizeof(float),        // same stride as above
        (void*)(2 * sizeof(float))// texture coords start after the first 2 floats
    );

    glBindVertexArray(0);
}

void ZBuffer::populateDepthBuffer(int width, int height)
{
    depthBuffer.resize(width * height);
    glReadPixels(0, 0, width, height, GL_DEPTH_COMPONENT, GL_FLOAT, depthBuffer.data());
}

void ZBuffer::render(float timeElapsedSinceLastFrame, int width, int height)
{
    // Activate shader
    pShader->use();
    pShader->setMat4("model", model);

    // Create depth texture if not already done
    static GLuint depthTex = 0;

    if (depthTex == 0)
    {
        glGenTextures(1, &depthTex);
        glBindTexture(GL_TEXTURE_2D, depthTex);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }

    // Upload the depth buffer data (assuming you know its width/height)
    glBindTexture(GL_TEXTURE_2D, depthTex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_R32F, width, height, 0, GL_RED, GL_FLOAT, depthBuffer.data());

    // Bind texture to unit 0
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, depthTex);
    pShader->setInt("depthMap", 0);

    // Render full-screen quad
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glBindVertexArray(0);
}


// NOT BEING USED
void ZBuffer::render(float timeElapsedSinceLastFrame)
{
    // Activate shader
    pShader->use();
    pShader->setMat4("model", model);

    // Create depth texture if not already done
    static GLuint depthTex = 0;
}