#include "Engine.h"
#include "Drawable.h"
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

Engine::Engine(int winWidth, int winHeight, const std::string& winTitle, bool isFullscreen)
    : window(nullptr),
    width(winWidth),
    height(winHeight),
    windowedWidth(winWidth),
    windowedHeight(winHeight),
    windowedPosX(100),
    windowedPosY(100),
    title(winTitle),
    fullscreen(isFullscreen),
    targetFPS(60.0),
    deltaTime(0.0),
    lastFrameTime(0.0),
    enableKeyboard(true),
    enableMouse(true),
    enableDepthBuffer(true),
    enableDoubleBuffering(true),
    enableVSync(false),
    mouseX(0.0),
    mouseY(0.0),
    mouseDeltaX(0.0),
    mouseDeltaY(0.0),
    firstMouseMove(true),
    clearColor(0.15f, 0.45f, 0.50f, 1.0f),
    currentProjection(ProjectionType::Perspective),
    projectionMatrix(1.0f),
    camera(glm::vec3(0.0f, 1.5f, 8.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f)),
    lightSettings(),
    fov(60.0f),
    zNear(1.0f),
    zFar(100.0f),
    orthoSize(5.0f) {
}

Engine::~Engine() {
    shutdown();
}

void Engine::setGraphicsMode(int winWidth, int winHeight, bool isFullscreen, ProjectionType projection) {
    setWindowSize(winWidth, winHeight);
    setFullscreen(isFullscreen);
    setProjection(projection);
}

void Engine::setWindowSize(int winWidth, int winHeight) {
    width = winWidth;
    height = winHeight;
    if (!fullscreen) {
        windowedWidth = winWidth;
        windowedHeight = winHeight;
    }
    if (window && !fullscreen) {
        glfwSetWindowSize(window, width, height);
    }
    updateProjection();
}

