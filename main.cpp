#include "mainwindow.h"

#include <QApplication>
#include "cher/global.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Global::ini.load(qAppName()+".ini");
    Global::lang.change(Global::ini.getLanguage());
    // Global::Lang.change("ru_RU");

    MainWindow w;
    w.show();
    return a.exec();
}
