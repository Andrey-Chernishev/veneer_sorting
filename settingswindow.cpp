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
    ui->spinFramerate->setValue(ini->getFramerate());
    ui->spinExposure->setValue(ini->getExposure());

    ui->spinX1->setRange(camera->sensor().left(),camera->sensor().width()-1);
    ui->sliderX1->setRange(ui->spinX1->minimum(),ui->spinX1->maximum());

    ui->spinY1->setRange(camera->sensor().top(),camera->sensor().height()-1);
    ui->sliderY1->setRange(ui->spinY1->minimum(),ui->spinY1->maximum());

    ui->spinX2->setRange(camera->sensor().left()+1,camera->sensor().width());
    ui->sliderX2->setRange(ui->spinX2->minimum(),ui->spinX2->maximum());

    ui->spinY2->setRange(camera->sensor().left()+1,camera->sensor().height());
    ui->sliderY2->setRange(ui->spinY2->minimum(),ui->spinY2->maximum());

    m_greenRect = camera->virtualCrop();
    camera->setGreenRect(m_greenRect);
    updateXCoords();
    updateYCoords();

    camera->m_greenRectangle->show();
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

void SettingsWindow::on_comboBoxLanguage_currentIndexChanged(const QString &arg1)
{
    lang->change(arg1);
}

void SettingsWindow::on_buttonBox_accepted()
{
    ini->setLanguage( ui->comboBoxLanguage->currentText() );
    ini->setWidth(ui->spinX2->value());
    ini->setHeight(ui->spinY2->value());
    ini->setLeft(ui->spinX1->value());
    ini->setTop(ui->spinY1->value());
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

void SettingsWindow::updateXCoords()
{
    camera->setGreenRect(m_greenRect);

    ui->sliderX1->blockSignals(true);
    ui->sliderX1->setValue(m_greenRect.left());
    ui->sliderX1->blockSignals(false);

    ui->sliderX2->blockSignals(true);
    ui->sliderX2->setValue(camera->sensor().right() - m_greenRect.right());
    ui->sliderX2->blockSignals(false);

    ui->spinX1->blockSignals(true);
    ui->spinX1->setValue(m_greenRect.left());
    ui->spinX1->blockSignals(false);

    ui->spinX2->blockSignals(true);
    ui->spinX2->setValue(std::min(m_greenRect.width(),camera->sensor().right()-m_greenRect.left()+1));
    ui->spinX2->blockSignals(false);

    // qDebug() << m_greenRect << camera->m_greenRectangle->rect()
    //          << "sum(" << ui->spinX1->value()+ui->spinX2->value() << "," << ui->spinY1->value()+ui->spinY2->value() << ")"
    //          << "slider(" << ui->sliderX1->value() << "," << ui->sliderY1->value() << " " << ui->sliderX2->value() << "," << ui->sliderY2->value() << ")"
    //          << "spin(" << ui->spinX1->value() << "," << ui->spinY1->value() << " " << ui->spinX2->value() << "," << ui->spinY2->value() << ")";
}


void SettingsWindow::updateYCoords()
{
    camera->setGreenRect(m_greenRect);

    ui->sliderY1->blockSignals(true);
    ui->sliderY1->setValue(m_greenRect.top());
    ui->sliderY1->blockSignals(false);

    ui->sliderY2->blockSignals(true);
    ui->sliderY2->setValue(camera->sensor().bottom() - m_greenRect.bottom());
    ui->sliderY2->blockSignals(false);

    ui->spinY1->blockSignals(true);
    ui->spinY1->setValue(m_greenRect.top());
    ui->spinY1->blockSignals(false);

    ui->spinY2->blockSignals(true);
    ui->spinY2->setValue(std::min(m_greenRect.height(),camera->sensor().bottom()-m_greenRect.top()+1));
    ui->spinY2->blockSignals(false);

    // qDebug() << m_greenRect << camera->m_greenRectangle->rect()
    //          << "sum(" << ui->spinX1->value()+ui->spinX2->value() << "," << ui->spinY1->value()+ui->spinY2->value() << ")"
    //          << "slider(" << ui->sliderX1->value() << "," << ui->sliderY1->value() << " " << ui->sliderX2->value() << "," << ui->sliderY2->value() << ")"
    //          << "spin(" << ui->spinX1->value() << "," << ui->spinY1->value() << " " << ui->spinX2->value() << "," << ui->spinY2->value() << ")";
}

void SettingsWindow::on_spinX1_valueChanged(int arg1)
{
    m_greenRect.moveLeft(arg1);
    updateXCoords();
}

void SettingsWindow::on_spinY1_valueChanged(int arg1)
{
    m_greenRect.moveTop(arg1);
    updateYCoords();
}

void SettingsWindow::on_spinX2_valueChanged(int arg1)
{
    m_greenRect.setWidth(arg1);
    updateXCoords();
}

void SettingsWindow::on_spinY2_valueChanged(int arg1)
{
    m_greenRect.setHeight(arg1);
    updateYCoords();
}

void SettingsWindow::on_sliderX1_valueChanged(int arg1)
{
    m_greenRect.moveLeft(arg1);
    updateXCoords();
}

void SettingsWindow::on_sliderY1_valueChanged(int arg1)
{
    m_greenRect.moveTop(arg1);
    updateYCoords();
}

void SettingsWindow::on_sliderX2_valueChanged(int arg1)
{
    if(camera->sensor().right()-arg1 >= m_greenRect.left())
    {
        m_greenRect.setRight(camera->sensor().right()-arg1);
    }
    updateXCoords();
}

void SettingsWindow::on_sliderY2_valueChanged(int arg1)
{
    if(camera->sensor().bottom()-arg1 >= m_greenRect.top())
    {
        m_greenRect.setBottom(camera->sensor().bottom()-arg1);
    }
    updateYCoords();
}
