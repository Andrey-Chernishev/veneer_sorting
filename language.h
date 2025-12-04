#ifndef LANGUAGE_H
#define LANGUAGE_H

#include <QTranslator>
#include <QString>

class Language
{
    QTranslator translator;
public:
    Language();
    void loadLanguage(QString language);
};

#endif // LANGUAGE_H
