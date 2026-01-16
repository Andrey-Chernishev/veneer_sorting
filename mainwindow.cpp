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
    camera = std::make_shared<Camera>();
    camera->setGraphicsView(ui->graphicsView);
    camera->setFrameRate(1);
    camera->setExposure(90000);
    // camera->setROI(QRect(702,430,752,480));
    // camera->debugAllParams();
    camera->startAcquisition();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange) {
        ui->retranslateUi(this);
        ui->pushButtonSettings->adjustSize();
    }
}

void MainWindow::on_pushButtonSettings_clicked()
{
    // camera.setGraphicsView(nullptr);
    // SettingsWindow sw(&camera);
    SettingsWindow sw;
    sw.setModal(true);
    sw.exec();
    // camera.setGraphicsView(ui->graphicsView);
}
