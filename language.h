#ifndef LANGUAGE_H
#define LANGUAGE_H

#include <QTranslator>
#include <QString>

class Language
{
    QTranslator translator;
public:
    Language();
    void change(const QString &language);
};

#endif // LANGUAGE_H
