#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "app/App.h"
#include "shape/Line.h"
#include "shape/Mesh.h"
#include "shape/Sphere.h"
#include "shape/Cuboid.h"
#include "shape/Cone.h"
#include "shape/Tetrahedron.h"
#include "util/Shader.h"
#include <glm/gtx/string_cast.hpp>


App & App::getInstance()
{
    static App instance;
    return instance;
}


void App::run()
{
    while (!glfwWindowShouldClose(pWindow))
    {
        // Per-frame logic
        perFrameTimeLogic(pWindow);
        processKeyInput(pWindow);

        // Send render commands to OpenGL server
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        render();

        // Check and call events and swap the buffers
        glfwSwapBuffers(pWindow);
        glfwPollEvents();
    }
}


void App::cursorPosCallback(GLFWwindow * window, double xpos, double ypos)
{
    App & app = *reinterpret_cast<App *>(glfwGetWindowUserPointer(window));

    app.mousePos.x = xpos;
    app.mousePos.y = App::kWindowHeight - ypos;

    if (app.mousePressed)
    {
        // Note: Must calculate offset first, then update lastMouseLeftPressPos.
        glm::dvec2 offset = app.mousePos - app.lastMouseLeftPressPos;
        app.lastMouseLeftPressPos = app.mousePos;
        app.camera.processMouseMovement(offset.x, offset.y);
    }
}


void App::framebufferSizeCallback(GLFWwindow * window, int width, int height)
{
    glViewport(0, 0, width, height);
}


void App::keyCallback(GLFWwindow * window, int key, int scancode, int action, int mods)
{
    App & app = *reinterpret_cast<App *>(glfwGetWindowUserPointer(window));

    if (key == GLFW_KEY_1 && action == GLFW_RELEASE)
    {
        app.sceneNumber = 1;
        app.updateScene = true;
    }

    if (key == GLFW_KEY_2 && action == GLFW_RELEASE)
    {
        app.sceneNumber = 2;
        app.updateScene = true;
    }

    if (key == GLFW_KEY_3 && action == GLFW_RELEASE)
    {
        app.sceneNumber = 3;
        app.updateScene = true;
    }

    if (key == GLFW_KEY_4 && action == GLFW_RELEASE)
    {
        app.sceneNumber = 4;
        app.updateScene = true;
    }

    if (key == GLFW_KEY_T && action == GLFW_RELEASE)
    {
        app.updateScene = true;
        app.drawAxes = !app.drawAxes;
    }

    // if (key == GLFW_KEY_Z && action == GLFW_RELEASE)
    // {
    //     app.zBufferFlag = !app.zBufferFlag;
    //     app.normalBufferFlag = false;
    //     // app.shadowsFlag = false;
    //     app.celShadeFlag = false;
    // }

    // if (key == GLFW_KEY_N && action == GLFW_RELEASE)
    // {
    //     app.normalBufferFlag = !app.normalBufferFlag;
    //     app.zBufferFlag = false;
    //     // app.shadowsFlag = false;
    //     app.celShadeFlag = false;
    // }

    if (key == GLFW_KEY_C && action == GLFW_RELEASE)
    {
        app.celShadeFlag = !app.celShadeFlag;
        // app.shadowsFlag = false;
        app.normalBufferFlag = false;
        app.zBufferFlag = false;
    }
}


void App::mouseButtonCallback(GLFWwindow * window, int button, int action, int mods)
{
    App & app = *reinterpret_cast<App *>(glfwGetWindowUserPointer(window));

    if (button == GLFW_MOUSE_BUTTON_LEFT)
    {
        if (action == GLFW_PRESS)
        {
            app.mousePressed = true;
            app.lastMouseLeftClickPos = app.mousePos;
            app.lastMouseLeftPressPos = app.mousePos;
        }
        else if (action == GLFW_RELEASE)
        {
            app.mousePressed = false;
        }
    }
}


void App::scrollCallback(GLFWwindow * window, double xoffset, double yoffset)
{
    App & app = *reinterpret_cast<App *>(glfwGetWindowUserPointer(window));
    app.camera.processMouseScroll(yoffset);
}


void App::perFrameTimeLogic(GLFWwindow * window)
{
    App & app = *reinterpret_cast<App *>(glfwGetWindowUserPointer(window));

    double currentFrame = glfwGetTime();
    app.timeElapsedSinceLastFrame = currentFrame - app.lastFrameTimeStamp;
    app.lastFrameTimeStamp = currentFrame;
}


