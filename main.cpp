#include "Models/Head/mainwindow.h"

#include <QApplication>
#include "TApplication.h"

int main(int argc, char *argv[])
{
    argc = 1;                             // hide all additional parameters from ROOT and Qt
    TApplication app("uno", &argc, argv); // ROOT application
    char *argv2[3];
    argv2[0] = argv[0];
    argv2[1] = 0;
    QApplication a(argc, argv2);
    MainWindow w;
    w.show();
    return a.exec();
}
