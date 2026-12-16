#include <QColor>
#include <QDebug>
#include <QGuiApplication>
#include <QImage>
#include <QKeyEvent>
#include <QMatrix4x4>
#include <QOffscreenSurface>
#include <QOpenGLBuffer>
#include <QOpenGLContext>
#include <QOpenGLFramebufferObject>
#include <QOpenGLFunctions>
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLWindow>
#include <QSurfaceFormat>
#include <QTimer>
#include <QVector3D>

#include <cmath>
#include <cstdlib>
#include <memory>
#include <utility>

namespace {

enum class Pose { Overlap, Shifted, NearClipped };

const QVector3D Background(0.06f, 0.075f, 0.11f);
const QVector3D Cyan(0.20f, 0.82f, 0.81f);
const QVector3D Amber(0.96f, 0.57f, 0.20f);

class TransformScene : protected QOpenGLFunctions_3_3_Core
{
public:
    bool initialize()
    {
        auto *context = QOpenGLContext::currentContext();
        if (!context || context->isOpenGLES() || context->format().profile() != QSurfaceFormat::CoreProfile ||
            !initializeOpenGLFunctions()) {
            qCritical() << "Desktop OpenGL 3.3 core is required.";
            return false;
        }

        if (!m_program.addShaderFromSourceFile(QOpenGLShader::Vertex, ":/shaders/transforms.vert") ||
            !m_program.addShaderFromSourceFile(QOpenGLShader::Fragment, ":/shaders/transforms.frag") ||
            !m_program.link() || !m_program.bind()) {
            qCritical() << "Shader program failed:" << m_program.log();
            return false;
        }

        // Two triangles make one square in local XY coordinates.
        constexpr GLfloat vertices[] = {
            -0.70f, -0.70f, 0, 0.70f, -0.70f, 0, 0.70f, 0.70f, 0,
            -0.70f, -0.70f, 0, 0.70f,  0.70f, 0, -0.70f, 0.70f, 0,
        };
        if (!m_vao.create() || !m_vbo.create()) {
            qCritical() << "Could not create the vertex array and buffer.";
            return false;
        }
        QOpenGLVertexArrayObject::Binder bindArray(&m_vao);
        if (!m_vbo.bind()) {
            qCritical() << "Could not bind the vertex buffer.";
            return false;
        }
        m_vbo.allocate(vertices, sizeof(vertices));
        m_program.setAttributeBuffer(0, GL_FLOAT, 0, 3);
        m_program.enableAttributeArray(0);
        m_vbo.release();
        m_program.release();
        return true;
    }

    void draw(const QSize &pixels, Pose pose, bool depthTest)
    {
        glViewport(0, 0, pixels.width(), pixels.height());
        if (depthTest) {
            glEnable(GL_DEPTH_TEST);
        } else {
            glDisable(GL_DEPTH_TEST);
        }
        glDepthFunc(GL_LESS);
        glClearColor(Background.x(), Background.y(), Background.z(), 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        QMatrix4x4 view;
        view.lookAt({0, 0, 3.8f}, {0, 0, 0}, {0, 1, 0});

        QMatrix4x4 projection;
        projection.perspective(45.0f, float(pixels.width()) / pixels.height(), 0.20f, 12.0f);

        QOpenGLVertexArrayObject::Binder bindArray(&m_vao);
        if (!m_program.bind()) {
            return;
        }
        m_program.setUniformValue("view", view);
        m_program.setUniformValue("projection", projection);

        QMatrix4x4 nearModel;
        switch (pose) {
        case Pose::Overlap:
            nearModel.translate(0.35f, 0, 0.55f);
            break;
        case Pose::Shifted:
            nearModel.translate(0.97f, 0.30f, 0.55f);
            nearModel.rotate(28.0f, 0, 0, 1);
            break;
        case Pose::NearClipped:
            nearModel.translate(0.0f, 0, 3.7f);
            break;
        }
        drawSquare(nearModel, Cyan);

        QMatrix4x4 farModel;
        farModel.translate(-0.25f, 0, -0.65f);
        drawSquare(farModel, Amber);
        m_program.release();
    }

private:
    void drawSquare(const QMatrix4x4 &model, const QVector3D &color)
    {
        m_program.setUniformValue("model", model);
        m_program.setUniformValue("squareColor", color);
        glDrawArrays(GL_TRIANGLES, 0, 6);
    }

    QOpenGLShaderProgram m_program;
    QOpenGLVertexArrayObject m_vao;
    QOpenGLBuffer m_vbo;
};

class TransformWindow : public QOpenGLWindow
{
public:
    ~TransformWindow() override
    {
        if (m_scene) {
            makeCurrent();
            m_scene.reset();
            doneCurrent();
        }
    }

protected:
    void initializeGL() override
    {
        auto scene = std::make_unique<TransformScene>();
        if (scene->initialize()) {
            m_scene = std::move(scene);
        } else {
            QTimer::singleShot(0, qApp, [] { QCoreApplication::exit(EXIT_FAILURE); });
        }
    }

