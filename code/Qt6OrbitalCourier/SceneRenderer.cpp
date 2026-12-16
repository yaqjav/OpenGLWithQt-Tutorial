#include "SceneRenderer.h"

#include "GameState.h"

#include <QDebug>
#include <QMatrix4x4>
#include <QOpenGLContext>
#include <QSurfaceFormat>
#include <QtMath>

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <vector>

namespace {

struct Vertex
{
    GLfloat position[3];
    GLfloat normal[3];
};

// Each side has its own normals, so cube corners stay sharp when lit.
constexpr GLfloat Half = 0.5f;
constexpr Vertex CubeVertices[] = {
    {{-Half, -Half, +Half}, {0, 0, 1}}, {{+Half, -Half, +Half}, {0, 0, 1}},
    {{+Half, +Half, +Half}, {0, 0, 1}}, {{-Half, +Half, +Half}, {0, 0, 1}},
    {{+Half, -Half, -Half}, {0, 0, -1}}, {{-Half, -Half, -Half}, {0, 0, -1}},
    {{-Half, +Half, -Half}, {0, 0, -1}}, {{+Half, +Half, -Half}, {0, 0, -1}},
    {{-Half, -Half, -Half}, {-1, 0, 0}}, {{-Half, -Half, +Half}, {-1, 0, 0}},
    {{-Half, +Half, +Half}, {-1, 0, 0}}, {{-Half, +Half, -Half}, {-1, 0, 0}},
    {{+Half, -Half, +Half}, {1, 0, 0}}, {{+Half, -Half, -Half}, {1, 0, 0}},
    {{+Half, +Half, -Half}, {1, 0, 0}}, {{+Half, +Half, +Half}, {1, 0, 0}},
    {{-Half, +Half, +Half}, {0, 1, 0}}, {{+Half, +Half, +Half}, {0, 1, 0}},
    {{+Half, +Half, -Half}, {0, 1, 0}}, {{-Half, +Half, -Half}, {0, 1, 0}},
    {{-Half, -Half, -Half}, {0, -1, 0}}, {{+Half, -Half, -Half}, {0, -1, 0}},
    {{+Half, -Half, +Half}, {0, -1, 0}}, {{-Half, -Half, +Half}, {0, -1, 0}},
};

constexpr GLushort CubeIndices[] = {
     0,  1,  2,  0,  2,  3,  4,  5,  6,  4,  6,  7,
     8,  9, 10,  8, 10, 11, 12, 13, 14, 12, 14, 15,
    16, 17, 18, 16, 18, 19, 20, 21, 22, 20, 22, 23,
};

void appendCylinder(std::vector<Vertex> &vertices, std::vector<GLushort> &indices)
{
    constexpr int Segments = 32;
    const auto topCenter = static_cast<GLushort>(vertices.size());
    const auto bottomCenter = GLushort(topCenter + 1);
    vertices.push_back({{0, +Half, 0}, {0, 1, 0}});
    vertices.push_back({{0, -Half, 0}, {0, -1, 0}});

    // Positions at the rim are shared in space, but the caps and wall have different normals.
    for (int i = 0; i < Segments; ++i) {
        const float angle = qDegreesToRadians(360.0f * i / Segments);
        const float x = qCos(angle);
        const float z = qSin(angle);
        vertices.push_back({{x * Half, +Half, z * Half}, {0, 1, 0}});
        vertices.push_back({{x * Half, -Half, z * Half}, {0, -1, 0}});
        vertices.push_back({{x * Half, +Half, z * Half}, {x, 0, z}});
        vertices.push_back({{x * Half, -Half, z * Half}, {x, 0, z}});
    }

    const auto rim = [topCenter](int segment, int offset) {
        return GLushort(topCenter + 2 + 4 * (segment % Segments) + offset);
    };
    for (int i = 0; i < Segments; ++i) {
        const int next = i + 1;
        indices.insert(indices.end(), {
            topCenter, rim(next, 0), rim(i, 0),
            bottomCenter, rim(i, 1), rim(next, 1),
            rim(i, 2), rim(next, 2), rim(i, 3),
            rim(i, 3), rim(next, 2), rim(next, 3),
        });
    }
}

} // namespace

bool SceneRenderer::initialize()
{
    QOpenGLContext *context = QOpenGLContext::currentContext();
    if (!context || context->isOpenGLES() || context->format().profile() != QSurfaceFormat::CoreProfile ||
        !initializeOpenGLFunctions()) {
        qCritical() << "Orbital Courier requires a current desktop OpenGL 3.3 core context.";
        return false;
    }

    if (!m_program.addShaderFromSourceFile(QOpenGLShader::Vertex, ":/shaders/scene.vert") ||
        !m_program.addShaderFromSourceFile(QOpenGLShader::Fragment, ":/shaders/scene.frag") ||
        !m_program.link() || !m_program.bind()) {
        qCritical() << "Could not build the scene shaders:" << m_program.log();
        return false;
    }

    std::vector<Vertex> vertices(std::begin(CubeVertices), std::end(CubeVertices));
    std::vector<GLushort> indices(std::begin(CubeIndices), std::end(CubeIndices));
    const int cubeIndexCount = int(indices.size());
    appendCylinder(vertices, indices);
    m_cube = {0, cubeIndexCount};
    m_cylinder = {cubeIndexCount, int(indices.size()) - cubeIndexCount};

    if (!m_vao.create() || !m_vertices.create() || !m_indices.create()) {
        qCritical() << "Could not create the scene buffers.";
        return false;
    }
    QOpenGLVertexArrayObject::Binder bindArray(&m_vao);
    if (!m_vertices.bind() || !m_indices.bind()) {
        qCritical() << "Could not bind the scene buffers.";
        return false;
    }
    m_vertices.allocate(vertices.data(), int(vertices.size() * sizeof(Vertex)));
    m_indices.allocate(indices.data(), int(indices.size() * sizeof(GLushort)));
    m_program.setAttributeBuffer(0, GL_FLOAT, offsetof(Vertex, position), 3, sizeof(Vertex));
    m_program.setAttributeBuffer(1, GL_FLOAT, offsetof(Vertex, normal), 3, sizeof(Vertex));
    m_program.enableAttributeArray(0);
    m_program.enableAttributeArray(1);
    // The element buffer stays bound to this VAO for subsequent draws.
    m_vertices.release();
    m_program.release();
    return true;
}

