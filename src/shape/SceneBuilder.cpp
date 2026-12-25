#include "shape/SceneBuilder.h"
#include "shape/Line.h"
#include "shape/Sphere.h"
#include "shape/Cuboid.h"
#include "shape/Cone.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/vector_angle.hpp> // Needed for glm::angle and glm::cross

void Scenes::buildScene1(
        std::vector<std::unique_ptr<Renderable>>& shapes,
        std::vector<LightData>& lights,
        Camera& camera,
        bool drawAxes,
        Shader* lineShader,
        Shader* sphereShader,
        Shader* cuboidShader)
{
    shapes.clear();

    if (drawAxes)
    {
        shapes.emplace_back(std::make_unique<Line>(
                lineShader,
                std::vector<Line::Vertex>{
                {{0,0,0},{1,0,0}}, {{3,0,0},{1,0,0}},
                {{0,0,0},{0,1,0}}, {{0,3,0},{0,1,0}},
                {{0,0,0},{0,0,1}}, {{0,0,3},{0,0,1}}
                },
                glm::mat4(1.0f)
        ));
    }

    // Sphere 1 (Closer to light): Light Olive
    shapes.emplace_back(std::make_unique<Sphere>(
        sphereShader,
        glm::vec3(0,0,0),
        1.0f,
        glm::vec3(0.6f, 0.8f, 0.4f), // Light Olive (R: 0.6, G: 0.8, B: 0.4)
        glm::mat4(1.0f)
    ));

    // Sphere 2 (Behind): Dark Shade of Blue
    shapes.emplace_back(std::make_unique<Sphere>(
        sphereShader,
        glm::vec3(5,0,0),
        1.0f,
        glm::vec3(0.1f, 0.1f, 0.4f), // Dark Blue (R: 0.1, G: 0.1, B: 0.4)
        glm::mat4(1.0f)
    ));

    lights.clear();
    lights.push_back({{-5,0,1}, {1,1,1}});
}

void Scenes::buildScene2(
        std::vector<std::unique_ptr<Renderable>>& shapes,
        std::vector<LightData>& lights,
        Camera& camera,
        bool drawAxes,
        Shader* lineShader,
        Shader* sphereShader,
        Shader* cuboidShader) 
{
    shapes.clear();
    if (drawAxes)
    {
        shapes.emplace_back(std::make_unique<Line>(
                lineShader,
                std::vector<Line::Vertex>{
                {{0,0,0},{1,0,0}}, {{3,0,0},{1,0,0}},
                {{0,0,0},{0,1,0}}, {{0,3,0},{0,1,0}},
                {{0,0,0},{0,0,1}}, {{0,0,3},{0,0,1}}
                },
                glm::mat4(1.0f)
        ));
    }

    shapes.emplace_back(
        std::make_unique<Sphere>(
                sphereShader,
                glm::vec3(0.0f, 0.0f, 0.0f),
                1.0f,
                glm::vec3(1.0f, 0.5f, 0.31f),
                glm::mat4(1.0f)
        )
    );
    shapes.emplace_back(
        std::make_unique<Sphere>(
                sphereShader,
                glm::vec3(5.0f, 0.0f, 0.0f),
                1.0f,
                glm::vec3(0.5f, 0.2f, 0.4f),
                glm::mat4(1.0f)
        )
    );
    shapes.emplace_back(
        std::make_unique<Cuboid>(
                cuboidShader,
                glm::vec3(1.5f, -1.5f, -1.0f),
                10.0f,
                0.25f,
                10.0f,
                glm::vec3(0.0f, 1.0f, 1.0f),
                glm::mat4(1.0f)
        )
    );
    glm::mat4 modelMatrix = glm::mat4(1.0f);
    modelMatrix = glm::rotate(modelMatrix, glm::radians(30.0f), glm::vec3(1.0f, 1.0f, 0.0f));
    shapes.emplace_back(
        std::make_unique<Cuboid>(
                cuboidShader,
                glm::vec3(2.5f, 0.0f, 1.0f),
                1.0f,
                1.0f,
                1.0f,
                glm::vec3(0.0f, 0.0f, 1.0f),
                modelMatrix
        )
    );
    // Tiny sphere
    shapes.emplace_back(
        std::make_unique<Sphere>(
                sphereShader,
                glm::vec3(3.0f, 0.75f, 0.3f),
                0.3f,
                glm::vec3(1.0f, 1.0f, 0.0f),
                glm::mat4(1.0f)
        )
    );

    // camera.position = {2.5f, 0.0f, 11.0f};
    lights.clear();
    lights.push_back({{5.0f, 5.0f, 5.0f}, {1.0f, 1.0f, 1.0f}});
}

