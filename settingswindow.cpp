#include "settingswindow.h"
#include "ui_settingswindow.h"

SettingsWindow::SettingsWindow(IniFile &iniFile, Language &language, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SettingsWindow),
    iniFile(iniFile),
    language(language)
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

void SettingsWindow::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange) {
        ui->retranslateUi(this);
    }
}

void SettingsWindow::on_comboBoxLanguage_currentIndexChanged(const QString &arg1)
{
    language.change(arg1);
}


void SettingsWindow::on_buttonBox_accepted()
{
    iniFile.setLanguage( ui->comboBoxLanguage->currentText() );
    iniFile.setWidth(ui->spinWidth->value());
    iniFile.setHeight(ui->spinHeight->value());
    iniFile.setLeft(ui->spinLeft->value());
    iniFile.setTop(ui->spinTop->value());
    iniFile.setFramerate(ui->spinFramerate->value());
    iniFile.setExposure(ui->spinExposure->value());
    iniFile.save();
}

void SettingsWindow::on_SettingsWindow_rejected()
{
    language.change(iniFile.getLanguage());
}

