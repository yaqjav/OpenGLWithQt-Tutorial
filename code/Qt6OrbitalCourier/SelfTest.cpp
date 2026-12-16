#include "SelfTest.h"

#include "GameState.h"
#include "SceneRenderer.h"

#include <QColor>
#include <QDebug>
#include <QImage>
#include <QOffscreenSurface>
#include <QOpenGLContext>
#include <QOpenGLFramebufferObject>
#include <QOpenGLFunctions>
#include <QSurfaceFormat>

namespace {

bool checkSimulation(GameState &finished)
{
    // Take the four clear paths around the outer edge of the floor.
    constexpr GameState::Point directions[] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};
    for (const auto direction : directions)
        for (int step = 0; step < 46; ++step)
            finished.advance(direction.x, direction.z, 0.05f);

    GameState collision;
    for (int step = 0; step < 40; ++step)
        collision.advance(1.0f, -1.0f, 0.05f);
    const auto stopped = collision.playerPosition();
    collision.advance(-1.0f, 0, 0.05f);
    const auto afterLoss = collision.playerPosition();
    const bool lostAndStopped = collision.phase() == GameState::Phase::Lost &&
                               stopped.x == afterLoss.x && stopped.z == afterLoss.z;
    collision.reset();
    return finished.cargoCount() == 3 && finished.phase() == GameState::Phase::Won &&
           lostAndStopped && collision.phase() == GameState::Phase::Playing &&
           collision.cargoCount() == 0;
}

struct ColorGroups {
    int yellow = 0;
    int red = 0;
    int cyan = 0;
};

ColorGroups countColors(const QImage &frame)
{
    ColorGroups groups;
    for (int y = 0; y < frame.height(); ++y) {
        for (int x = 0; x < frame.width(); ++x) {
            const auto pixel = frame.pixelColor(x, y);
            const auto r = pixel.red(), g = pixel.green(), b = pixel.blue();
            groups.yellow += r >= 90 && g >= 70 && r > b + 35 && g > b + 30;
            groups.red += r >= 75 && r > g + 35 && r > b + 30;
            groups.cyan += g >= 85 && b >= 85 && g > r + 30 && b > r + 30;
        }
    }
    return groups;
}

} // namespace

bool checkCourier(const QSurfaceFormat &format, const QString &imagePath)
{
    GameState finished;
    if (!checkSimulation(finished)) {
        qCritical() << "Courier state check failed (delivery, collision or reset).";
        return false;
    }

    QOpenGLContext context;
    context.setFormat(format);
    if (!context.create()) {
        qCritical() << "Could not create an OpenGL context.";
        return false;
    }
    QOffscreenSurface surface;
    surface.setFormat(context.format());
    surface.create();
    if (!surface.isValid() || !context.makeCurrent(&surface)) {
        qCritical() << "Could not make the offscreen OpenGL surface current.";
        return false;
    }

    const QSize pixels(640, 480);
    QOpenGLFramebufferObject fbo(pixels, QOpenGLFramebufferObject::Depth, GL_TEXTURE_2D, GL_RGBA8);
    SceneRenderer renderer;
    if (!fbo.isValid() || !renderer.initialize()) {
        qCritical() << "Could not initialize the courier framebuffer or shaders.";
        return false;
    }
    const auto drawFrame = [&](const GameState &state, SceneRenderer::CameraMode camera) {
        if (!fbo.bind())
            return QImage();
        renderer.draw(pixels, state, camera);
        const QImage frame = fbo.toImage();
        if (context.functions()->glGetError() != GL_NO_ERROR)
            return QImage();
        return frame;
    };
    constexpr auto overview = SceneRenderer::CameraMode::Overview;
    constexpr auto follow = SceneRenderer::CameraMode::FollowShip;
    const QImage initial = drawFrame(GameState(), overview);
    const QImage delivered = drawFrame(finished, overview);
    const QImage closeUp = drawFrame(GameState(), follow);
    const ColorGroups before = countColors(initial);
    const ColorGroups after = countColors(delivered);
    const ColorGroups close = countColors(closeUp);
    if (initial.isNull() || delivered.isNull() || closeUp.isNull() || before.yellow < 30 ||
        before.red < 30 || before.cyan < 30 || after.yellow >= before.yellow / 4 ||
        after.red < 30 || close.cyan <= before.cyan || initial == delivered) {
        qCritical() << "Courier pixel check failed. Yellow, red, cyan before:"
                    << before.yellow << before.red << before.cyan << "and after:"
                    << after.yellow << after.red << after.cyan << "close-up cyan:" << close.cyan;
        return false;
    }
    if (!imagePath.isEmpty() && !initial.save(imagePath)) {
        qCritical() << "Could not save the rendered frame.";
        return false;
    }

    qInfo() << "Courier checks passed: keys, delivery, collision, reset and three rendered frames."
            << "Qt" << qVersion() << "OpenGL" << context.format().version();
    return true;
}
