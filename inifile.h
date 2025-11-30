#ifndef INIFILE_H
#define INIFILE_H

#include <QSettings>

class IniFile : public QSettings
{
    QString locale;
public:
    explicit IniFile(const QString &fileName, QObject *parent = nullptr);
    const QString &getLocale() const;
    void setLocale(const QString &newLocale);
};

#endif // INIFILE_H