void App::processKeyInput(GLFWwindow * window)
{
    // Camera control
    App & app = *reinterpret_cast<App *>(glfwGetWindowUserPointer(window));

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        app.camera.processKeyboard(Camera::kLeft, app.timeElapsedSinceLastFrame);
    }

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    {
        app.camera.processKeyboard(Camera::kRight, app.timeElapsedSinceLastFrame);
    }

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    {
        app.camera.processKeyboard(Camera::kBackWard, app.timeElapsedSinceLastFrame);
    }

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    {
        app.camera.processKeyboard(Camera::kForward, app.timeElapsedSinceLastFrame);
    }

    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
    {
        app.camera.processKeyboard(Camera::kUp, app.timeElapsedSinceLastFrame);
    }

    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
    {
        app.camera.processKeyboard(Camera::kDown, app.timeElapsedSinceLastFrame);
    }
}


App::App() : Window(kWindowWidth, kWindowHeight, kWindowName, nullptr, nullptr)
{
    // GLFW boilerplate.
    glfwSetWindowUserPointer(pWindow, this);
    glfwSetCursorPosCallback(pWindow, cursorPosCallback);
    glfwSetFramebufferSizeCallback(pWindow, framebufferSizeCallback);
    glfwSetKeyCallback(pWindow, keyCallback);
    glfwSetMouseButtonCallback(pWindow, mouseButtonCallback);
    glfwSetScrollCallback(pWindow, scrollCallback);

    // Global OpenGL pipeline settings
    glViewport(0, 0, kWindowWidth, kWindowHeight);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glLineWidth(2.0f);
    glPointSize(1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    initializeShadersAndObjects();

    shadowMap = std::make_unique<ShadowMap>(
        shadowMapShader.get(),
        &shapes,
        glm::mat4(1.0f),
        kWindowWidth,
        kWindowHeight
    );
    shadowMap->depthFbos.resize(sceneLights.size(), 0);
    shadowMap->depthTexs.resize(sceneLights.size(), 0);
    for (size_t i = 0; i < sceneLights.size(); ++i) {
        shadowMap->setupFBO(shadowMap->depthFbos[i], 
                            shadowMap->depthTexs[i], 
                            ShadowMapWidth, 
                            ShadowMapHeight);
    }
    normalBuffer = std::make_unique<NormalBuffer>(
        normalBufferSphereCalculationShader.get(),
        &shapes,
        std::vector<float>{},
        glm::mat4(1.0f),
        kWindowWidth,
        kWindowHeight
    );
    outline = std::make_unique<Outline>(
        outlineShader.get(),
        glm::mat4(1.0f),
        kWindowWidth,
        kWindowHeight
    );
    composite = std::make_unique<Composite>(
        compositeShader.get(),
        glm::mat4(1.0f),
        kWindowWidth,
        kWindowHeight
    );

    // Attach a Renderbuffer for depth testing during the ambient pass
    glGenRenderbuffers(1, &rbo);
    glBindRenderbuffer(GL_RENDERBUFFER, rbo);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, kWindowWidth, kWindowHeight);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);

    // Setup ambient image buffers and textures
    glGenFramebuffers(1, &ambientFbo);
    glBindFramebuffer(GL_FRAMEBUFFER, ambientFbo);
    glGenTextures(1, &ambientTex);
    glBindTexture(GL_TEXTURE_2D, ambientTex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, kWindowWidth, kWindowHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, ambientTex, 0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // Setup shadow image buffers and textures
    glGenFramebuffers(1, &shadowsFbo);
    glBindFramebuffer(GL_FRAMEBUFFER, shadowsFbo);
    glGenTextures(1, &shadowsTex);
    glBindTexture(GL_TEXTURE_2D, shadowsTex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, kWindowWidth, kWindowHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, shadowsTex, 0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // Setup outline image buffers and textures
    glGenFramebuffers(1, &outlineFbo);
    glBindFramebuffer(GL_FRAMEBUFFER, outlineFbo);
    glGenTextures(1, &outlineTex);
    glBindTexture(GL_TEXTURE_2D, outlineTex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, kWindowWidth, kWindowHeight, 0, GL_RED, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, outlineTex, 0);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}


void App::initializeShadersAndObjects()
{
    // Line shader
    pLineShader = std::make_unique<Shader>("src/shader/line/line.vert.glsl", 
                                           "src/shader/line/line.frag.glsl");

    // Sphere shader
    pSphereShader = std::make_unique<Shader>("src/shader/sphere/sphere.vert.glsl",
                                             "src/shader/sphere/sphere.tesc.glsl",
                                             "src/shader/sphere/sphere.tese.glsl",
                                             "src/shader/phong.frag.glsl");

    // Cuboid shader
    pCuboidShader = std::make_unique<Shader>("src/shader/cuboid/cuboid.vert.glsl",
                                             "src/shader/phong.frag.glsl");

    // Cone shader
    pConeShader = std::make_unique<Shader>("src/shader/cone/cone.vert.glsl",
                                             "src/shader/cone/cone.tesc.glsl",
                                             "src/shader/cone/cone.tese.glsl",
                                             "src/shader/phong.frag.glsl");

    // Mesh shader
    pMeshShader = std::make_unique<Shader>("src/shader/mesh.vert.glsl",
                                           "src/shader/phong.frag.glsl");

    // Normal Buffer shader for a sphere
    normalBufferSphereCalculationShader = std::make_unique<Shader>("src/shader/sphere/sphere.vert.glsl",
                                            "src/shader/sphere/sphere.tesc.glsl",
                                            "src/shader/sphere/sphere.tese.glsl",
                                            "src/shader/normalbuffer/normalbuffer_calc.frag.glsl");

    // Normal Buffer display shader
    normalBufferDisplayShader = std::make_unique<Shader>("src/shader/normalbuffer/normalbuffer_display.vert.glsl",
                                            "src/shader/normalbuffer/normalbuffer_display.frag.glsl");

    // Outline shader
    outlineShader = std::make_unique<Shader>("src/shader/outline/outline.vert.glsl",
                                            "src/shader/outline/outline.frag.glsl");

    // Composite shader
    compositeShader = std::make_unique<Shader>("src/shader/composite/composite.vert.glsl",
                                            "src/shader/composite/composite.frag.glsl");
}


void App::render()
{
    if (updateScene)
        initializeShapes();

    bool test1 = false;
    shadowsFlag = true;
    
    auto t = static_cast<float>(timeElapsedSinceLastFrame);

    // Update shader uniforms.
    view = camera.getViewMatrix();
    // std::cout << "Camera position = " << glm::to_string(camera.position) << std::endl;

    // Determines draw distance
    projection = glm::perspective(
        glm::radians(camera.zoom),
        static_cast<GLfloat>(kWindowWidth) / static_cast<GLfloat>(kWindowHeight),
        0.01f,
        100.0f
    );

    // Setup axes line shader
    pLineShader->use();
    pLineShader->setMat4("view", view);
    pLineShader->setMat4("projection", projection);

    // Setup sphere shader uniforms
    pSphereShader->use();
    pSphereShader->setMat4("view", view);
    pSphereShader->setMat4("projection", projection);
    pSphereShader->setVec3("viewPos", camera.position);
    pSphereShader->setVec3("ambientLightColor", ambientLightColor); // Soft gray light
    pSphereShader->setBool("celShading", celShadeFlag);
    pSphereShader->setBool("calculatingNormals", false);
    pSphereShader->setBool("calculatingShadowMap", false);
    pSphereShader->setBool("orthoLight", false);

    // Setup Cuboid Shader Uniforms
    pCuboidShader->use();
    pCuboidShader->setMat4("view", view);
    pCuboidShader->setMat4("projection", projection);
    pCuboidShader->setVec3("viewPos", camera.position); // NOTE: Check your uniform name, should be "viewPos" for phong.frag
    pCuboidShader->setVec3("ambientLightColor", ambientLightColor);
    pCuboidShader->setBool("celShading", celShadeFlag);
    pCuboidShader->setBool("calculatingNormals", false);
    pCuboidShader->setBool("calculatingShadowMap", false);
    pCuboidShader->setBool("orthoLight", false);

    // Setup Cone Shader Uniforms
    pConeShader->use(); // Activate the cone shader
    pConeShader->setMat4("view", view);
    pConeShader->setMat4("projection", projection);
    pConeShader->setVec3("viewPos", camera.position); // NOTE: Check your uniform name, should be "viewPos" for phong.frag
    pConeShader->setVec3("ambientLightColor", ambientLightColor);
    pConeShader->setBool("celShading", celShadeFlag);
    pConeShader->setBool("calculatingNormals", false);
    pConeShader->setBool("calculatingShadowMap", false);
    pConeShader->setBool("orthoLight", false);

    // COMPONENT-1: Render the scene lit only by the ambient buffer
    renderAmbientScene();

    // Remove ambient light as it is no longer needed
    pSphereShader->use();
    pSphereShader->setVec3("ambientLightColor", glm::vec3(0.0f));
    pCuboidShader->use();
    pCuboidShader->setVec3("ambientLightColor", glm::vec3(0.0f));
    pConeShader->use();
    pConeShader->setVec3("ambientLightColor", glm::vec3(0.0f));

    // For rendering with ambient light only, remove the below light rendering
    // Toogle bool in App.h for a single light or multiple lights
    int lightCount = sceneLights.size();
    pSphereShader->setInt("lightCount", lightCount);

    // COMPONENT 2.1: Generate Shadow Maps (Depth Pass)
    std::vector<glm::mat4> lightSpaceMatrices;
    lightSpaceMatrices.resize(sceneLights.size());
    
    // Cull front faces for depth generation to fix "Peter Panning"
    // glEnable(GL_CULL_FACE);
    // glCullFace(GL_FRONT);
    // glEnable(GL_POLYGON_OFFSET_FILL);
    // glPolygonOffset(2.0f, 4.0f);

    float near_plane = 0.01f, far_plane = 100.0f;
    for(int i = 0; i < sceneLights.size(); i++)
    {
        glm::vec3 lightPos = sceneLights[i].position;
        // glm::mat4 lightProjection = glm::perspective(glm::radians(90.0f), 1.0f, near_plane, far_plane);
        glm::mat4 lightProjection = glm::ortho(-10.0f, 10.0f, -10.0f, 10.0f, near_plane, far_plane);
        glm::mat4 lightView = glm::lookAt(lightPos, glm::vec3(0.0f), glm::vec3(0.0, 1.0, 0.0));
        lightSpaceMatrices[i] = lightProjection * lightView;
        shadowMap->render(t, ShadowMapWidth, ShadowMapHeight, i, lightView, lightProjection, sceneNumber);
    }

    // Reset culling
    // glCullFace(GL_BACK);
    // glDisable(GL_CULL_FACE);
    // glDisable(GL_POLYGON_OFFSET_FILL);

    // COMPONENT 2.2: Render Scene (Lighting Pass)
    glViewport(0, 0, kWindowWidth, kWindowHeight);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Prepare Shader Uniforms
    Shader* mainShaders[] = { pSphereShader.get(), pCuboidShader.get(),  pConeShader.get()  };

    for (Shader* s : mainShaders)
    {
        s->use();
        s->setMat4("view", view);
        s->setMat4("projection", projection);
        s->setVec3("viewPos", camera.position);
        s->setInt("lightCount", sceneLights.size());
        s->setBool("renderShadows", shadowsFlag);

        for(int i = 0; i < sceneLights.size(); i++)
        {
            // Light Data
            std::string base = "lights[" + std::to_string(i) + "]";
            s->setVec3((base + ".position").c_str(), sceneLights[i].position);
            s->setVec3((base + ".color").c_str(), sceneLights[i].color);
            
            if (shadowsFlag)
            {
                // Shadow Data
                std::string matName = "lightSpaceMatrices[" + std::to_string(i) + "]";
                s->setMat4(matName.c_str(), lightSpaceMatrices[i]);

                // Bind Texture Unit
                // Light 0 uses Texture Unit 0
                glActiveTexture(GL_TEXTURE0 + i);
                glBindTexture(GL_TEXTURE_2D, shadowMap->depthTexs[i]); // Need to access the texture ID

                // Tell shader to look at Texture Unit 'i'
                std::string mapName = "shadowMaps[" + std::to_string(i) + "]";
                s->setInt(mapName.c_str(), i);
            }
        }
    }

    // COMPONENT-2: Render the scene lit only by all of the light sources only
    renderShadowsScene();

    // test1 is a debug flag that I added
    // Currently set to false, will be removed soon
    if (test1)
    {
        // Render
        renderShapes();   
    }
    else
    {
        // Generate a cel-shaded scene
        if (celShadeFlag)
        {
            // COMPONENT-3: RENDER OUTLINE OF THE WHOLE SCENE
            renderOutline();

            // FINAL RENDER
            compositeShader->use();
            composite->render(
                kWindowWidth,
                kWindowHeight,
                ambientTex,
                shadowsTex,
                outlineTex
            );
        }
        // Render the scene without cel-shading
        else
        {
            // 1. Bind the default framebuffer (the screen)
            glBindFramebuffer(GL_FRAMEBUFFER, 0);
            glViewport(0, 0, kWindowWidth, kWindowHeight);
            // Clear again to ensure proper depth testing with the screen's depth buffer
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); 

            // 2. Set the shaders for full rendering (Ambient + Lights + Shadows)
            Shader* mainShaders[] = { pSphereShader.get(), pCuboidShader.get(), pConeShader.get() };
            for (Shader* s : mainShaders)
            {
                s->use();
                // Re-apply full ambient lighting (which was temporarily disabled for shadowsFbo pass)
                s->setVec3("ambientLightColor", ambientLightColor);
                s->setInt("lightCount", sceneLights.size());
                s->setBool("renderShadows", shadowsFlag);
            }

            // 3. Render the geometry directly to the screen
            renderShapes();
        }
    }
}

