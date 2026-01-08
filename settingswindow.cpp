#include "settingswindow.h"
#include "ui_settingswindow.h"
#include "cher/global.h"
#include <QDebug>

// SettingsWindow::SettingsWindow(Camera *camera, QWidget *parent) :
SettingsWindow::SettingsWindow(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SettingsWindow)
{
    ui->setupUi(this);
    // m_camera = camera;
    // m_camera->setGraphicsView(ui->graphicsView);
    int languageIndex = ui->comboBoxLanguage->findText(Global::ini.getLanguage());
    ui->comboBoxLanguage->setCurrentIndex(languageIndex == -1 ? 0 : languageIndex);
    ui->spinWidth->setValue(Global::ini.getWidth());
    ui->spinHeight->setValue(Global::ini.getHeight());
    ui->spinLeft->setValue(Global::ini.getLeft());
    ui->spinTop->setValue(Global::ini.getTop());
    ui->spinFramerate->setValue(Global::ini.getFramerate());
    ui->spinExposure->setValue(Global::ini.getExposure());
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
    Global::lang.change(arg1);
}


void SettingsWindow::on_buttonBox_accepted()
{
    Global::ini.setLanguage( ui->comboBoxLanguage->currentText() );
    Global::ini.setWidth(ui->spinWidth->value());
    Global::ini.setHeight(ui->spinHeight->value());
    Global::ini.setLeft(ui->spinLeft->value());
    Global::ini.setTop(ui->spinTop->value());
    Global::ini.setFramerate(ui->spinFramerate->value());
    Global::ini.setExposure(ui->spinExposure->value());
    Global::ini.save();
    // m_camera->setGraphicsView(nullptr);
}

void SettingsWindow::on_SettingsWindow_rejected()
{
    Global::lang.change(Global::ini.getLanguage());
    // m_camera->setGraphicsView(nullptr);
}


void SettingsWindow::on_spinFramerate_valueChanged(double arg1)
{
    // Global::camera.setFrameRate(arg1);
    qDebug() << arg1;
}


void SettingsWindow::on_spinExposure_valueChanged(double arg1)
{
    // Global::camera.setExposure(arg1);
    qDebug() << arg1;
}


void SettingsWindow::on_spinWidth_valueChanged(int arg1)
{
    // Global::camera.setWidth(arg1);
}

void SettingsWindow::on_spinLeft_valueChanged(int arg1)
{
    // Global::camera.setOffsetX(arg1);
}
