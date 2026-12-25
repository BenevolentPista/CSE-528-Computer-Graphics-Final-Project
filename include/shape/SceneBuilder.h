#include <vector>
#include <memory>
#include "shape/Renderable.h"
#include "util/Camera.h"
#include "util/Shader.h"
#include <glm/glm.hpp>

struct LightData {
    glm::vec3 position;
    glm::vec3 color;
};

namespace Scenes {
    void buildScene1(std::vector<std::unique_ptr<Renderable>>& shapes,
                     std::vector<LightData>& lights,
                     Camera& camera,
                     bool drawAxes,
                     Shader* lineShader,
                     Shader* sphereShader,
                     Shader* cuboidShader);

    void buildScene2(std::vector<std::unique_ptr<Renderable>>& shapes,
                     std::vector<LightData>& lights,
                     Camera& camera,
                     bool drawAxes,
                     Shader* lineShader,
                     Shader* sphereShader,
                     Shader* cuboidShader);

    void buildScene3(std::vector<std::unique_ptr<Renderable>>& shapes,
                     std::vector<LightData>& lights,
                     Camera& camera,
                     bool drawAxes,
                     Shader* lineShader,
                     Shader* sphereShader,
                     Shader* cuboidShader);

    void buildScene4(std::vector<std::unique_ptr<Renderable>>& shapes,
                    std::vector<LightData>& lights,
                    Camera& camera,
                    bool drawAxes,
                    Shader* lineShader,
                    Shader* sphereShader,
                    Shader* cuboidShader,
                    Shader* coneShader);
}

glm::mat4 createConeModelMatrix(glm::vec3 startPoint, glm::vec3 endPoint);