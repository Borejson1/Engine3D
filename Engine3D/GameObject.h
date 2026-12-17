#pragma once

#include "Drawable.h"
#include <string>

class GameObject : public Drawable {
public:
    std::string name;
    bool active = true;

    explicit GameObject(const std::string& objName = "GameObject")
        : name(objName) {
    }

    virtual ~GameObject() = default;

    void translate(const glm::vec3& delta) {
        position += delta;
    }

    void rotate(const glm::vec3& deltaDegrees) {
        rotation += deltaDegrees;
    }

    void setScale(const glm::vec3& newScale) {
        scale = newScale;
    }

    void resetTransform() {
        position = glm::vec3(0.0f, 0.0f, 0.0f);
        rotation = glm::vec3(0.0f, 0.0f, 0.0f);
        scale = glm::vec3(1.0f, 1.0f, 1.0f);
    }

    virtual void update(double /*deltaTime*/) {}

    void drawObject() const {
        if (active) {
            draw();
        }
    }
};