void App::initializeShapes()
{
    switch(sceneNumber)
    {
        case 1:{
            Scenes::buildScene1(shapes, sceneLights, camera, drawAxes,
                                pLineShader.get(), pSphereShader.get(), pCuboidShader.get());
            break;
        }
        case 2:{
            Scenes::buildScene2(shapes, sceneLights, camera, drawAxes,
                                pLineShader.get(), pSphereShader.get(), pCuboidShader.get());
            break;
        }
        case 3:{
            Scenes::buildScene3(shapes, sceneLights, camera, drawAxes,
                                pLineShader.get(), pSphereShader.get(), pCuboidShader.get());
            break;
        }
        case 4:{
            Scenes::buildScene4(shapes, sceneLights, camera, drawAxes,
                                pLineShader.get(), pSphereShader.get(), pCuboidShader.get(), pConeShader.get());
            break;
        }
    }

    updateScene = false;
}

void App::renderShapes(bool renderAxes)
{
    // Render
    for (auto & s : shapes)
    {
        // if (dynamic_cast<Line*>(s.get()) && !renderAxes) {
        //     continue; 
        // }

        s->render(timeElapsedSinceLastFrame);
    }
}

void App::renderAmbientScene()                      
{
    // RENDER THE SCENE FOR ONLY AMBIENT LIT SCENE
    glBindFramebuffer(GL_FRAMEBUFFER, ambientFbo);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);
    glViewport(0, 0, kWindowWidth, kWindowHeight); // Use kWindowWidth/kWindowHeight from App.h
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); 

    // Set all lights to 0
    pSphereShader->use();
    pSphereShader->setInt("lightCount", 0); 
    pCuboidShader->use();
    pCuboidShader->setInt("lightCount", 0);
    pConeShader->use();
    pConeShader->setInt("lightCount", 0);
    renderShapes();

    // Unbind FBO
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void App::renderShadowsScene()
{
    // RENDER THE SCENE FOR SHADOWS
    glBindFramebuffer(GL_FRAMEBUFFER, shadowsFbo);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);
    glViewport(0, 0, kWindowWidth, kWindowHeight);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    renderShapes(false);

    // Unbind FBO
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void App::renderOutline()
{
    pSphereShader->setVec3("lightColor", glm::vec3(0.0f, 0.0f, 0.0f));

    // Populate the buffers for calculating the outlines
    normalBufferSphereCalculationShader->use();
    normalBufferSphereCalculationShader->setMat4("view", view);
    normalBufferSphereCalculationShader->setMat4("projection", projection);
    normalBufferSphereCalculationShader->setMat4("model", glm::mat4(1.0f));
    normalBuffer->render(
        timeElapsedSinceLastFrame, 
        kWindowWidth, 
        kWindowHeight, 
        view, 
        projection, 
        dynamic_cast<Shader*>(normalBufferSphereCalculationShader.get()), 
        dynamic_cast<Shader*>(normalBufferDisplayShader.get()));

    // 2. Make sure the screen is clear before drawing the final outline
    glBindFramebuffer(GL_FRAMEBUFFER, outlineFbo); // Ensure we're drawing to the screen
    glViewport(0, 0, kWindowWidth, kWindowHeight);
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // IMPORTANT: Clear to WHITE (1.0)
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // 3). Use the calculations in the normal buffer to generate the outline of the scene
    outline->render(
        kWindowWidth,
        kWindowHeight,
        normalBuffer->tex1,
        normalBuffer->tex2,
        normalBuffer->depthTex
    );

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f); // Reset the clear color
    pSphereShader->setVec3("lightColor", lightColor);
}