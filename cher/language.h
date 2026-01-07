#ifndef LANGUAGE_H
#define LANGUAGE_H

#include <QTranslator>
#include <QString>

class Language
{
private:
    QString language;
    QTranslator translator;
public:
    bool change(const QString &newLanguage);
    const QString &getLanguage() const;
};

#endif // LANGUAGE_H