void SceneRenderer::draw(const QSize &pixels, const GameState &state, CameraMode cameraMode)
{
    if (pixels.isEmpty()) {
        return;
    }

    glViewport(0, 0, pixels.width(), pixels.height());
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glClearColor(0.026f, 0.035f, 0.060f, 1.0f);
    glClearDepth(1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    const auto ship = state.playerPosition();
    const bool followsShip = cameraMode == CameraMode::FollowShip;
    const QVector3D cameraTarget = followsShip ? QVector3D(ship.x, 0.42f, ship.z) : QVector3D();
    // Both views look down the same axis. The follow view halves the distance to its target.
    const QVector3D cameraOffset(0.0f, 15.0f, 11.0f);
    const QVector3D cameraPosition = cameraTarget + (followsShip ? 0.5f : 1.0f) * cameraOffset;
    QMatrix4x4 view;
    view.lookAt(cameraPosition, cameraTarget, {0, 1, 0});

    const float aspect = float(pixels.width()) / pixels.height();
    // Widen the vertical field of view in portrait so the horizontal view is not cropped.
    const float halfFov = qAtan(qTan(qDegreesToRadians(24.0f)) / std::min(aspect, 1.0f));
    QMatrix4x4 projection;
    projection.perspective(qRadiansToDegrees(2 * halfFov), aspect, 0.1f, 60.0f);

    QOpenGLVertexArrayObject::Binder bindArray(&m_vao);
    if (!m_program.bind()) {
        return;
    }
    m_program.setUniformValue("viewProjection", projection * view);
    m_program.setUniformValue("cameraPosition", cameraPosition);
    m_program.setUniformValue("lightPosition", QVector3D(4, 10, 5));

    constexpr float halfArena = GameState::ArenaHalfExtent;
    constexpr float arena = 2 * halfArena;
    drawObject(m_cube, {0, -0.10f, 0}, {arena, 0.20f, arena}, {0.10f, 0.13f, 0.18f}, true);

    const QVector3D railColor(0.22f, 0.28f, 0.35f);
    for (const float side : {-halfArena, halfArena}) {
        drawObject(m_cube, {side, 0.07f, 0}, {0.12f, 0.14f, arena}, railColor);
        drawObject(m_cube, {0, 0.07f, side}, {arena, 0.14f, 0.12f}, railColor);
    }

    const auto &collected = state.collectedCargo();
    const bool dockReady = std::all_of(collected.begin(), collected.end(), [](bool item) { return item; });
    const QVector3D dockColor = dockReady ? QVector3D(0.25f, 0.92f, 0.46f) : QVector3D(0.61f, 0.28f, 0.92f);
    const auto dock = state.dockPosition();
    constexpr float dockDiameter = 2 * GameState::DockRadius;
    drawObject(m_cylinder, {dock.x, 0.05f, dock.z}, {dockDiameter, 0.10f, dockDiameter}, dockColor);

    for (const auto &hazard : state.hazards()) {
        const float diameter = 2 * hazard.radius;
        drawObject(m_cylinder, {hazard.position.x, 0.19f, hazard.position.z},
                   {diameter, 0.38f, diameter}, {0.92f, 0.12f, 0.16f});
    }

    const auto &cargo = state.cargoPositions();
    for (std::size_t i = 0; i < cargo.size(); ++i) {
        if (!collected[i]) {
            drawObject(m_cube, {cargo[i].x, 0.33f, cargo[i].z}, {0.52f, 0.55f, 0.52f}, {1.0f, 0.72f, 0.10f});
        }
    }

    constexpr float shipDiameter = 2 * GameState::PlayerRadius;
    drawObject(m_cube, {ship.x, 0.42f, ship.z}, {shipDiameter, 0.40f, shipDiameter}, {0.12f, 0.76f, 0.98f});
    drawObject(m_cube, {ship.x, 0.68f, ship.z - 0.12f}, {0.34f, 0.21f, 0.39f}, {0.61f, 0.89f, 0.96f});
    m_program.release();
}

void SceneRenderer::drawObject(IndexRange mesh, const QVector3D &position, const QVector3D &size,
                               const QVector3D &color, bool floorGrid)
{
    QMatrix4x4 model;
    model.translate(position);
    model.scale(size);
    m_program.setUniformValue("model", model);
    m_program.setUniformValue("normalMatrix", model.normalMatrix());
    m_program.setUniformValue("baseColor", color);
    m_program.setUniformValue("floorGrid", floorGrid ? 1 : 0);

    const quintptr byteOffset = quintptr(mesh.first) * sizeof(GLushort);
    glDrawElements(GL_TRIANGLES, mesh.count, GL_UNSIGNED_SHORT, reinterpret_cast<const void *>(byteOffset));
}
