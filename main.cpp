#include "filmstudio.h"
#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Filmstudio* studio = new Filmstudio();
    MainWindow w(studio);
    w.show();
    return a.exec();
}

