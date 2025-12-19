#include "language.h"
#include <QApplication>

Language::Language()
{
}

void Language::change(const QString &language)
{
    qApp->removeTranslator(&translator);
    // if (translator.load(":/i18n/"+qAppName()+"_"+language))
    if (translator.load("lang/"+qAppName()+"_"+language))
        qApp->installTranslator(&translator);
}
