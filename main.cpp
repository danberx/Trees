#include "tree.h"
#include <cstdlib>
#include <ctime>
#include <QApplication>

int main(int argc, char* argv[])
{
	srand(time(0));
	QApplication app(argc, argv);
	MainWindow mainWindow;
	mainWindow.setGeometry(100, 100, 300, 350);
	mainWindow.setFocusPolicy ( Qt::StrongFocus );
	mainWindow.show();
	return app.exec();
}
