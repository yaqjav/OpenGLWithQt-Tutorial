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

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <memory>

class LightingScene : protected QOpenGLFunctions_3_3_Core
{
public:
    bool initialize()
    {
        const QSurfaceFormat actual = QOpenGLContext::currentContext()->format();
        if (actual.renderableType() != QSurfaceFormat::OpenGL ||
            actual.profile() != QSurfaceFormat::CoreProfile || !initializeOpenGLFunctions()) {
            qCritical() << "Desktop OpenGL 3.3 core is required. Actual format:" << actual;
            return false;
        }

        if (!m_program.addShaderFromSourceFile(QOpenGLShader::Vertex, ":/shaders/lighting.vert") ||
            !m_program.addShaderFromSourceFile(QOpenGLShader::Fragment, ":/shaders/lighting.frag") ||
            !m_program.link() || !m_program.bind()) {
            qCritical() << "Shader program failed:" << m_program.log();
            return false;
        }

        // Two triangles in the XY plane. Each vertex stores a position and a +Z normal.
        constexpr GLfloat vertices[] = {
            -1, -1, 0,    0, 0, 1,
             1, -1, 0,    0, 0, 1,
             1,  1, 0,    0, 0, 1,
            -1, -1, 0,    0, 0, 1,
             1,  1, 0,    0, 0, 1,
            -1,  1, 0,    0, 0, 1,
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
        m_program.setAttributeBuffer(0, GL_FLOAT, 0, 3, 6 * sizeof(GLfloat));
        m_program.setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(GLfloat), 3, 6 * sizeof(GLfloat));
        m_program.enableAttributeArray(0);
        m_program.enableAttributeArray(1);
        m_vbo.release();
        m_program.release();
        return true;
    }

    void draw(const QSize &pixels, int mode)
    {
        glViewport(0, 0, pixels.width(), pixels.height());
        glClearColor(0.06f, 0.07f, 0.09f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        const QVector3D cameraPosition(0.0f, 0.0f, 3.0f);
        QMatrix4x4 view;
        view.lookAt(cameraPosition, QVector3D(0.0f, 0.0f, 0.0f), QVector3D(0.0f, 1.0f, 0.0f));
        QMatrix4x4 projection;
        projection.perspective(45.0f, float(pixels.width()) / pixels.height(), 0.1f, 10.0f);

        QOpenGLVertexArrayObject::Binder bindArray(&m_vao);
        m_program.bind();
        m_program.setUniformValue("mvp", projection * view);
        m_program.setUniformValue("cameraPosition", cameraPosition);
        m_program.setUniformValue("lightPosition", QVector3D(0.25f, 0.30f, 2.0f));
        m_program.setUniformValue("baseColor", QVector3D(0.16f, 0.42f, 0.65f));
        m_program.setUniformValue("mode", mode);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        m_program.release();
    }

private:
    QOpenGLShaderProgram m_program;
    QOpenGLVertexArrayObject m_vao;
    QOpenGLBuffer m_vbo;
};

class LightingWindow : public QOpenGLWindow
{
public:
    ~LightingWindow() override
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
        auto scene = std::make_unique<LightingScene>();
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
            m_scene->draw(pixels, m_mode);
        }
    }

    void keyPressEvent(QKeyEvent *event) override
    {
        if (event->key() >= Qt::Key_1 && event->key() <= Qt::Key_4) {
            m_mode = event->key() - Qt::Key_1 + 1;
            update();
        } else {
            QOpenGLWindow::keyPressEvent(event);
        }
    }

private:
    std::unique_ptr<LightingScene> m_scene;
    int m_mode = 4;
};

// Render the same four modes into a texture-backed framebuffer, without showing a window.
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
    QOpenGLFramebufferObject frame(size, QOpenGLFramebufferObject::NoAttachment,
                                   GL_TEXTURE_2D, GL_RGBA8);
    LightingScene scene;
    if (!frame.isValid() || !scene.initialize()) {
        qCritical() << "Could not initialize the offscreen test.";
        return false;
    }

    std::array<QImage, 4> images;
    for (int mode = 1; mode <= 4; ++mode) {
        if (!frame.bind()) {
            qCritical() << "Could not bind the test framebuffer.";
            return false;
        }
        scene.draw(size, mode);
        images[mode - 1] = frame.toImage();
        if (images[mode - 1].isNull() || context.functions()->glGetError() != GL_NO_ERROR) {
            qCritical() << "Rendering failed in mode" << mode;
            return false;
        }
    }

    const QPoint center(128, 128);
    const QPoint edge(32, 128);
    const QColor ambient = images[0].pixelColor(center);
    const QColor diffuse = images[1].pixelColor(center);
    const QColor specular = images[2].pixelColor(center);
    const QColor combined = images[3].pixelColor(center);
    const auto channelMatches = [](int actual, int a, int d, int s) {
        return std::abs(actual - std::min(a + d + s, 255)) <= 3;
    };
    const bool correct = ambient.blue() > ambient.red() + 10 &&
                         ambient == images[0].pixelColor(edge) &&
                         diffuse.blue() > images[1].pixelColor(edge).blue() + 10 &&
                         specular.red() > images[2].pixelColor(edge).red() + 25 &&
                         std::abs(specular.red() - specular.blue()) <= 1 &&
                         channelMatches(combined.red(), ambient.red(), diffuse.red(), specular.red()) &&
                         channelMatches(combined.green(), ambient.green(), diffuse.green(), specular.green()) &&
                         channelMatches(combined.blue(), ambient.blue(), diffuse.blue(), specular.blue()) &&
                         combined.blue() > images[3].pixelColor(4, 4).blue() + 40;
    if (!correct) {
        qCritical() << "Lighting check failed. Center pixels:" << ambient << diffuse << specular << combined;
        return false;
    }
    if (!imagePath.isEmpty() && !images[3].save(imagePath)) {
        qCritical() << "Could not save" << imagePath;
        return false;
    }

    qInfo() << "Qt" << qVersion() << "OpenGL" << context.format().version()
            << "core: ambient, diffuse, specular and combined pixel checks passed.";
    return true;
}

int main(int argc, char **argv)
{
    QSurfaceFormat requested;
    requested.setRenderableType(QSurfaceFormat::OpenGL);
    requested.setVersion(3, 3);
    requested.setProfile(QSurfaceFormat::CoreProfile);
    QSurfaceFormat::setDefaultFormat(requested);

    QGuiApplication app(argc, argv);
    const QStringList args = app.arguments();
    if (args.value(1) == "--self-test") {
        return checkFrames(requested, args.value(2)) ? EXIT_SUCCESS : EXIT_FAILURE;
    }

    LightingWindow window;
    window.setTitle("Phong lighting | 1 Ambient | 2 Diffuse | 3 Specular | 4 Combined");
    window.resize(640, 480);
    window.show();
    return app.exec();
}
