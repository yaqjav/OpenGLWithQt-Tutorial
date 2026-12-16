/************************************************************************************

OpenGL with Qt - Tutorial
-------------------------
Autor      : Andreas Nicolai <andreas.nicolai@gmx.net>
Repository : https://github.com/ghorwin/OpenGLWithQt-Tutorial
License    : BSD License,
			 see https://github.com/ghorwin/OpenGLWithQt-Tutorial/blob/master/LICENSE

************************************************************************************/

#include "TestDialog.h"

#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>

#include "RectangleWindow.h"

TestDialog::TestDialog() :
#ifdef Q_OS_WIN
	QDialog(nullptr, Qt::WindowSystemMenuHint | Qt::WindowMinMaxButtonsHint | Qt::WindowCloseButtonHint)
#else
	QDialog(nullptr, Qt::Window)
#endif
{
	m_rectangleWindow = new RectangleWindow(this);

	// Add the OpenGL widget alongside ordinary Qt widgets.

	QVBoxLayout * vlay = new QVBoxLayout;
	vlay->setContentsMargins(0, 0, 0, 0);
	vlay->setSpacing(0);
	vlay->addWidget(m_rectangleWindow);

	// now create some buttons at the bottom

	QHBoxLayout * hlay = new QHBoxLayout;
	hlay->setContentsMargins(0, 0, 0, 0);

	QPushButton * changeColorBtn = new QPushButton(tr("Change colors"), this);
	connect(changeColorBtn, &QPushButton::clicked, this, &TestDialog::onChangeColors);

	QPushButton * changeColorAnimationBtn = new QPushButton(tr("Animate colors"), this);
	connect(changeColorAnimationBtn, &QPushButton::clicked, this, &TestDialog::onAnimateColors);

	QPushButton * closeBtn = new QPushButton(tr("Close"), this);
	connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);

	hlay->addWidget(changeColorBtn);
	hlay->addWidget(changeColorAnimationBtn);
	hlay->addStretch();
	hlay->addWidget(closeBtn);

	vlay->addLayout(hlay);

	setLayout(vlay);
}


void TestDialog::onChangeColors() {
	// randomize the colors and change them in the OpenGL window

	for (unsigned int i=0; i<4; ++i) {
		m_rectangleWindow->m_vertexColors[i].setRgbF(m_random.generateDouble(),
												  m_random.generateDouble(),
												  m_random.generateDouble());
	}

	// now update the scene -> this will also request an update
	m_rectangleWindow->updateScene();
}


void TestDialog::onAnimateColors() {
	// randomize the colors and change them in the OpenGL window

	std::vector<QColor> newCols(4);
	for (unsigned int i=0; i<4; ++i) {
		newCols[i].setRgbF(m_random.generateDouble(), m_random.generateDouble(), m_random.generateDouble());
	}

	// now update the scene -> this will also request an update
	m_rectangleWindow->animateColorsTo(newCols);
}
