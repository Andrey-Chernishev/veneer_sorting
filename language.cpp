#include "language.h"
#include <QApplication>

Language::Language()
{

}

void Language::loadLanguage(QString language)
{
    qApp->removeTranslator(&translator);
    if (translator.load(":/i18n/"+qAppName()+"_"+language))
        qApp->installTranslator(&translator);
}
