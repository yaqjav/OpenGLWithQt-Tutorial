#include "GameState.h"
#include "SceneRenderer.h"
#include "SelfTest.h"

#include <QApplication>
#include <QCheckBox>
#include <QElapsedTimer>
#include <QFocusEvent>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QKeySequence>
#include <QLabel>
#include <QOpenGLContext>
#include <QOpenGLWidget>
#include <QPushButton>
#include <QSet>
#include <QStringList>
#include <QSurfaceFormat>
#include <QTimer>
#include <QVBoxLayout>

#include <algorithm>
#include <cstdlib>
#include <memory>

class GameView : public QOpenGLWidget
{
public:
    explicit GameView(const GameState &state, QWidget *parent = nullptr)
        : QOpenGLWidget(parent), m_state(state)
    {
        setFocusPolicy(Qt::StrongFocus);
        setMinimumSize(360, 320);
        setAccessibleName(tr("Orbital Courier playfield"));
    }

    ~GameView() override
    {
        releaseScene();
    }

    GameState::Point movement() const
    {
        const auto pressed = [this](int letter, int arrow) {
            return m_keys.contains(letter) || m_keys.contains(arrow);
        };
        return {
            float(pressed(Qt::Key_D, Qt::Key_Right)) - float(pressed(Qt::Key_A, Qt::Key_Left)),
            float(pressed(Qt::Key_S, Qt::Key_Down)) - float(pressed(Qt::Key_W, Qt::Key_Up))
        };
    }

    void clearMovement()
    {
        m_keys.clear();
    }

    bool renderFailed() const
    {
        return m_renderFailed;
    }

    void setFollowShip(bool follow)
    {
        m_cameraMode = follow ? SceneRenderer::CameraMode::FollowShip : SceneRenderer::CameraMode::Overview;
        update();
    }

protected:
    void initializeGL() override
    {
        auto scene = std::make_unique<SceneRenderer>();
        m_renderFailed = !scene->initialize();
        if (m_renderFailed)
            return;

        m_scene = std::move(scene);
        m_cleanup = connect(context(), &QOpenGLContext::aboutToBeDestroyed,
                            this, &GameView::releaseScene, Qt::DirectConnection);
    }

    void paintGL() override
    {
        const QSize pixels = size() * devicePixelRatio();
        if (m_scene && !pixels.isEmpty())
            m_scene->draw(pixels, m_state, m_cameraMode);
    }

    void keyPressEvent(QKeyEvent *event) override
    {
        if (!movementKey(event->key())) {
            QOpenGLWidget::keyPressEvent(event);
            return;
        }
        if (!event->isAutoRepeat())
            m_keys.insert(event->key());
        event->accept();
    }

    void keyReleaseEvent(QKeyEvent *event) override
    {
        if (!movementKey(event->key())) {
            QOpenGLWidget::keyReleaseEvent(event);
            return;
        }
        if (!event->isAutoRepeat())
            m_keys.remove(event->key());
        event->accept();
    }

    void focusOutEvent(QFocusEvent *event) override
    {
        clearMovement();
        QOpenGLWidget::focusOutEvent(event);
    }

private:
    static bool movementKey(int key)
    {
        switch (key) {
        case Qt::Key_W: case Qt::Key_Up:
        case Qt::Key_A: case Qt::Key_Left:
        case Qt::Key_S: case Qt::Key_Down:
        case Qt::Key_D: case Qt::Key_Right:
            return true;
        default:
            return false;
        }
    }

    void releaseScene()
    {
        disconnect(m_cleanup);
        if (m_scene) {
            makeCurrent();
            m_scene.reset();
            doneCurrent();
        }
    }

    const GameState &m_state;
    std::unique_ptr<SceneRenderer> m_scene;
    QMetaObject::Connection m_cleanup;
    QSet<int> m_keys;
    SceneRenderer::CameraMode m_cameraMode = SceneRenderer::CameraMode::Overview;
    bool m_renderFailed = false;
};

