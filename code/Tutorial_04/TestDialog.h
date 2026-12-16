/************************************************************************************

OpenGL with Qt - Tutorial
-------------------------
Autor      : Andreas Nicolai <andreas.nicolai@gmx.net>
Repository : https://github.com/ghorwin/OpenGLWithQt-Tutorial
License    : BSD License,
			 see https://github.com/ghorwin/OpenGLWithQt-Tutorial/blob/master/LICENSE

************************************************************************************/

#ifndef TESTDIALOG_H
#define TESTDIALOG_H

#include <QDialog>
#include <QRandomGenerator>

class RectangleWindow;

/*! A simple test dialog for an embedded OpenGL window. */
class TestDialog : public QDialog {
	Q_OBJECT
public:
	TestDialog();

private slots:
	void onChangeColors();
	void onAnimateColors();

private:
	RectangleWindow * m_rectangleWindow;
	QRandomGenerator m_random{428};
};

#endif // TESTDIALOG_H
