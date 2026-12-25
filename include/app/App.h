#ifndef APP_H
#define APP_H

#include <memory>

#include <glm/glm.hpp>

#include "app/Window.h"
#include "shape/ZBuffer.h"
#include "shape/NormalBuffer.h"
#include "shape/ShadowMap.h"
#include "shape/Outline.h"
#include "shape/Composite.h"
#include "shape/SceneBuilder.h"
#include "util/Camera.h"

class Shader;
class Renderable;


class App : private Window
{
public:
    static App & getInstance();

    void run();

    std::unique_ptr<Shader> shadowMapShader;
    std::unique_ptr<Shader> pSphereShadowShader;

private:
    static void cursorPosCallback(GLFWwindow *, double, double);
    static void framebufferSizeCallback(GLFWwindow *, int, int);
    static void keyCallback(GLFWwindow *, int, int, int, int);
    static void mouseButtonCallback(GLFWwindow *, int, int, int);
    static void scrollCallback(GLFWwindow *, double, double);

    static void perFrameTimeLogic(GLFWwindow *);
    static void processKeyInput(GLFWwindow *);

    // from CMakeLists.txt, compile definition
    static constexpr char kWindowName[] {WINDOW_NAME};
    static constexpr int kWindowWidth {1000};
    static constexpr int kWindowHeight {1000};
    static constexpr int ShadowMapWidth {2000};
    static constexpr int ShadowMapHeight {2000};

private:
    App();

    void initializeShadersAndObjects();

    void render();

    void renderNormal();

    void initializeShapes();

    void renderShapes(bool renderAxes=true);

    void renderAmbientScene();
    void renderShadowsScene();
    void renderOutline();

    // Shaders.
    std::unique_ptr<Shader> pLineShader;
    std::unique_ptr<Shader> pMeshShader;
    std::unique_ptr<Shader> pSphereShader;
    std::unique_ptr<Shader> pCuboidShader;
    std::unique_ptr<Shader> pConeShader;
    std::unique_ptr<Shader> zBufferShader;
    std::unique_ptr<Shader> normalBufferDebugShader;
    std::unique_ptr<Shader> normalBufferSphereCalculationShader;
    std::unique_ptr<Shader> normalBufferDisplayShader;
    std::unique_ptr<Shader> outlineShader;
    std::unique_ptr<Shader> compositeShader;

    // Determine if axes should be drawn or not
    bool drawAxes = false;

    // Objects to render.
    std::vector<std::unique_ptr<Renderable>> shapes;

    // Viewing
    Camera camera {{0.0f, 0.0f, 10.0f}};
    glm::vec3 initialCameraPos {0.0f, 0.0f, 10.0f};
    glm::vec3 debugCameraPos {11.8f, 2.9f, 14.0f};
    glm::vec3 debugCameraPos2 {5.0f, 5.0f, 5.0f};
    // Camera camera {{10.0f, 10.0f, 10.0f}};

    glm::mat4 view = glm::mat4(1.0f);
    glm::mat4 projection = glm::mat4(1.0f);

    glm::vec3 ambientLightColor {0.5f, 0.5f, 0.5f};
    std::vector<LightData> sceneLights = {
        // {{2.5f, 5.0f, 5.0f}, {1.0f, 1.0f, 1.0f}}, // Light 0
        // {{5.0f, 5.0f, 5.0f}, {1.0f, 1.0f, 1.0f}} // Light 1, Bug with ambient light on big cuboid
        {{-5.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}} // Light 2
    };

    glm::vec3 lightPos {10.0f, 10.0f, 10.0f};
    glm::vec3 lightColor {1.0f, 1.0f, 1.0f};

    // Number of the scene that has to be loaded
    int sceneNumber = 1;

    // Indicate if a scene has to be updated
    bool updateScene = true;

    // Frontend GUI
    double timeElapsedSinceLastFrame {0.0};
    double lastFrameTimeStamp {0.0};

    bool mousePressed {false};
    glm::dvec2 mousePos {0.0, 0.0};

    // Used for camera movement from mouse dragging.
    // Note lastMouseLeftClickPos is different from lastMouseLeftPressPos.
    // If you press left button (and hold it there) and move the mouse,
    // lastMouseLeftPressPos gets updated to the current mouse position
    // (while lastMouseLeftClickPos, if there is one, remains the original value).
    glm::dvec2 lastMouseLeftClickPos {0.0, 0.0};
    glm::dvec2 lastMouseLeftPressPos {0.0, 0.0};

    // Z-Buffer object
    std::unique_ptr<ZBuffer> zBuffer;

    // Flag for rendering Z-buffer or not
    bool zBufferFlag = false;

    // Normal-Buffer object
    std::unique_ptr<NormalBuffer> normalBuffer;

    // Flag for rendering normal-buffer or not
    bool normalBufferFlag = false;

    // Outline object
    std::unique_ptr<Outline> outline;

    // Flag for rendering shadows
    bool shadowsFlag = false;

    // Shadow Map object
    std::unique_ptr<ShadowMap> shadowMap;

    // Flag for rendering cel-shaded scene
    bool celShadeFlag = false;

    // Object that will create the final composite image
    std::unique_ptr<Composite> composite;

    // Buffers for creating final image
    GLuint rbo;
    GLuint ambientFbo, ambientTex;
    GLuint shadowsFbo, shadowsTex;
    GLuint outlineFbo, outlineTex;
};


#endif  // APP_H
