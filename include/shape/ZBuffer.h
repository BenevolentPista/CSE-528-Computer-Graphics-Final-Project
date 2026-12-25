#ifndef ZBUFFER_H
#define ZBUFFER_H

#include <glm/glm.hpp>

#include "shape/GLShape.h"


class Shader;

class ZBuffer : public Renderable, public GLShape
{
public:
    ZBuffer(
        Shader * pShader,
        const std::vector<float> & depthBuffer,
        const glm::mat4 & model
    );

    ~ZBuffer() noexcept override = default;

    void render(float timeElapsedSinceLastFrame) override;

    void render(float timeElapsedSinceLastFrame, int width, int height);

    void populateDepthBuffer(int width, int height);

    std::vector<float> depthBuffer;

private:
    static constexpr float kNull {0.0f};
};


#endif  // ZBUFFER_H