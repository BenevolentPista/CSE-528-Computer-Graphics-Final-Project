#ifndef CUBOID_H
#define CUBOID_H

#include <glm/glm.hpp>

#include "shape/GLShape.h"


class Shader;


class Cuboid : public Renderable, public GLShape
{
public:
    Cuboid(
            Shader * pShader,
            const glm::vec3 & center,
            float length,
            float breadth,
            float height,
            const glm::vec3 & color,
            const glm::mat4 & model
    );

    ~Cuboid() noexcept override = default;

    void render(float timeElapsedSinceLastFrame) override;

private:
    static constexpr float kNull {0.0f};

private:
    glm::vec3 center {0.0f, 0.0f, 0.0f};
    float length {1.0f};
    float breadth {1.0f};
    float height {1.0f};
    glm::vec3 color {1.0f, 0.5f, 0.31f};
};


#endif  // CUBOID_H
