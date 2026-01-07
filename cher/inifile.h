#ifndef INIFILE_H
#define INIFILE_H

#include <QString>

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
    void load(const QString &fileName);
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
