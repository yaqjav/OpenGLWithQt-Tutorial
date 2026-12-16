> **PL** · Polskie i angielskie tłumaczenie poradnika *OpenGL + Qt Tutorial* autorstwa Andreasa Nicolaia. [Czytaj po polsku](https://yaqjav.github.io/OpenGLWithQt-Tutorial/pl.html)
>
> **EN** · Polish and English translations of Andreas Nicolai’s *OpenGL + Qt Tutorial*. [Read in English](https://yaqjav.github.io/OpenGLWithQt-Tutorial/en.html)
>
> [GitHub Pages](https://yaqjav.github.io/OpenGLWithQt-Tutorial/) · [Oryginał / German original](https://ghorwin.github.io/OpenGLWithQt-Tutorial/) · [BSD 3-Clause](LICENSE)

> **LearnOpenGL z Qt 6 / LearnOpenGL with Qt 6** · [PL](https://yaqjav.github.io/OpenGLWithQt-Tutorial/qt6/pl.html#qt6-learning-path) · [EN](https://yaqjav.github.io/OpenGLWithQt-Tutorial/qt6/en.html#qt6-learning-path) · [Postęp migracji / Migration checklist](QT6-MIGRATION.md)
>
> **Orbital Courier** · [Projekt końcowy (PL)](https://yaqjav.github.io/OpenGLWithQt-Tutorial/qt6/pl.html#qt6-orbital-courier) · [Final project (EN)](https://yaqjav.github.io/OpenGLWithQt-Tutorial/qt6/en.html#qt6-orbital-courier)

# OpenGL + Qt Tutorial
A tutorial to use OpenGL within Qt Widgets applications. A comprehensive discussion of many Qt Wrapper and convenience classes and functions to assist with OpenGL development. Includes discussion of best-practice approaches for many topics, including  input handling and battery-efficient render-on-demand.

The generated documentation can be found on:

https://ghorwin.github.io/OpenGLWithQt-Tutorial

The offline-PDF version can be downloaded from the repo: 

https://github.com/ghorwin/OpenGLWithQt-Tutorial/raw/master/docs/OpenGLQtTutorial.pdf

Please also check out my other tutorials at _Schneggenport_ (https://schneggenport.de)

## Contents

Tutorial discusses modern OpenGL approach with shader programs and vertex buffers/arrays. The following Qt classes are discussed:

- `QMatrix4x4`
- `QVector3D` and `QVector4D`
- `QOpenGLWindow` and `QOpenGLWidget`
- `QOpenGLContext`, `QSurfaceFormat` and `QOpenGLFunctions`
- `QOpenGLShaderProgram`
- `QOpenGLTexture`
- `QOpenGLFramebufferObject`
- `QOpenGLVertexArrayObject` and `QOpenGLBuffer`
- `QOpenGLDebugLogger`
- `QOpenGLTimerQuery`, `QOpenGLTimeMonitor`, and `QElapsedTimer`


## Writing and generating the docs

Uses Asciidoctor. Go to directory `text` and run `build.sh` to regenerate the German HTML (`docs/de.html`) and PDF. The Polish and English editions are stored as `docs/pl.html` and `docs/en.html`.



