#include "mainwindow.h"

#include <QApplication>
#include "cher/global.h"
#include "ids/backend.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Global::ini.load(qAppName()+".ini");
    Global::lang.change(Global::ini.getLanguage());
    // Global::lang.change("ru_RU");

    BackEnd backend;
    backend.init();

    MainWindow w;
    w.show();
    return a.exec();
}
