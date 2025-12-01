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

IniFile::IniFile(const QString &fileName, QObject *parent)
    : QSettings(fileName, QSettings::IniFormat, parent)
{
    Language = value("Language", "en_US").toString();
    Framerate = value("Framerate", 30).toFloat();
    Exposure = value("Exposure", 33).toFloat();
    Width = value("Width", 752).toInt();
    Height = value("Height", 480).toInt();
    Left = value("Left", 0).toInt();
    Top = value("Top", 0).toInt();
}
