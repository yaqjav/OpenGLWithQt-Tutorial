QT += widgets opengl openglwidgets
CONFIG += c++17 console
TEMPLATE = app
TARGET = Qt6OrbitalCourier

SOURCES += main.cpp GameState.cpp SceneRenderer.cpp SelfTest.cpp
HEADERS += GameState.h SceneRenderer.h SelfTest.h
RESOURCES += shaders.qrc
