#pragma once

#include "GameObject.h"
#include <glm/gtc/type_ptr.hpp>

class Cube : public GameObject {
public:
    explicit Cube(const std::string& objName = "Cube")
        : GameObject(objName) {
    }

    void translate(const glm::vec3& offset) {
        glm::mat4 t = glm::translate(glm::mat4(1.0f), offset);
        glm::vec4 pos = t * glm::vec4(position, 1.0f);
        position = glm::vec3(pos);
    }

    void rotateEuler(const glm::vec3& anglesDegrees) {
        rotation += anglesDegrees;
    }

    void scaleBy(const glm::vec3& factor) {
        scale *= factor;
    }

    static inline const float vertices[] = {
        -0.5f, -0.5f,  0.5f,   0.5f, -0.5f,  0.5f,   0.5f,  0.5f,  0.5f,  -0.5f,  0.5f,  0.5f,
         0.5f, -0.5f, -0.5f,  -0.5f, -0.5f, -0.5f,  -0.5f,  0.5f, -0.5f,   0.5f,  0.5f, -0.5f,
        -0.5f, -0.5f, -0.5f,  -0.5f, -0.5f,  0.5f,  -0.5f,  0.5f,  0.5f,  -0.5f,  0.5f, -0.5f,
         0.5f, -0.5f,  0.5f,   0.5f, -0.5f, -0.5f,   0.5f,  0.5f, -0.5f,   0.5f,  0.5f,  0.5f,
        -0.5f,  0.5f,  0.5f,   0.5f,  0.5f,  0.5f,   0.5f,  0.5f, -0.5f,  -0.5f,  0.5f, -0.5f,
        -0.5f, -0.5f, -0.5f,   0.5f, -0.5f, -0.5f,   0.5f, -0.5f,  0.5f,  -0.5f, -0.5f,  0.5f
    };

    static inline const float normals[] = {
        0.0f, 0.0f, 1.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f, 1.0f,
        0.0f, 0.0f,-1.0f,  0.0f, 0.0f,-1.0f,  0.0f, 0.0f,-1.0f,  0.0f, 0.0f,-1.0f,
       -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
        1.0f, 0.0f, 0.0f,  1.0f, 0.0f, 0.0f,  1.0f, 0.0f, 0.0f,  1.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f,  0.0f, 1.0f, 0.0f,  0.0f, 1.0f, 0.0f,  0.0f, 1.0f, 0.0f,
        0.0f,-1.0f, 0.0f,  0.0f,-1.0f, 0.0f,  0.0f,-1.0f, 0.0f,  0.0f,-1.0f, 0.0f
    };

    static inline const float colors[] = {
        1.0f, 0.2f, 0.2f,  1.0f, 0.2f, 0.2f,  1.0f, 0.2f, 0.2f,  1.0f, 0.2f, 0.2f,
        0.2f, 0.8f, 0.8f,  0.2f, 0.8f, 0.8f,  0.2f, 0.8f, 0.8f,  0.2f, 0.8f, 0.8f,
        0.2f, 0.9f, 0.3f,  0.2f, 0.9f, 0.3f,  0.2f, 0.9f, 0.3f,  0.2f, 0.9f, 0.3f,
        0.8f, 0.3f, 0.9f,  0.8f, 0.3f, 0.9f,  0.8f, 0.3f, 0.9f,  0.8f, 0.3f, 0.9f,
        0.95f, 0.9f, 0.2f, 0.95f, 0.9f, 0.2f, 0.95f, 0.9f, 0.2f, 0.95f, 0.9f, 0.2f,
        0.2f, 0.4f, 1.0f,  0.2f, 0.4f, 1.0f,  0.2f, 0.4f, 1.0f,  0.2f, 0.4f, 1.0f
    };

    static inline const unsigned char indices[] = {
         0,  1,  2,   2,  3,  0,
         4,  5,  6,   6,  7,  4,
         8,  9, 10,  10, 11,  8,
        12, 13, 14,  14, 15, 12,
        16, 17, 18,  18, 19, 16,
        20, 21, 22,  22, 23, 20
    };

protected:
    void onDraw() const override {
        glEnableClientState(GL_VERTEX_ARRAY);
        glEnableClientState(GL_NORMAL_ARRAY);
        glEnableClientState(GL_COLOR_ARRAY);

        glVertexPointer(3, GL_FLOAT, 0, vertices);
        glNormalPointer(GL_FLOAT, 0, normals);
        glColorPointer(3, GL_FLOAT, 0, colors);

        glDrawElements(GL_TRIANGLES, sizeof(indices) / sizeof(indices[0]), GL_UNSIGNED_BYTE, indices);

        glDisableClientState(GL_COLOR_ARRAY);
        glDisableClientState(GL_NORMAL_ARRAY);
        glDisableClientState(GL_VERTEX_ARRAY);
    }
};