static bool checkMovementKeys()
{
    GameState state;
    GameView view(state);
    const auto sendKey = [&](QEvent::Type type, Qt::Key key, bool repeat = false) {
        QKeyEvent event(type, key, Qt::NoModifier, QString(), repeat);
        QApplication::sendEvent(&view, &event);
    };
    const auto directionIs = [&](float x, float z) {
        const auto direction = view.movement();
        return direction.x == x && direction.z == z;
    };
    sendKey(QEvent::KeyPress, Qt::Key_W);
    sendKey(QEvent::KeyPress, Qt::Key_Up);
    sendKey(QEvent::KeyRelease, Qt::Key_W);
    if (!directionIs(0.0f, -1.0f))
        return false;
    sendKey(QEvent::KeyPress, Qt::Key_D);
    sendKey(QEvent::KeyRelease, Qt::Key_D, true);
    if (!directionIs(1.0f, -1.0f))
        return false;
    QFocusEvent focusLost(QEvent::FocusOut);
    QApplication::sendEvent(&view, &focusLost);
    return directionIs(0.0f, 0.0f);
}

int main(int argc, char **argv)
{
    QSurfaceFormat format;
    format.setRenderableType(QSurfaceFormat::OpenGL);
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    format.setDepthBufferSize(24);
    QSurfaceFormat::setDefaultFormat(format);

    QApplication app(argc, argv);
    const QStringList args = app.arguments();
    if (args.value(1) == "--self-test") {
        if (!checkMovementKeys()) {
            qCritical("Courier key-state check failed.");
            return EXIT_FAILURE;
        }
        return checkCourier(format, args.value(2)) ? EXIT_SUCCESS : EXIT_FAILURE;
    }

    GameState state;
    QWidget window;
    window.setWindowTitle(QObject::tr("Orbital Courier"));
    auto *layout = new QVBoxLayout(&window);
    auto *header = new QHBoxLayout;
    auto *status = new QLabel(&window);
    auto *followShip = new QCheckBox(QObject::tr("Follow ship (C)"), &window);
    followShip->setShortcut(QKeySequence(Qt::Key_C));
    auto *restart = new QPushButton(QObject::tr("Restart (R)"), &window);
    restart->setShortcut(QKeySequence(Qt::Key_R));
    header->addWidget(status, 1);
    header->addWidget(followShip);
    header->addWidget(restart);
    layout->addLayout(header);

    auto *view = new GameView(state, &window);
    layout->addWidget(view, 1);
    auto *controls = new QLabel(QObject::tr("Move with WASD or the arrow keys. Collect the yellow cargo, avoid the red obstacles, then return to the dock."), &window);
    controls->setWordWrap(true);
    layout->addWidget(controls);

    const auto updateStatus = [&] {
        QString message;
        if (view->renderFailed())
            message = QObject::tr("Renderer unavailable. Check the console and the OpenGL 3.3 core context.");
        else if (state.phase() == GameState::Phase::Won)
            message = QObject::tr("Delivery complete. Press R to play again.");
        else if (state.phase() == GameState::Phase::Lost)
            message = QObject::tr("Collision. Press R to try again.");
        else if (state.cargoCount() == int(state.cargoPositions().size()))
            message = QObject::tr("All cargo collected. Return to the green dock.");
        else
            message = QObject::tr("Cargo: %1 / %2").arg(state.cargoCount()).arg(state.cargoPositions().size());

        if (status->text() != message)
            status->setText(message);
    };

    QElapsedTimer stepClock;
    QObject::connect(followShip, &QCheckBox::toggled, &window, [view](bool follow) {
        view->setFollowShip(follow);
        view->setFocus(Qt::OtherFocusReason);
    });
    QObject::connect(restart, &QPushButton::clicked, &window, [&] {
        state.reset();
        view->clearMovement();
        view->setFocus(Qt::OtherFocusReason);
        updateStatus();
        view->update();
    });

    QTimer tick;
    tick.setTimerType(Qt::PreciseTimer);
    QObject::connect(&tick, &QTimer::timeout, &window, [&] {
        const float seconds = std::min(float(stepClock.restart()) / 1000.0f, 0.05f);
        if (window.isActiveWindow() && view->hasFocus() && !view->renderFailed()) {
            const auto direction = view->movement();
            if (direction.x != 0.0f || direction.z != 0.0f) {
                state.advance(direction.x, direction.z, seconds);
                view->update();
            }
        }
        updateStatus();
    });

    updateStatus();
    window.resize(900, 720);
    window.show();
    view->setFocus(Qt::OtherFocusReason);
    stepClock.start();
    tick.start(16);
    return app.exec();
}
