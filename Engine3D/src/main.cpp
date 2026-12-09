#include "core/Engine.h"

int main() {
    Engine engine(1024, 768, "Engine3D", false);

    engine.setTargetFPS(60.0);
    engine.setKeyboardEnabled(true);
    engine.setMouseEnabled(true);
    engine.setDepthBufferEnabled(true);
    engine.setDoubleBuffering(true);
    engine.setVSync(false);
    engine.setClearColor(0.15f, 0.45f, 0.50f, 1.0f);
    engine.setPerspectiveParams(60.0f, 1.0f, 100.0f);
    engine.setProjection(ProjectionType::Perspective);

    if (!engine.init()) {
        return -1;
    }

    engine.run();
    return 0;
}