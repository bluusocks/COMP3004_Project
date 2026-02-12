#include "mainwindow.h"

#include <QApplication>

// main function is default
// See MainWindow for unique functionality

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
