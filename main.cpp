#include <QApplication>
#include <QTranslator>
#include "mainwindow.h"

QTranslator translator;

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
