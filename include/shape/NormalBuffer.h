#ifndef NORMALBUFFER_H
#define NORMALBUFFER_H

#include <glm/glm.hpp>
#include <memory>

#include "shape/GLShape.h"
#include "shape/Renderable.h"

class Shader;

class NormalBuffer : public Renderable, public GLShape
{
public:
    NormalBuffer(
        Shader * pShader,
        std::vector<std::unique_ptr<Renderable>>* pShapes,
        const std::vector<float> & normalBuffer,
        const glm::mat4 & model,
        int width,
        int height
    );

    ~NormalBuffer() noexcept override = default;

    void setupFBO(GLuint& fbo, GLuint& tex, int width, int height);

    void render(float timeElapsedSinceLastFrame) override;
    
    void render(
        float timeElapsedSinceLastFrame, 
        int width,
        int height, 
        glm::mat4 &view, 
        const glm::mat4 &projection,
        Shader* normalBufferCalculationShader,
        Shader* normalBufferDisplayShader
    );

    void renderPass1(int width, int height, const glm::mat4 &view, const glm::mat4 &projection);

    void renderPass2(int width, int height, const glm::mat4 &view, const glm::mat4 &projection);

    void renderScene(const glm::mat4 &view, const glm::mat4 &projection, glm::vec3 r, glm::vec3 g, glm::vec3 b);

    std::vector<float> normalBuffer;

    // Buffers for the data and texture for the different passes
    GLuint fbo1 = 0, tex1 = 0;
    GLuint fbo2 = 0, tex2 = 0;

    // Depth buffer
    GLuint depthTex = 0;

private:
    std::vector<std::unique_ptr<Renderable>>* pShapes;
    std::vector<float> I1;
    std::vector<float> I2;
};


#endif  // NORMALBUFFER_H