#include "inifile.h"
#include "mainwindow.h"

#include <QApplication>
//#include <QLocale>
#include <QTranslator>
#include <QSettings>

IniFile ini("veneer_sorting.ini");

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QTranslator translator;

    translator.load(":/i18n/" + a.applicationName() + "_" + ini.getLanguage());
    a.installTranslator(&translator);
    MainWindow w;
    w.show();
    return a.exec();
}
