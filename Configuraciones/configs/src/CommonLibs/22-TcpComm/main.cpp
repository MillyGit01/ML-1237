#include "TCP_MainWindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
	QApplication a(argc, argv);
	TCP_MainWindow w;
	w.show();
	return a.exec();
}
