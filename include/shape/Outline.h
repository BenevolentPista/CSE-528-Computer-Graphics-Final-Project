#ifndef OUTLINE_H
#define OUTLINE_H

#include <glm/glm.hpp>
#include <memory>

#include "shape/GLShape.h"
#include "shape/Renderable.h"

class Shader;

class Outline : public Renderable, public GLShape
{
public:
    Outline(
        Shader * pShader,
        const glm::mat4 & model,
        int width,
        int height
    );

    ~Outline() noexcept override = default;

    // Renders the final image to the screen
    void render(
        int width,
        int height,
        GLuint texPass1, 
        GLuint texPass2, 
        GLuint depthTexture
    );

    void render(float timeElapsedSinceLastFrame) override;

private:
    // All the buffers for rendering the outlines
    GLuint normalTex = 0, colorTex = 0, depthTex = 0;
};


#endif  // OUTLINE_H