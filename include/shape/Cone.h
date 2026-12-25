#ifndef CONE_H
#define CONE_H

#include <glm/glm.hpp>
#include "shape/GLShape.h" // Assuming GLShape is your base class
class Shader;

class Cone : public Renderable, public GLShape
{
public:
    Cone(
        Shader *pShader,
        float baseRadius,
        float height,
        const glm::vec3 &color,
        const glm::mat4 &model
    );

    ~Cone() noexcept override = default;

    void render(float timeElapsedSinceLastFrame) override;

private:
    static constexpr float kNull {0.0f};

private:
    float baseRadius {1.0f};
    float height {1.0f};
    glm::vec3 color {1.0f, 0.5f, 0.31f};
};

#endif // CONE_H