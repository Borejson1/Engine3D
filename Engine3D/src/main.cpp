#include "core/Engine.h"
#include "Primitives.h"
#include "cube.h"

int main() {
    Engine engine(1024, 768, "Engine3D - Engine3D", false);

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

    PointSet points(
        { -0.5f, 0.5f, 0.0f,   0.5f, 0.5f, 0.0f,   0.0f, -0.5f, 0.0f },
        { 1.0f, 0.9f, 0.2f,   1.0f, 0.9f, 0.2f,   1.0f,  0.9f, 0.2f },
        10.0f, true
    );
    points.position = glm::vec3(-3.2f, 1.8f, 0.0f);

    LineSet lines(
        GL_LINES,
        {
            -0.6f, -0.4f, 0.0f,   0.5f,  0.4f, 0.0f,
            -0.6f,  0.4f, 0.0f,   0.5f, -0.4f, 0.0f
        },
        {
             1.0f,  0.3f, 0.3f,   1.0f,  0.3f, 0.3f,
             1.0f,  0.3f, 0.3f,   1.0f,  0.3f, 0.3f
        },
        2.5f
    );
    lines.position = glm::vec3(-3.2f, 0.6f, 0.0f);

    LineSet lineStrip(
        GL_LINE_STRIP,
        { -0.6f, -0.4f, 0.0f,   0.0f,  0.5f, 0.0f,   0.6f, -0.4f, 0.0f },
        { 0.2f,  1.0f, 0.5f,   0.2f,  1.0f, 0.5f,   0.2f,  1.0f, 0.5f },
        2.5f
    );
    lineStrip.position = glm::vec3(-3.2f, -0.6f, 0.0f);

    LineSet lineLoop(
        GL_LINE_LOOP,
        { -0.6f, -0.4f, 0.0f,   0.0f,  0.5f, 0.0f,   0.6f, -0.4f, 0.0f },
        { 1.0f,  1.0f, 1.0f,   1.0f,  1.0f, 1.0f,   1.0f,  1.0f, 1.0f },
        2.5f
    );
    lineLoop.position = glm::vec3(-3.2f, -1.8f, 0.0f);

    TriangleSet triangles(
        GL_TRIANGLES,
        {
            -0.7f, -0.4f, 0.0f,  -0.2f,  0.5f, 0.0f,   0.1f, -0.4f, 0.0f,
             0.2f, -0.4f, 0.0f,   0.5f,  0.5f, 0.0f,   0.8f, -0.4f, 0.0f
        },
        {
             0.95f, 0.4f, 0.25f,  0.95f, 0.4f, 0.25f,  0.95f, 0.4f, 0.25f,
             0.95f, 0.4f, 0.25f,  0.95f, 0.4f, 0.25f,  0.95f, 0.4f, 0.25f
        }
    );
    triangles.position = glm::vec3(-1.2f, 1.8f, 0.0f);

    TriangleSet triangleStrip(
        GL_TRIANGLE_STRIP,
        {
            -0.6f,  0.4f, 0.0f,
            -0.5f, -0.4f, 0.0f,
             0.0f,  0.5f, 0.0f,
             0.1f, -0.4f, 0.0f,
             0.6f,  0.4f, 0.0f
        },
        {
             0.3f,  0.85f, 1.0f,
             0.3f,  0.85f, 1.0f,
             0.3f,  0.85f, 1.0f,
             0.3f,  0.85f, 1.0f,
             0.3f,  0.85f, 1.0f
        }
    );
    triangleStrip.position = glm::vec3(-1.2f, 0.4f, 0.0f);

    TriangleSet fan(
        GL_TRIANGLE_FAN,
        {
             0.0f,  0.0f, 0.0f,
            -0.6f, -0.4f, 0.0f,
            -0.5f,  0.5f, 0.0f,
             0.2f,  0.6f, 0.0f,
             0.6f, -0.3f, 0.0f
        },
        {
            1.0f, 0.65f, 0.15f,
            1.0f, 0.65f, 0.15f,
            1.0f, 0.65f, 0.15f,
            1.0f, 0.65f, 0.15f,
            1.0f, 0.65f, 0.15f
        }
    );
    fan.position = glm::vec3(-1.2f, -1.0f, 0.0f);

    QuadSet quad(
        { -0.5f, -0.5f, 0.0f,   0.5f, -0.5f, 0.0f,   0.5f, 0.5f, 0.0f,  -0.5f, 0.5f, 0.0f },
        { 0.85f, 0.35f, 0.85f,  0.85f, 0.35f, 0.85f,  0.85f, 0.35f, 0.85f,  0.85f, 0.35f, 0.85f }
    );
    quad.position = glm::vec3(-1.2f, -2.3f, 0.0f);

    Cube cube;
    cube.position = glm::vec3(1.5f, 0.0f, 0.0f);
    cube.rotation = glm::vec3(25.0f, 35.0f, 0.0f);
    cube.scale = glm::vec3(1.6f, 1.6f, 1.6f);

    engine.addObject(&points);
    engine.addObject(&lines);
    engine.addObject(&lineStrip);
    engine.addObject(&lineLoop);
    engine.addObject(&triangles);
    engine.addObject(&triangleStrip);
    engine.addObject(&fan);
    engine.addObject(&quad);
    engine.addObject(&cube);

    engine.run();
    return 0;
}