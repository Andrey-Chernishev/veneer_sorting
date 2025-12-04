#include "settingswindow.h"
#include "ui_settingswindow.h"

SettingsWindow::SettingsWindow(IniFile &iniFile, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SettingsWindow)
{
    ui->setupUi(this);
    int languageIndex = ui->comboBoxLanguage->findText(iniFile.getLanguage());
    ui->comboBoxLanguage->setCurrentIndex(languageIndex == -1 ? 0 : languageIndex);
    ui->spinWidth->setValue(iniFile.getWidth());
    ui->spinHeight->setValue(iniFile.getHeight());
    ui->spinLeft->setValue(iniFile.getLeft());
    ui->spinTop->setValue(iniFile.getTop());
    ui->spinFramerate->setValue(iniFile.getFramerate());
    ui->spinExposure->setValue(iniFile.getExposure());
}

SettingsWindow::~SettingsWindow()
{
    delete ui;
}

void SettingsWindow::on_comboBoxLang_currentIndexChanged(const QString &arg1)
{

}
