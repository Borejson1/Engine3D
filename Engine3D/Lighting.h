#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>

enum class ShadeMode {
    Flat,
    Smooth
};

struct LightSettings {
    bool enabled = true;
    glm::vec4 ambientModel{ 0.30f, 0.30f, 0.30f, 1.0f };
    glm::vec4 lightAmbient{ 0.20f, 0.20f, 0.20f, 1.0f };
    glm::vec4 lightDiffuse{ 0.80f, 0.80f, 0.80f, 1.0f };
    glm::vec4 lightSpecular{ 1.00f, 1.00f, 1.00f, 1.0f };
    glm::vec4 lightPosition{ 5.0f, 8.0f, 10.0f, 1.0f };
    float constantAttenuation = 1.0f;
    float linearAttenuation = 0.0f;
    float quadraticAttenuation = 0.0f;
    glm::vec4 materialSpecular{ 0.90f, 0.90f, 0.90f, 1.0f };
    int shininess = 64;
    ShadeMode shadeMode = ShadeMode::Smooth;
};

inline void applyLighting(const LightSettings& cfg) {
    if (!cfg.enabled) {
        glDisable(GL_LIGHT0);
        glDisable(GL_LIGHTING);
        glDisable(GL_COLOR_MATERIAL);
        glDisable(GL_NORMALIZE);
        return;
    }

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, &cfg.ambientModel[0]);
    glLightfv(GL_LIGHT0, GL_AMBIENT, &cfg.lightAmbient[0]);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, &cfg.lightDiffuse[0]);
    glLightfv(GL_LIGHT0, GL_SPECULAR, &cfg.lightSpecular[0]);
    glLightfv(GL_LIGHT0, GL_POSITION, &cfg.lightPosition[0]);

    glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, cfg.constantAttenuation);
    glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, cfg.linearAttenuation);
    glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, cfg.quadraticAttenuation);

    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, &cfg.materialSpecular[0]);
    glMateriali(GL_FRONT_AND_BACK, GL_SHININESS, cfg.shininess);

    if (cfg.shadeMode == ShadeMode::Flat) {
        glShadeModel(GL_FLAT);
    }
    else {
        glShadeModel(GL_SMOOTH);
    }
}