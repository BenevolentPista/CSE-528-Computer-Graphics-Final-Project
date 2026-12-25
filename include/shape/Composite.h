#ifndef COMPOSITE_H
#define COMPOSITE_H

#include <glm/glm.hpp>
#include <memory>

#include "shape/GLShape.h"
#include "shape/Renderable.h"

class Shader;

class Composite : public Renderable, public GLShape
{
public:
    Composite(
        Shader * pShader,
        const glm::mat4 & model,
        int width,
        int height
    );

    ~Composite() noexcept override = default;

    // Renders the final image to the screen
    void render(
        int width,
        int height,
        GLuint ambient, 
        GLuint shadows, 
        GLuint outline
    );

    void render(float timeElapsedSinceLastFrame) override;

private:
};


#endif  // COMPOSITE_H