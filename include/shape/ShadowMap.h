#ifndef SHADOWMAP_H
#define SHADOWMAP_H

#include <glm/glm.hpp>
#include <memory>

#include "shape/GLShape.h"
#include "shape/Renderable.h"

class Shader;

class ShadowMap : public Renderable, public GLShape
{
public:
    ShadowMap(
        Shader * pShader,
        std::vector<std::unique_ptr<Renderable>>* pShapes,
        const glm::mat4 & model,
        int width,
        int height
    );

    ~ShadowMap() noexcept override = default;

    void setupFBO(GLuint &fbo, GLuint &tex, int width, int height);
    
    void setupFBO(int width, int height);

    void render(float timeElapsedSinceLastFrame) override;
    
    void render(
        float t, 
        int width,
        int height,
        int ind,
        const glm::mat4 &lightView, 
        const glm::mat4 &lightProj,
        int sceneNumber
    );

    void render(
        float t, 
        int width,
        int height, 
        const glm::mat4 &lightView, 
        const glm::mat4 &lightProj
    );

    // Depth buffer
    GLuint depthFbo = 0, depthTex = 0;
    std::vector<GLuint> depthFbos, depthTexs;

private:
    std::vector<std::unique_ptr<Renderable>>* pShapes;
};


#endif  // SHADOWMAP_H