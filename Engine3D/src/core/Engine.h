#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <string>
#include <vector>
#include "Camera.h"
#include "Lighting.h"

class Drawable;

enum class ProjectionType {
    Perspective,
    Orthographic
};

class Engine {
private:
    GLFWwindow* window;
    int width;
    int height;
    int windowedWidth;
    int windowedHeight;
    int windowedPosX;
    int windowedPosY;
    std::string title;
    bool fullscreen;

    double targetFPS;
    double deltaTime;
    double lastFrameTime;

    bool enableKeyboard;
    bool enableMouse;
    bool enableDepthBuffer;
    bool enableDoubleBuffering;
    bool enableVSync;

    double mouseX;
    double mouseY;
    double mouseDeltaX;
    double mouseDeltaY;
    bool firstMouseMove;

    glm::vec4 clearColor;
    ProjectionType currentProjection;
    glm::mat4 projectionMatrix;
    Camera camera;
    LightSettings lightSettings;

    float fov;
    float zNear;
    float zFar;
    float orthoSize;

    std::vector<Drawable*> sceneObjects;

    static void keyCallback(GLFWwindow* win, int key, int scancode, int action, int mods);
    static void cursorPosCallback(GLFWwindow* win, double xpos, double ypos);
    static void mouseButtonCallback(GLFWwindow* win, int button, int action, int mods);
    static void scrollCallback(GLFWwindow* win, double xoffset, double yoffset);
    static void framebufferSizeCallback(GLFWwindow* win, int newWidth, int newHeight);

    void onKey(int key, int action);
    void onMouseMove(double xpos, double ypos);
    void onMouseButton(int button, int action);
    void onMouseScroll(double yoffset);
    void updateProjection();

public:
    Engine(int winWidth = 800, int winHeight = 600, const std::string& winTitle = "Engine3D", bool isFullscreen = false);
    ~Engine();

    void setGraphicsMode(int winWidth, int winHeight, bool isFullscreen, ProjectionType projection);
    void setWindowSize(int winWidth, int winHeight);
    void setFullscreen(bool enabled);
    void toggleFullscreen();
    bool isFullscreen() const;

    void setTargetFPS(double fps);
    void setKeyboardEnabled(bool enabled);
    void setMouseEnabled(bool enabled);
    void setDepthBufferEnabled(bool enabled);
    void setDoubleBuffering(bool enabled);
    void setVSync(bool enabled);
    void setClearColor(float r, float g, float b, float a = 1.0f);

    void setProjection(ProjectionType type);
    void toggleProjection();
    ProjectionType getProjectionType() const;
    void setPerspectiveParams(float fieldOfView, float nearPlane, float farPlane);
    void setOrthoSize(float size);

    void setCamera(const Camera& cam);
    Camera& getCamera();
    const Camera& getCamera() const;

    void setLightSettings(const LightSettings& settings);
    LightSettings& getLightSettings();
    const LightSettings& getLightSettings() const;
    void setLightingEnabled(bool enabled);
    void toggleLighting();
    void setShadeMode(ShadeMode mode);
    void toggleShadeMode();

    void addObject(Drawable* obj);
    void clearObjects();

    bool isKeyPressed(int key) const;
    bool isMouseButtonPressed(int button) const;
    glm::vec2 getMousePosition() const;
    glm::vec2 getMouseDelta() const;

    const glm::mat4& getProjectionMatrix() const;
    double getDeltaTime() const;
    GLFWwindow* getWindow() const;

    bool init();
    void clearScreen();
    void run();
    void requestClose();
    void shutdown();
};