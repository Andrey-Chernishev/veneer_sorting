#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "settingswindow.h"
#include <QDebug>
#include <QGraphicsRectItem>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ini = std::make_shared<IniFile>();
    ini->load(qAppName()+".ini");
    lang = std::make_shared<Language>();
    lang->change(ini->getLanguage());

    camera = std::make_shared<Camera>();
    // camera->setCrop(QRect(250,160,250,160));
    camera->setGraphicsView(ui->graphicsView);
    camera->setFrameRate(ini->getFramerate());
    camera->setExposure(ini->getExposure());
    camera->startAcquisition();
    adjustSize();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange) {
        ui->retranslateUi(this);
    }
}

void MainWindow::on_actionSettings_triggered()
{
    SettingsWindow sw(camera.get(),ini.get(),lang.get());
    sw.setModal(true);
    sw.exec();
    camera->setGraphicsView(ui->graphicsView);
    camera->setCrop(camera->m_greenRectangle->rect().toRect());
    // camera->updateCameraViewSize();
    adjustSize();
}
