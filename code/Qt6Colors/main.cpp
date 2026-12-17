#include <QColor>
#include <QDebug>
#include <QGuiApplication>
#include <QImage>
#include <QKeyEvent>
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
#include <QVector2D>
#include <QVector3D>
#include <array>
#include <cstdlib>
#include <memory>

class ColorScene : protected QOpenGLFunctions_3_3_Core
{
public:
    bool initialize()
    {
        const auto format = QOpenGLContext::currentContext()->format();
        if (format.renderableType() != QSurfaceFormat::OpenGL ||
            format.profile() != QSurfaceFormat::CoreProfile || !initializeOpenGLFunctions()) {
            qCritical() << "Desktop OpenGL 3.3 core required:" << format;
            return false;
        }
        if (!setupProgram(m_surface, ":/surface.frag") || !setupProgram(m_lamp, ":/lamp.frag"))
            return false;

        constexpr GLfloat vertices[] = {-1,-1, 1,-1, 1,1, -1,-1, 1,1, -1,1};
        if (!m_vao.create() || !m_vbo.create()) return false;
        QOpenGLVertexArrayObject::Binder binder(&m_vao);
        if (!m_vbo.bind()) return false;
        m_vbo.allocate(vertices, sizeof(vertices));
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(GLfloat), nullptr);
        glEnableVertexAttribArray(0);
        m_vbo.release();
        return true;
    }

    void draw(const QSize &size, int mode)
    {
        const std::array<QVector3D, 3> lights = {
            QVector3D(1.0f, 1.0f, 1.0f), QVector3D(0.0f, 1.0f, 0.0f),
            QVector3D(0.2f, 0.4f, 1.0f)};
        const QVector3D light = lights.at(mode);
        glViewport(0, 0, size.width(), size.height());
        glClearColor(0.05f, 0.06f, 0.09f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        QOpenGLVertexArrayObject::Binder binder(&m_vao);
        m_surface.bind();
        m_surface.setUniformValue("scale", QVector2D(0.5f, 0.5f));
        m_surface.setUniformValue("offset", QVector2D(-0.25f, -0.15f));
        m_surface.setUniformValue("objectColor", QVector3D(0.8f, 0.5f, 0.3f));
        m_surface.setUniformValue("lightColor", light);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        m_surface.release();
        m_lamp.bind();
        m_lamp.setUniformValue("scale", QVector2D(0.13f, 0.13f));
        m_lamp.setUniformValue("offset", QVector2D(0.65f, 0.60f));
        m_lamp.setUniformValue("lightColor", light);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        m_lamp.release();
    }

private:
    bool setupProgram(QOpenGLShaderProgram &program, const char *fragment)
    {
        if (!program.addShaderFromSourceFile(QOpenGLShader::Vertex, ":/scene.vert") ||
            !program.addShaderFromSourceFile(QOpenGLShader::Fragment, fragment) || !program.link()) {
            qCritical() << "Shader error:" << program.log();
            return false;
        }
        return true;
    }
    QOpenGLShaderProgram m_surface, m_lamp;
    QOpenGLVertexArrayObject m_vao;
    QOpenGLBuffer m_vbo;
};

class ColorWindow : public QOpenGLWindow
{
public:
    ~ColorWindow() override
    {
        if (m_scene) { makeCurrent(); m_scene.reset(); doneCurrent(); }
    }
protected:
    void initializeGL() override
    {
        auto scene = std::make_unique<ColorScene>();
        if (!scene->initialize()) {
            QTimer::singleShot(0, qApp, [] { QCoreApplication::exit(EXIT_FAILURE); });
            return;
        }
        m_scene = std::move(scene);
    }
    void paintGL() override
    {
        QSize pixels = size() * devicePixelRatio();
        if (m_scene && !pixels.isEmpty()) m_scene->draw(pixels, m_mode);
    }
    void keyPressEvent(QKeyEvent *event) override
    {
        if (event->key() >= Qt::Key_1 && event->key() <= Qt::Key_3) {
            m_mode = event->key() - Qt::Key_1;
            update();
        } else QOpenGLWindow::keyPressEvent(event);
    }
private:
    std::unique_ptr<ColorScene> m_scene;
    int m_mode = 0;
};

bool selfTest(const QSurfaceFormat &format, const QString &imagePath)
{
    QOpenGLContext context;
    context.setFormat(format);
    if (!context.create()) return false;
    QOffscreenSurface surface;
    surface.setFormat(context.format());
    surface.create();
    if (!surface.isValid() || !context.makeCurrent(&surface)) return false;
    QOpenGLFramebufferObject frame(QSize(256, 256), QOpenGLFramebufferObject::NoAttachment,
                                   GL_TEXTURE_2D, GL_RGBA8);
    ColorScene scene;
    if (!frame.isValid() || !scene.initialize()) return false;
    const std::array<QColor, 3> expectedSurface = {QColor(204,128,77), QColor(0,128,0), QColor(41,51,77)};
    const std::array<QColor, 3> expectedLamp = {QColor(255,255,255), QColor(0,255,0), QColor(51,102,255)};
    const auto close = [](const QColor &a, const QColor &b) {
        return qAbs(a.red()-b.red()) <= 2 && qAbs(a.green()-b.green()) <= 2 && qAbs(a.blue()-b.blue()) <= 2;
    };
    for (int mode = 0; mode < 3; ++mode) {
        if (!frame.bind()) return false;
        scene.draw(frame.size(), mode);
        const QImage image = frame.toImage();
        const QColor object = image.pixelColor(96, 147);
        const QColor lamp = image.pixelColor(211, 51);
        if (image.isNull() || context.functions()->glGetError() != GL_NO_ERROR ||
            !close(object, expectedSurface[mode]) || !close(lamp, expectedLamp[mode])) {
            qCritical() << "Mode" << mode + 1 << "failed:" << object << lamp;
            return false;
        }
        if (mode == 0 && !imagePath.isEmpty() && !image.save(imagePath)) return false;
    }
    qInfo() << "All three surface and light colors passed on Qt" << qVersion()
            << "OpenGL" << context.format().version();
    return true;
}

int main(int argc, char **argv)
{
    QSurfaceFormat format;
    format.setRenderableType(QSurfaceFormat::OpenGL);
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    QSurfaceFormat::setDefaultFormat(format);
    QGuiApplication app(argc, argv);
    const auto args = app.arguments();
    if (args.value(1) == "--self-test") return selfTest(format, args.value(2)) ? EXIT_SUCCESS : EXIT_FAILURE;
    ColorWindow window;
    window.setTitle("Colors | 1 white | 2 green | 3 blue light");
    window.resize(640, 480);
    window.show();
    return app.exec();
}