void Engine::setFullscreen(bool enabled) {
    if (fullscreen == enabled) return;
    fullscreen = enabled;

    if (!window) return;

    if (fullscreen) {
        glfwGetWindowPos(window, &windowedPosX, &windowedPosY);
        glfwGetWindowSize(window, &windowedWidth, &windowedHeight);

        GLFWmonitor* monitor = glfwGetPrimaryMonitor();
        const GLFWvidmode* mode = glfwGetVideoMode(monitor);
        glfwSetWindowMonitor(window, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
        std::cout << "[Engine] Display mode: Fullscreen (" << mode->width << "x" << mode->height << ")\n";
    }
    else {
        glfwSetWindowMonitor(window, nullptr, windowedPosX, windowedPosY, windowedWidth, windowedHeight, GLFW_DONT_CARE);
        std::cout << "[Engine] Display mode: Windowed (" << windowedWidth << "x" << windowedHeight << ")\n";
    }
}

void Engine::toggleFullscreen() {
    setFullscreen(!fullscreen);
}

bool Engine::isFullscreen() const {
    return fullscreen;
}

void Engine::setTargetFPS(double fps) {
    targetFPS = fps;
}

void Engine::setKeyboardEnabled(bool enabled) {
    enableKeyboard = enabled;
}

void Engine::setMouseEnabled(bool enabled) {
    enableMouse = enabled;
    firstMouseMove = true;
}

void Engine::setDepthBufferEnabled(bool enabled) {
    enableDepthBuffer = enabled;
    if (window) {
        if (enableDepthBuffer) {
            glEnable(GL_DEPTH_TEST);
        }
        else {
            glDisable(GL_DEPTH_TEST);
        }
    }
}

void Engine::setDoubleBuffering(bool enabled) {
    enableDoubleBuffering = enabled;
}

void Engine::setVSync(bool enabled) {
    enableVSync = enabled;
    if (window) {
        glfwSwapInterval(enableVSync ? 1 : 0);
    }
}

void Engine::setClearColor(float r, float g, float b, float a) {
    clearColor = glm::vec4(r, g, b, a);
}

void Engine::setProjection(ProjectionType type) {
    currentProjection = type;
    updateProjection();
}

void Engine::toggleProjection() {
    if (currentProjection == ProjectionType::Perspective) {
        setProjection(ProjectionType::Orthographic);
        std::cout << "[Engine] Projection: Orthographic\n";
    }
    else {
        setProjection(ProjectionType::Perspective);
        std::cout << "[Engine] Projection: Perspective\n";
    }
}

ProjectionType Engine::getProjectionType() const {
    return currentProjection;
}

void Engine::setPerspectiveParams(float fieldOfView, float nearPlane, float farPlane) {
    fov = fieldOfView;
    zNear = nearPlane;
    zFar = farPlane;
    updateProjection();
}

void Engine::setOrthoSize(float size) {
    orthoSize = size;
    updateProjection();
}

void Engine::setCamera(const Camera& cam) {
    camera = cam;
}

Camera& Engine::getCamera() {
    return camera;
}

const Camera& Engine::getCamera() const {
    return camera;
}

void Engine::setLightSettings(const LightSettings& settings) {
    lightSettings = settings;
    if (window) {
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glm::mat4 view = camera.getViewMatrix();
        glLoadMatrixf(&view[0][0]);
        applyLighting(lightSettings);
    }
}

LightSettings& Engine::getLightSettings() {
    return lightSettings;
}

const LightSettings& Engine::getLightSettings() const {
    return lightSettings;
}

void Engine::setLightingEnabled(bool enabled) {
    lightSettings.enabled = enabled;
    if (window) {
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glm::mat4 view = camera.getViewMatrix();
        glLoadMatrixf(&view[0][0]);
        applyLighting(lightSettings);
    }
}

void Engine::toggleLighting() {
    setLightingEnabled(!lightSettings.enabled);
    std::cout << "[Engine] Lighting: " << (lightSettings.enabled ? "ON\n" : "OFF\n");
}

void Engine::setShadeMode(ShadeMode mode) {
    lightSettings.shadeMode = mode;
    if (mode == ShadeMode::Flat) {
        glShadeModel(GL_FLAT);
    }
    else {
        glShadeModel(GL_SMOOTH);
    }
}

void Engine::toggleShadeMode() {
    if (lightSettings.shadeMode == ShadeMode::Smooth) {
        setShadeMode(ShadeMode::Flat);
        std::cout << "[Engine] Shade model: FLAT\n";
    }
    else {
        setShadeMode(ShadeMode::Smooth);
        std::cout << "[Engine] Shade model: SMOOTH\n";
    }
}

void Engine::addObject(Drawable* obj) {
    if (obj) {
        sceneObjects.push_back(obj);
    }
}

void Engine::clearObjects() {
    sceneObjects.clear();
}

bool Engine::isKeyPressed(int key) const {
    if (!window || !enableKeyboard) return false;
    return glfwGetKey(window, key) == GLFW_PRESS;
}

bool Engine::isMouseButtonPressed(int button) const {
    if (!window || !enableMouse) return false;
    return glfwGetMouseButton(window, button) == GLFW_PRESS;
}

glm::vec2 Engine::getMousePosition() const {
    return glm::vec2(static_cast<float>(mouseX), static_cast<float>(mouseY));
}

glm::vec2 Engine::getMouseDelta() const {
    return glm::vec2(static_cast<float>(mouseDeltaX), static_cast<float>(mouseDeltaY));
}

const glm::mat4& Engine::getProjectionMatrix() const {
    return projectionMatrix;
}

double Engine::getDeltaTime() const {
    return deltaTime;
}

GLFWwindow* Engine::getWindow() const {
    return window;
}

bool Engine::init() {
    if (!glfwInit()) {
        std::cerr << "[Engine] Error: Failed to initialize GLFW\n";
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_COMPAT_PROFILE);
    glfwWindowHint(GLFW_DOUBLEBUFFER, enableDoubleBuffering ? GLFW_TRUE : GLFW_FALSE);

    GLFWmonitor* monitor = fullscreen ? glfwGetPrimaryMonitor() : nullptr;
    if (fullscreen && monitor) {
        const GLFWvidmode* mode = glfwGetVideoMode(monitor);
        width = mode->width;
        height = mode->height;
    }

    window = glfwCreateWindow(width, height, title.c_str(), monitor, nullptr);
    if (!window) {
        std::cerr << "[Engine] Error: Failed to create GLFW window\n";
        glfwTerminate();
        return false;
    }

    if (!fullscreen) {
        glfwSetWindowPos(window, windowedPosX, windowedPosY);
    }

    glfwMakeContextCurrent(window);
    glfwSetWindowUserPointer(window, this);
    glfwSwapInterval(enableVSync ? 1 : 0);

    glfwSetKeyCallback(window, keyCallback);
    glfwSetCursorPosCallback(window, cursorPosCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetScrollCallback(window, scrollCallback);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "[Engine] Error: Failed to initialize GLAD\n";
        glfwDestroyWindow(window);
        window = nullptr;
        glfwTerminate();
        return false;
    }

    if (enableDepthBuffer) {
        glEnable(GL_DEPTH_TEST);
    }

    updateProjection();

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glm::mat4 view = camera.getViewMatrix();
    glLoadMatrixf(&view[0][0]);
    applyLighting(lightSettings);

    lastFrameTime = glfwGetTime();
    std::cout << "[Engine] Initialized (OpenGL " << glGetString(GL_VERSION) << ")\n";
    return true;
}

void Engine::clearScreen() {
    glClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
    GLbitfield mask = GL_COLOR_BUFFER_BIT;
    if (enableDepthBuffer) {
        mask |= GL_DEPTH_BUFFER_BIT;
    }
    glClear(mask);
}

void Engine::run() {
    while (!glfwWindowShouldClose(window)) {
        double currentTime = glfwGetTime();
        double elapsed = currentTime - lastFrameTime;

        if (targetFPS > 0.0 && elapsed < (1.0 / targetFPS)) {
            continue;
        }

        deltaTime = elapsed;
        lastFrameTime = currentTime;

        float moveSpeed = 5.0f * static_cast<float>(deltaTime);
        if (isKeyPressed(GLFW_KEY_W)) {
            camera.move(glm::vec3(0.0f, 0.0f, -moveSpeed));
        }
        if (isKeyPressed(GLFW_KEY_S)) {
            camera.move(glm::vec3(0.0f, 0.0f, moveSpeed));
        }
        if (isKeyPressed(GLFW_KEY_A)) {
            camera.move(glm::vec3(-moveSpeed, 0.0f, 0.0f));
        }
        if (isKeyPressed(GLFW_KEY_D)) {
            camera.move(glm::vec3(moveSpeed, 0.0f, 0.0f));
        }
        if (isKeyPressed(GLFW_KEY_Q)) {
            camera.move(glm::vec3(0.0f, moveSpeed, 0.0f));
        }
        if (isKeyPressed(GLFW_KEY_E)) {
            camera.move(glm::vec3(0.0f, -moveSpeed, 0.0f));
        }

        clearScreen();

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glm::mat4 view = camera.getViewMatrix();
        glLoadMatrixf(&view[0][0]);

        applyLighting(lightSettings);

        for (Drawable* obj : sceneObjects) {
            if (obj) {
                obj->draw();
            }
        }

        if (enableDoubleBuffering) {
            glfwSwapBuffers(window);
        }
        else {
            glFlush();
        }

        mouseDeltaX = 0.0;
        mouseDeltaY = 0.0;
        glfwPollEvents();
    }
}

void Engine::requestClose() {
    if (window) {
        glfwSetWindowShouldClose(window, true);
    }
}

void Engine::shutdown() {
    if (window) {
        glfwDestroyWindow(window);
        window = nullptr;
        glfwTerminate();
        std::cout << "[Engine] Shutdown complete\n";
    }
}

void Engine::updateProjection() {
    if (height == 0) return;
    float aspect = static_cast<float>(width) / static_cast<float>(height);
    if (currentProjection == ProjectionType::Perspective) {
        projectionMatrix = glm::perspective<float>(glm::radians(fov), aspect, zNear, zFar);
    }
    else {
        projectionMatrix = glm::ortho<float>(-orthoSize * aspect, orthoSize * aspect, -orthoSize, orthoSize, zNear, zFar);
    }

    if (window) {
        glMatrixMode(GL_PROJECTION);
        glLoadMatrixf(&projectionMatrix[0][0]);
        glMatrixMode(GL_MODELVIEW);
    }
}

void Engine::keyCallback(GLFWwindow* win, int key, int scancode, int action, int mods) {
    Engine* engine = static_cast<Engine*>(glfwGetWindowUserPointer(win));
    if (engine && engine->enableKeyboard) {
        engine->onKey(key, action);
    }
}

void Engine::cursorPosCallback(GLFWwindow* win, double xpos, double ypos) {
    Engine* engine = static_cast<Engine*>(glfwGetWindowUserPointer(win));
    if (engine && engine->enableMouse) {
        engine->onMouseMove(xpos, ypos);
    }
}

void Engine::mouseButtonCallback(GLFWwindow* win, int button, int action, int mods) {
    Engine* engine = static_cast<Engine*>(glfwGetWindowUserPointer(win));
    if (engine && engine->enableMouse) {
        engine->onMouseButton(button, action);
    }
}

void Engine::scrollCallback(GLFWwindow* win, double xoffset, double yoffset) {
    Engine* engine = static_cast<Engine*>(glfwGetWindowUserPointer(win));
    if (engine && engine->enableMouse) {
        engine->onMouseScroll(yoffset);
    }
}

void Engine::framebufferSizeCallback(GLFWwindow* win, int newWidth, int newHeight) {
    Engine* engine = static_cast<Engine*>(glfwGetWindowUserPointer(win));
    if (engine && newWidth > 0 && newHeight > 0) {
        engine->width = newWidth;
        engine->height = newHeight;
        glViewport(0, 0, newWidth, newHeight);
        engine->updateProjection();
    }
}

void Engine::onKey(int key, int action) {
    if (action == GLFW_PRESS) {
        if (key == GLFW_KEY_ESCAPE) {
            requestClose();
        }
        else if (key == GLFW_KEY_P) {
            setProjection(ProjectionType::Perspective);
            std::cout << "[Engine] Projection: Perspective\n";
        }
        else if (key == GLFW_KEY_O) {
            setProjection(ProjectionType::Orthographic);
            std::cout << "[Engine] Projection: Orthographic\n";
        }
        else if (key == GLFW_KEY_TAB) {
            toggleProjection();
        }
        else if (key == GLFW_KEY_L) {
            toggleLighting();
        }
        else if (key == GLFW_KEY_G) {
            toggleShadeMode();
        }
        else if (key == GLFW_KEY_C) {
            static bool toggleColor = false;
            toggleColor = !toggleColor;
            if (toggleColor) {
                setClearColor(0.30f, 0.15f, 0.35f, 1.0f);
            }
            else {
                setClearColor(0.15f, 0.45f, 0.50f, 1.0f);
            }
            std::cout << "[Engine] Clear color updated\n";
        }
        else if (key == GLFW_KEY_F11) {
            toggleFullscreen();
        }
    }
}

void Engine::onMouseMove(double xpos, double ypos) {
    if (firstMouseMove) {
        mouseX = xpos;
        mouseY = ypos;
        firstMouseMove = false;
    }

    mouseDeltaX += xpos - mouseX;
    mouseDeltaY += mouseY - ypos;
    mouseX = xpos;
    mouseY = ypos;
}

void Engine::onMouseButton(int button, int action) {
    if (action == GLFW_PRESS) {
        std::cout << "[Input] Mouse button pressed: " << button
            << " at (" << mouseX << ", " << mouseY << ")\n";
    }
}

void Engine::onMouseScroll(double yoffset) {
    std::cout << "[Input] Mouse scroll: " << yoffset << "\n";
}