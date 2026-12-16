#pragma once

#include <QOpenGLBuffer>
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>
#include <QSize>
#include <QVector3D>

class GameState;

// Initialize, draw and destroy the scene with its OpenGL context current.
class SceneRenderer : protected QOpenGLFunctions_3_3_Core
{
public:
    enum class CameraMode { Overview, FollowShip };

    bool initialize();
    void draw(const QSize &pixels, const GameState &state, CameraMode cameraMode = CameraMode::Overview);

private:
    struct IndexRange
    {
        int first = 0;
        int count = 0;
    };

    void drawObject(IndexRange mesh, const QVector3D &position, const QVector3D &size,
                    const QVector3D &color, bool floorGrid = false);

    QOpenGLShaderProgram m_program;
    QOpenGLVertexArrayObject m_vao;
    QOpenGLBuffer m_vertices;
    QOpenGLBuffer m_indices{QOpenGLBuffer::IndexBuffer};
    IndexRange m_cube;
    IndexRange m_cylinder;
};
