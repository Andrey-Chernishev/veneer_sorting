#include "inifile.h"

const QString &IniFile::getLanguage() const
{
    return Language;
}

void IniFile::setLanguage(const QString &newLanguage)
{
    Language = newLanguage;
}

float IniFile::getFramerate() const
{
    return Framerate;
}

void IniFile::setFramerate(float newFramerate)
{
    Framerate = newFramerate;
}

float IniFile::getExposure() const
{
    return Exposure;
}

void IniFile::setExposure(float newExposure)
{
    Exposure = newExposure;
}

int IniFile::getWidth() const
{
    return Width;
}

void IniFile::setWidth(int newWidth)
{
    Width = newWidth;
}

int IniFile::getHeight() const
{
    return Height;
}

void IniFile::setHeight(int newHeight)
{
    Height = newHeight;
}

int IniFile::getLeft() const
{
    return Left;
}

void IniFile::setLeft(int newLeft)
{
    Left = newLeft;
}

int IniFile::getTop() const
{
    return Top;
}

void IniFile::setTop(int newTop)
{
    Top = newTop;
}

const QString &IniFile::getIniFileName() const
{
    return IniFileName;
}

void IniFile::setIniFileName(const QString &newIniFileName)
{
    IniFileName = newIniFileName;
}

IniFile::IniFile(const QString &fileName)
{
    IniFileName = fileName;
    load();
}

void IniFile::load()
{
    QSettings settings(IniFileName, QSettings::IniFormat);
    Language = settings.value("Language", "null").toString();
    Framerate = settings.value("Framerate", -1).toFloat();
    Exposure = settings.value("Exposure", -1).toFloat();
    Width = settings.value("Width", -1).toInt();
    Height = settings.value("Height", -1).toInt();
    Left = settings.value("Left", -1).toInt();
    Top = settings.value("Top", -1).toInt();
}

void IniFile::save()
{
    QSettings settings(IniFileName, QSettings::IniFormat);
    settings.setValue("Language", Language);
    settings.setValue("Framerate", QString::number(Framerate, 'f', 2));
    settings.setValue("Exposure", QString::number(Exposure, 'f', 2));
    settings.setValue("Width", Width);
    settings.setValue("Height", Height);
    settings.setValue("Left", Left);
    settings.setValue("Top", Top);
    settings.sync();
}
