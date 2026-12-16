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
#include <QOpenGLTexture>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLWindow>
#include <QSurfaceFormat>
#include <QTimer>

#include <array>
#include <cstdlib>
#include <memory>

namespace {

QImage makeTextureImage()
{
    QImage image(2, 2, QImage::Format_RGBA8888);
    image.setPixelColor(0, 0, QColor(229, 68, 64));  // top left: red
    image.setPixelColor(1, 0, QColor(56, 103, 230));  // top right: blue
    image.setPixelColor(0, 1, QColor(244, 162, 58)); // bottom left: orange
    image.setPixelColor(1, 1, QColor(57, 175, 113)); // bottom right: green
    return image;
}

class TexturedQuad : protected QOpenGLFunctions_3_3_Core {
public:
    bool initialize()
    {
        const QSurfaceFormat actual = QOpenGLContext::currentContext()->format();
        if (actual.renderableType() != QSurfaceFormat::OpenGL ||
            actual.profile() != QSurfaceFormat::CoreProfile || !initializeOpenGLFunctions()) {
            qCritical() << "Desktop OpenGL 3.3 core is required. Actual format:" << actual;
            return false;
        }

        if (!m_program.addShaderFromSourceFile(QOpenGLShader::Vertex, ":/shaders/texture.vert") ||
            !m_program.addShaderFromSourceFile(QOpenGLShader::Fragment, ":/shaders/texture.frag") ||
            !m_program.link() || !m_program.bind()) {
            qCritical() << "Shader program failed:" << m_program.log();
            return false;
        }
        m_program.setUniformValue("surfaceTexture", 0); // Sample texture unit 0.

        // Triangle strip. Each vertex packs (x, y, u, v) into four floats.
        constexpr GLfloat vertices[] = {
            -0.75f, -0.75f, 0.0f, 0.0f,
             0.75f, -0.75f, 1.0f, 0.0f,
            -0.75f,  0.75f, 0.0f, 1.0f,
             0.75f,  0.75f, 1.0f, 1.0f,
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
        constexpr int stride = 4 * sizeof(GLfloat);
        m_program.setAttributeBuffer(0, GL_FLOAT, 0, 2, stride);
        m_program.setAttributeBuffer(1, GL_FLOAT, 2 * sizeof(GLfloat), 2, stride);
        m_program.enableAttributeArray(0);
        m_program.enableAttributeArray(1);
        m_vbo.release();
        m_program.release();

        m_texture.setData(makeTextureImage(), QOpenGLTexture::DontGenerateMipMaps);
        m_texture.setMinMagFilters(QOpenGLTexture::Nearest, QOpenGLTexture::Nearest);
        m_texture.setWrapMode(QOpenGLTexture::ClampToEdge);
        if (!m_texture.isCreated() || glGetError() != GL_NO_ERROR) {
            qCritical() << "Could not upload the procedural texture.";
            return false;
        }
        return true;
    }

    void draw(const QSize &pixels, bool flipU)
    {
        glViewport(0, 0, pixels.width(), pixels.height());
        glClearColor(20.0f / 255.0f, 24.0f / 255.0f, 31.0f / 255.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        QOpenGLVertexArrayObject::Binder bindArray(&m_vao);
        m_program.bind();
        m_program.setUniformValue("flipU", int(flipU));
        m_texture.bind(0);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        m_texture.release(0);
        m_program.release();
    }

private:
    QOpenGLShaderProgram m_program;
    QOpenGLVertexArrayObject m_vao;
    QOpenGLBuffer m_vbo;
    QOpenGLTexture m_texture{QOpenGLTexture::Target2D};
};

class TextureWindow : public QOpenGLWindow {
public:
    ~TextureWindow() override
    {
        if (m_quad) {
            makeCurrent();
            m_quad.reset();
            doneCurrent();
        }
    }

protected:
    void initializeGL() override
    {
        auto quad = std::make_unique<TexturedQuad>();
        if (quad->initialize()) {
            m_quad = std::move(quad);
        } else {
            QTimer::singleShot(0, qApp, [] { QCoreApplication::exit(EXIT_FAILURE); });
        }
    }

    void paintGL() override
    {
        const QSize pixels = size() * devicePixelRatio();
        if (m_quad && !pixels.isEmpty())
            m_quad->draw(pixels, m_flipU);
    }

    void keyPressEvent(QKeyEvent *event) override
    {
        if (event->key() == Qt::Key_F) {
            if (!event->isAutoRepeat()) {
                m_flipU = !m_flipU;
                update();
            }
            return;
        }
        QOpenGLWindow::keyPressEvent(event);
    }

private:
    std::unique_ptr<TexturedQuad> m_quad;
    bool m_flipU = false;
};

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

    const QSize size(96, 96);
    QOpenGLFramebufferObject frame(size, QOpenGLFramebufferObject::NoAttachment,
                                   GL_TEXTURE_2D, GL_RGBA8);
    TexturedQuad quad;
    if (!frame.isValid() || !quad.initialize()) {
        qCritical() << "Could not initialize the texture test.";
        return false;
    }

    const std::array<QPoint, 4> probes{{{24, 24}, {72, 24}, {24, 72}, {72, 72}}};
    const std::array<QColor, 4> expected{{QColor(229, 68, 64), QColor(56, 103, 230),
                                         QColor(244, 162, 58), QColor(57, 175, 113)}};
    for (bool flipU : {false, true}) {
        if (!frame.bind()) {
            qCritical() << "Could not bind the test framebuffer.";
            return false;
        }
        quad.draw(size, flipU);
        const QImage image = frame.toImage();
        if (image.isNull() || context.functions()->glGetError() != GL_NO_ERROR) {
            qCritical() << "Texture rendering failed. flipU:" << flipU;
            return false;
        }
        for (std::size_t i = 0; i < probes.size(); ++i) {
            const QColor expectedColor = expected[flipU ? (i ^ 1U) : i];
            const QColor result = image.pixelColor(probes[i]);
            if (result != expectedColor) {
                qCritical() << "Unexpected texture color at" << probes[i] << "flipU:" << flipU
                            << "expected" << expectedColor.name() << "received" << result.name();
                return false;
            }
        }
        if (image.pixelColor(4, 4) != QColor(20, 24, 31)) {
            qCritical() << "The area outside the quad should retain the background color.";
            return false;
        }
        if (!flipU && !imagePath.isEmpty() && !image.save(imagePath)) {
            qCritical() << "Could not save" << imagePath;
            return false;
        }
    }

    qInfo() << "Qt" << qVersion() << "OpenGL" << context.format().version()
            << "core: four texels and background matched in both orientations.";
    return true;
}

} // namespace

int main(int argc, char **argv)
{
    QSurfaceFormat requested;
    requested.setRenderableType(QSurfaceFormat::OpenGL);
    requested.setVersion(3, 3);
    requested.setProfile(QSurfaceFormat::CoreProfile);
    QSurfaceFormat::setDefaultFormat(requested);

    QGuiApplication app(argc, argv);
    const QStringList args = app.arguments();
    if (args.value(1) == "--self-test")
        return checkFrames(requested, args.value(2)) ? EXIT_SUCCESS : EXIT_FAILURE;

    TextureWindow window;
    window.setTitle("Textures | F: flip horizontally");
    window.resize(640, 480);
    window.show();
    return app.exec();
}