    void paintGL() override
    {
        const QSize pixels = size() * devicePixelRatio();
        if (m_scene && !pixels.isEmpty()) {
            m_scene->draw(pixels, m_pose, m_depthTest);
        }
    }

    void keyPressEvent(QKeyEvent *event) override
    {
        switch (event->key()) {
        case Qt::Key_1: m_pose = Pose::Overlap; break;
        case Qt::Key_2: m_pose = Pose::Shifted; break;
        case Qt::Key_3: m_pose = Pose::NearClipped; break;
        case Qt::Key_D: m_depthTest = !m_depthTest; break;
        default:
            QOpenGLWindow::keyPressEvent(event);
            return;
        }
        update();
    }

private:
    std::unique_ptr<TransformScene> m_scene;
    Pose m_pose = Pose::Overlap;
    bool m_depthTest = true;
};

bool matches(const QImage &frame, const QPoint &point, const QVector3D &expected)
{
    if (frame.isNull()) {
        return false;
    }
    const QColor color = frame.pixelColor(point);
    constexpr float tolerance = 2.0f / 255.0f;
    return std::abs(color.redF() - expected.x()) <= tolerance &&
           std::abs(color.greenF() - expected.y()) <= tolerance &&
           std::abs(color.blueF() - expected.z()) <= tolerance;
}

bool checkFrames(const QSurfaceFormat &requested, const QString &imagePath)
{
    QOpenGLContext context;
    context.setFormat(requested);
    if (!context.create()) {
        qCritical() << "Could not create an OpenGL context.";
        return false;
    }
    QOffscreenSurface surface;
    surface.setFormat(context.format());
    surface.create();
    if (!surface.isValid() || !context.makeCurrent(&surface)) {
        qCritical() << "Could not activate the offscreen surface.";
        return false;
    }

    const QSize size(256, 256);
    QOpenGLFramebufferObject frame(size, QOpenGLFramebufferObject::Depth, GL_TEXTURE_2D, GL_RGBA8);
    TransformScene scene;
    if (!frame.isValid() || !scene.initialize()) {
        qCritical() << "Could not initialize the offscreen test.";
        return false;
    }
    const auto render = [&](Pose pose, bool depthTest) -> QImage {
        if (!frame.bind()) {
            return {};
        }
        scene.draw(size, pose, depthTest);
        const QImage image = frame.toImage();
        return context.functions()->glGetError() == GL_NO_ERROR ? image : QImage();
    };

    const QImage overlap = render(Pose::Overlap, true);
    const QImage withoutDepth = render(Pose::Overlap, false);
    const QImage shifted = render(Pose::Shifted, true);
    const QImage clipped = render(Pose::NearClipped, true);
    const QPoint center(128, 128);
    const QPoint nearOnly(205, 128);
    const QPoint rotatedCorner(233, 28);
    if (!matches(overlap, center, Cyan) || !matches(withoutDepth, center, Amber) ||
        !matches(shifted, center, Amber) || !matches(shifted, rotatedCorner, Cyan) ||
        !matches(overlap, rotatedCorner, Background) || !matches(overlap, nearOnly, Cyan) ||
        !matches(clipped, nearOnly, Background) || !matches(clipped, center, Amber)) {
        qCritical() << "Pixel check failed for depth, model transform or near clipping.";
        return false;
    }
    if (!imagePath.isEmpty() && !overlap.save(imagePath)) {
        qCritical() << "Could not save" << imagePath;
        return false;
    }

    qInfo() << "Qt" << qVersion() << "OpenGL" << context.format().version()
            << "core: depth, model transform and near clipping pixel checks passed.";
    return true;
}

} // namespace

int main(int argc, char **argv)
{
    QSurfaceFormat requested;
    requested.setRenderableType(QSurfaceFormat::OpenGL);
    requested.setVersion(3, 3);
    requested.setProfile(QSurfaceFormat::CoreProfile);
    requested.setDepthBufferSize(24);
    QSurfaceFormat::setDefaultFormat(requested);

    QGuiApplication app(argc, argv);
    const QStringList args = app.arguments();
    if (args.value(1) == "--self-test") {
        return checkFrames(requested, args.value(2)) ? EXIT_SUCCESS : EXIT_FAILURE;
    }

    TransformWindow window;
    window.setTitle("Transforms | 1 Overlap | 2 Move and rotate | 3 Near clipping | D Toggle depth");
    window.resize(640, 480);
    window.show();
    return app.exec();
}
