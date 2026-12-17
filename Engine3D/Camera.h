#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera {
public:
    glm::vec3 position{ 0.0f, 1.5f, 8.0f };
    glm::vec3 target{ 0.0f, 0.0f, 0.0f };
    glm::vec3 up{ 0.0f, 1.0f, 0.0f };

    Camera() = default;

    Camera(const glm::vec3& pos, const glm::vec3& tgt, const glm::vec3& upVec = glm::vec3(0.0f, 1.0f, 0.0f))
        : position(pos), target(tgt), up(upVec) {
    }

    void setPosition(const glm::vec3& pos) {
        position = pos;
    }

    void setTarget(const glm::vec3& tgt) {
        target = tgt;
    }

    void move(const glm::vec3& delta) {
        position += delta;
        target += delta;
    }

    void lookAt(const glm::vec3& pos, const glm::vec3& tgt, const glm::vec3& upVec = glm::vec3(0.0f, 1.0f, 0.0f)) {
        position = pos;
        target = tgt;
        up = upVec;
    }

    glm::mat4 getViewMatrix() const {
        return glm::lookAt(position, target, up);
    }
};