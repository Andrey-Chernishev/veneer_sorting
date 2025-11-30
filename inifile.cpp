#include "inifile.h"

const QString &IniFile::getLocale() const
{
    return locale;
}

void IniFile::setLocale(const QString &newLocale)
{
    locale = newLocale;
}

IniFile::IniFile(const QString &fileName, QObject *parent)
    : QSettings(fileName, QSettings::IniFormat, parent)
{
    locale = value("locale", "en_US").toString();
}