void Scenes::buildScene3(
        std::vector<std::unique_ptr<Renderable>>& shapes,
        std::vector<LightData>& lights,
        Camera& camera,
        bool drawAxes,
        Shader* lineShader,
        Shader* sphereShader,
        Shader* cuboidShader) 
{
    shapes.clear();
    if (drawAxes)
    {
        shapes.emplace_back(std::make_unique<Line>(
                lineShader,
                std::vector<Line::Vertex>{
                {{0,0,0},{1,0,0}}, {{3,0,0},{1,0,0}},
                {{0,0,0},{0,1,0}}, {{0,3,0},{0,1,0}},
                {{0,0,0},{0,0,1}}, {{0,0,3},{0,0,1}}
                },
                glm::mat4(1.0f)
        ));
    }
    // Sphere on the left (at origin)
    shapes.emplace_back(
        std::make_unique<Sphere>(
                sphereShader,
                glm::vec3(0.0f, 0.0f, 0.0f),
                1.0f,
                glm::vec3(0.0f, 1.0f, 0.31f), // User's green color (kept)
                glm::mat4(1.0f)
        )
    );
    // Sphere on the right (at X=5) is now CRIMSON RED
    shapes.emplace_back(
        std::make_unique<Sphere>(
                sphereShader,
                glm::vec3(5.0f, 0.0f, 0.0f),
                1.0f,
                glm::vec3(0.8f, 0.1f, 0.1f), // Crimson Red (R: 0.8, G: 0.1, B: 0.1)
                glm::mat4(1.0f)
        )
    );
    glm::mat4 modelMatrix = glm::mat4(1.0f);
    // The small cube is now GOLD
    shapes.emplace_back(
        std::make_unique<Cuboid>(
                cuboidShader,
                glm::vec3(2.5f, 0.0f, 0.5f),
                1.0f,
                1.0f,
                1.0f,
                glm::vec3(1.0f, 0.84f, 0.0f), // Gold/Yellow
                modelMatrix
        )
    );
    // The big cuboid (the floor/plane) is now PINK
    shapes.emplace_back(
            std::make_unique<Cuboid>(
                    cuboidShader,
                    glm::vec3(0.0f, -1.0f, 0.0f),
                    10.0f,
                    2.0f,
                    1.0f,
                    glm::vec3(1.0f, 0.41f, 0.71f), // Pink
                    glm::mat4(1.0f)
            )
    );

    lights.clear();
    lights.push_back({{5.0f, 5.0f, 5.0f}, {1.0f, 1.0f, 1.0f}});
}

