#ifndef INIFILE_H
#define INIFILE_H

#include <QSettings>

class IniFile
{
    QString IniFileName;
    QString Language;
    float Framerate;
    float Exposure;
    int Width;
    int Height;
    int Left;
    int Top;
public:
    IniFile(const QString &fileName);
    void load();
    void save();
    const QString &getLanguage() const;
    void setLanguage(const QString &newLanguage);
    float getFramerate() const;
    void setFramerate(float newFramerate);
    float getExposure() const;
    void setExposure(float newExposure);
    int getWidth() const;
    void setWidth(int newWidth);
    int getHeight() const;
    void setHeight(int newHeight);
    int getLeft() const;
    void setLeft(int newLeft);
    int getTop() const;
    void setTop(int newTop);
    const QString &getIniFileName() const;
    void setIniFileName(const QString &newIniFileName);
};

#endif // INIFILE_H
