#pragma once

#include "Drawable.h"
#include <vector>

class Primitive : public Drawable {
protected:
    GLenum mode;
    std::vector<float> vertices;
    std::vector<float> colors;
    std::vector<unsigned int> indices;
    float pointSize = 1.0f;
    float lineWidth = 1.0f;
    bool smoothPoints = false;

    void onDraw() const override {
        if (vertices.empty()) return;

        if (mode == GL_POINTS) {
            glPointSize(pointSize);
            if (smoothPoints) glEnable(GL_POINT_SMOOTH);
        }
        if (mode == GL_LINES || mode == GL_LINE_STRIP || mode == GL_LINE_LOOP) {
            glLineWidth(lineWidth);
        }

        glEnableClientState(GL_VERTEX_ARRAY);
        glVertexPointer(3, GL_FLOAT, 0, vertices.data());

        if (!colors.empty()) {
            glEnableClientState(GL_COLOR_ARRAY);
            glColorPointer(3, GL_FLOAT, 0, colors.data());
        }

        if (!indices.empty()) {
            glDrawElements(mode, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, indices.data());
        }
        else {
            GLsizei vertexCount = static_cast<GLsizei>(vertices.size() / 3);
            glDrawArrays(mode, 0, vertexCount);
        }

        if (!colors.empty()) {
            glDisableClientState(GL_COLOR_ARRAY);
        }
        glDisableClientState(GL_VERTEX_ARRAY);

        if (mode == GL_POINTS && smoothPoints) {
            glDisable(GL_POINT_SMOOTH);
        }
        glPointSize(1.0f);
        glLineWidth(1.0f);
    }

public:
    Primitive(GLenum drawMode,
        const std::vector<float>& verts,
        const std::vector<float>& cols,
        const std::vector<unsigned int>& idx = {})
        : mode(drawMode), vertices(verts), colors(cols), indices(idx) {
    }

    void setPointSize(float size, bool smooth = false) {
        pointSize = size;
        smoothPoints = smooth;
    }

    void setLineWidth(float width) {
        lineWidth = width;
    }
};

class PointSet : public Primitive {
public:
    PointSet(const std::vector<float>& verts, const std::vector<float>& cols, float size = 6.0f, bool smooth = true)
        : Primitive(GL_POINTS, verts, cols) {
        setPointSize(size, smooth);
    }
};

class LineSet : public Primitive {
public:
    LineSet(GLenum lineMode, const std::vector<float>& verts, const std::vector<float>& cols, float width = 2.0f)
        : Primitive(lineMode, verts, cols) {
        setLineWidth(width);
    }
};

class TriangleSet : public Primitive {
public:
    TriangleSet(GLenum triMode, const std::vector<float>& verts, const std::vector<float>& cols,
        const std::vector<unsigned int>& idx = {})
        : Primitive(triMode, verts, cols, idx) {
    }
};

class QuadSet : public Primitive {
public:
    QuadSet(const std::vector<float>& verts, const std::vector<float>& cols,
        const std::vector<unsigned int>& idx = {})
        : Primitive(GL_QUADS, verts, cols, idx) {
    }
};
