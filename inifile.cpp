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

IniFile::IniFile(const QString &fileName)
{
    loadFromFile(fileName);
}

void IniFile::loadFromFile(const QString &fileName)
{
    QSettings settings(fileName, QSettings::IniFormat);
    Language = settings.value("Language", "en_US").toString();
    Framerate = settings.value("Framerate", 30).toFloat();
    Exposure = settings.value("Exposure", 33).toFloat();
    Width = settings.value("Width", 752).toInt();
    Height = settings.value("Height", 480).toInt();
    Left = settings.value("Left", 0).toInt();
    Top = settings.value("Top", 0).toInt();
}
