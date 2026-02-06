#include "settingswindow.h"
#include "ui_settingswindow.h"
#include <QDebug>

SettingsWindow::SettingsWindow(Camera *_camera, IniFile *_ini, Language *_lang, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SettingsWindow),
    camera(_camera),
    ini(_ini),
    lang(_lang)
{
    ui->setupUi(this);
    camera->setGraphicsView(ui->graphicsView);
    camera->resetCrop();

    int languageIndex = ui->comboBoxLanguage->findText(ini->getLanguage());
    ui->comboBoxLanguage->setCurrentIndex(languageIndex == -1 ? 0 : languageIndex);

    m_greenRect = QRect(20,20,700,400);
        // camera->virtualCrop();

    ui->spinLeft->setRange(camera->sensor().left(),camera->sensor().width());
    ui->SliderOffsetX->setRange(ui->spinLeft->minimum(),ui->spinLeft->maximum());

    ui->spinTop->setRange(camera->sensor().top(),camera->sensor().height());
    ui->SliderOffsetY->setRange(ui->spinTop->minimum(),ui->spinTop->maximum());

    ui->spinWidth->setRange(camera->sensor().left(),camera->sensor().width());
    ui->SliderWidth->setRange(ui->spinWidth->minimum(),ui->spinWidth->maximum());

    ui->spinHeight->setRange(camera->sensor().top(),camera->sensor().height());
    ui->SliderHeight->setRange(ui->spinHeight->minimum(),ui->spinHeight->maximum());

    updateGreenRect();

    ui->spinFramerate->setValue(ini->getFramerate());
    ui->spinExposure->setValue(ini->getExposure());
    camera->m_greenRectangle->show();
    m_greenRect = camera->m_greenRectangle->rect().toRect();
}

SettingsWindow::~SettingsWindow()
{
    camera->m_greenRectangle->hide();
    delete ui;
}

void SettingsWindow::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange) {
        ui->retranslateUi(this);
    }
}

void SettingsWindow::updateGreenRect()
{
    qDebug() << m_greenRect;
    camera->m_greenRectangle->setRect(m_greenRect);

    ui->spinLeft->setValue(m_greenRect.left());
    // ui->SliderOffsetX->setValue(m_greenRect.left());

    ui->spinWidth->setValue(m_greenRect.width());
    // ui->SliderWidth->setValue(m_greenRect.right());

    ui->spinTop->setValue(m_greenRect.top());
    // ui->SliderHeight->setValue(m_greenRect.top());

    ui->spinHeight->setValue(m_greenRect.height());
    // ui->SliderHeight->setValue(m_greenRect.bottom());
}

void SettingsWindow::on_comboBoxLanguage_currentIndexChanged(const QString &arg1)
{
    lang->change(arg1);
}


void SettingsWindow::on_buttonBox_accepted()
{
    ini->setLanguage( ui->comboBoxLanguage->currentText() );
    ini->setWidth(ui->spinWidth->value());
    ini->setHeight(ui->spinHeight->value());
    ini->setLeft(ui->spinLeft->value());
    ini->setTop(ui->spinTop->value());
    ini->setFramerate(ui->spinFramerate->value());
    ini->setExposure(ui->spinExposure->value());
    ini->save();
    camera->setGraphicsView(nullptr);
}

void SettingsWindow::on_SettingsWindow_rejected()
{
    lang->change(ini->getLanguage());
    camera->setGraphicsView(nullptr);
    camera->setExposure(ini->getExposure());
    camera->setFrameRate(ini->getFramerate());
}


void SettingsWindow::on_spinFramerate_valueChanged(double arg1)
{
    camera->setFrameRate(arg1);
}


void SettingsWindow::on_spinExposure_valueChanged(double arg1)
{
    camera->setExposure(arg1);
}


void SettingsWindow::on_spinWidth_valueChanged(int arg1)
{
    m_greenRect.setWidth(arg1);
    updateGreenRect();
}

void SettingsWindow::on_spinHeight_valueChanged(int arg1)
{
    m_greenRect.setHeight(arg1);
    updateGreenRect();
}

void SettingsWindow::on_spinLeft_valueChanged(int arg1)
{
    m_greenRect.setLeft(arg1);
    updateGreenRect();
}

void SettingsWindow::on_SliderOffsetX_valueChanged(int arg1)
{
    m_greenRect.setLeft(arg1);
    updateGreenRect();
}


void SettingsWindow::on_SliderWidth_valueChanged(int arg1)
{
    m_greenRect.setRight(752-arg1);
    updateGreenRect();
}


void SettingsWindow::on_SliderOffsetY_valueChanged(int arg1)
{
    m_greenRect.setTop(arg1);
    updateGreenRect();
}


void SettingsWindow::on_SliderHeight_valueChanged(int arg1)
{
    m_greenRect.setBottom(480-arg1);
    updateGreenRect();
}

void SettingsWindow::on_spinTop_valueChanged(int arg1)
{
    m_greenRect.setTop(arg1);
    updateGreenRect();
}