void Scenes::buildScene4(
        std::vector<std::unique_ptr<Renderable>>& shapes,
        std::vector<LightData>& lights,
        Camera& camera,
        bool drawAxes,
        Shader* lineShader,
        Shader* sphereShader,
        Shader* cuboidShader,
        Shader* coneShader) 
{
    shapes.clear();

    if (drawAxes)
    {
        shapes.emplace_back(std::make_unique<Line>(
                lineShader,
                std::vector<Line::Vertex>{
                {{0,0,0},{1,0,0}}, {{3,0,0},{1,0,0}},
                {{0,0,0},{0,1,0}}, {{0,3,0},{0,1,0}},
                {{0,0,0},{0,0,1}}, {{0,0,3},{0,0,1}}
                },
                glm::mat4(1.0f)
        ));
    }

    // --- Configuration ---
    // Objects are closely spaced along the diagonal (0.8, 0.8, 0) step
    glm::vec3 step = glm::vec3(0.8f, 0.8f, 0.0f); 
    glm::vec3 currentPos = glm::vec3(0.0f, 0.0f, 0.0f);

    // -------------------------------------------------
    // 1. ORANGE CONE
    // -------------------------------------------------
    // Direction: strictly +Y
    glm::vec3 coneStart1 = currentPos;
    glm::vec3 coneEnd1   = currentPos + glm::vec3(-1.5f, -1.5f, 0.0f); 
    
    glm::mat4 coneModel1 = createConeModelMatrix(coneStart1, coneEnd1);
    float coneHeight1 = glm::distance(coneStart1, coneEnd1);
    
    shapes.emplace_back(std::make_unique<Cone>(
            coneShader,
            0.4f,           
            coneHeight1,    
            glm::vec3(1.0f, 0.0f, 0.0f), // Red/Orange
            coneModel1
    ));

    currentPos += step;

    // -------------------------------------------------
    // 2. CUBE 1 (DARK GREEN)
    // -------------------------------------------------
    glm::mat4 cubeModel1 = glm::mat4(1.0f);
    cubeModel1 = glm::translate(cubeModel1, currentPos);
    cubeModel1 = glm::rotate(cubeModel1, glm::radians(45.0f), glm::vec3(0,0,1)); 

    shapes.emplace_back(std::make_unique<Cuboid>(
            cuboidShader,
            glm::vec3(0), 
            0.8f, 0.8f, 0.8f,
            glm::vec3(0.0f, 0.4f, 0.0f), // DARK GREEN
            cubeModel1
    ));

    currentPos += step;

    // -------------------------------------------------
    // 3. SPHERE (HOT PINK)
    // -------------------------------------------------
    shapes.emplace_back(std::make_unique<Sphere>(
            sphereShader,
            currentPos,    
            0.5f,          
            glm::vec3(1.0f, 0.4f, 0.8f), // HOT PINK
            glm::mat4(1.0f)
    ));

    currentPos += step;

    // -------------------------------------------------
    // 4. CUBE 2 (DARK BLUE)
    // -------------------------------------------------
    glm::mat4 cubeModel2 = glm::mat4(1.0f);
    cubeModel2 = glm::translate(cubeModel2, currentPos);
    cubeModel2 = glm::rotate(cubeModel2, glm::radians(45.0f), glm::vec3(0,0,1));

    shapes.emplace_back(std::make_unique<Cuboid>(
            cuboidShader,
            glm::vec3(0), 
            0.8f, 0.8f, 0.8f,
            glm::vec3(0.1f, 0.1f, 0.5f), // DARK BLUE
            cubeModel2
    ));

    currentPos += step;

    // -------------------------------------------------
    // 5. YELLOW CONE
    // -------------------------------------------------
    glm::vec3 coneStart2 = currentPos;
    glm::vec3 coneEnd2   = currentPos + glm::vec3(1.5f, 1.5f, 0.0f);
    
    glm::mat4 coneModel2 = createConeModelMatrix(coneStart2, coneEnd2);
    float coneHeight2 = glm::distance(coneStart2, coneEnd2);

    shapes.emplace_back(std::make_unique<Cone>(
            coneShader,
            0.4f,
            coneHeight2,
            glm::vec3(1.0f, 1.0f, 0.0f), // Yellow
            coneModel2
    ));

    lights.clear();
    lights.push_back({{5.0f, 3.0f, 5.0f}, {1.0f, 1.0f, 1.0f}});
}

glm::mat4 createConeModelMatrix(glm::vec3 startPoint, glm::vec3 endPoint)
{
    // 1. Calculate the Direction and Height
    glm::vec3 direction = endPoint - startPoint;
    float height = glm::length(direction);
    direction = glm::normalize(direction);

    // 2. Define the Default "Up" vector (How the cone is built in the shader)
    glm::vec3 defaultUp(0.0f, 0.0f, 1.0f);

    // 3. Calculate Rotation Axis and Angle to align Up with Direction
    // Use cross product to find the axis of rotation
    glm::vec3 rotationAxis = glm::cross(defaultUp, direction);
    
    // Calculate the angle between the two vectors
    // Note: If vectors are parallel, angle is 0, axis is (0,0,0). Handle this case:
    float rotationAngle = 0.0f;
    if (glm::length(rotationAxis) > 0.001f) {
        rotationAngle = acos(glm::dot(defaultUp, direction));
    } else if (glm::dot(defaultUp, direction) < 0.0f) {
        // Special case: pointing exactly opposite (0, 0, -1)
        rotationAxis = glm::vec3(1.0f, 0.0f, 0.0f);
        rotationAngle = glm::radians(180.0f);
    }

    // 4. Build the Matrix
    glm::mat4 model = glm::mat4(1.0f);
    
    // A. Translate to the Base position
    model = glm::translate(model, startPoint);
    
    // B. Rotate to face the direction
    if (glm::length(rotationAxis) > 0.001f) {
         model = glm::rotate(model, rotationAngle, normalize(rotationAxis));
    }

    // Note: We do NOT scale the height here because your Cone class 
    // accepts 'height' as a separate uniform parameter.
    
    return model;
}