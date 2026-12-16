/************************************************************************************

OpenGL with Qt - Tutorial
-------------------------
Autor      : Andreas Nicolai <andreas.nicolai@gmx.net>
Repository : https://github.com/ghorwin/OpenGLWithQt-Tutorial
License    : BSD License,
			 see https://github.com/ghorwin/OpenGLWithQt-Tutorial/blob/master/LICENSE

Source code is based on Qt Example OpenGLWindow, but has been simplified a lot.

************************************************************************************/

#include "OpenGLWindow.h"

#include <QDebug>
#include <QEvent>
#include <QOpenGLContext>

OpenGLWindow::OpenGLWindow(QWindow *parent) :
	QWindow(parent),
	m_context(nullptr)
{
	setSurfaceType(QWindow::OpenGLSurface);
}


void OpenGLWindow::renderLater() {
	// Schedule an UpdateRequest event in the event loop
	// that will be send with the next VSync.
	requestUpdate(); // call public slot requestUpdate()
}


bool OpenGLWindow::event(QEvent *event) {
	switch (event->type()) {
	case QEvent::UpdateRequest:
		renderNow();
		return true;
	default:
		return QWindow::event(event);
	}
}


void OpenGLWindow::exposeEvent(QExposeEvent * /*event*/) {
	renderNow(); // simply redirect call to renderNow()
}


void OpenGLWindow::renderNow() {
	if (!isExposed())
		return;

	const bool needsInitialize = m_context == nullptr;
	if (needsInitialize) {
		m_context = new QOpenGLContext(this);
		m_context->setFormat(requestedFormat());
		if (!m_context->create()) {
			qWarning() << "Failed to create an OpenGL context.";
			delete m_context;
			m_context = nullptr;
			return;
		}
	}

	if (!m_context->makeCurrent(this)) {
		qWarning() << "Failed to make the OpenGL context current.";
		if (needsInitialize) {
			delete m_context;
			m_context = nullptr;
		}
		return;
	}

	if (needsInitialize) {
		initializeOpenGLFunctions();
		initialize(); // user code
	}

	render(); // user code

	m_context->swapBuffers(this);
}

