#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "settingswindow.h"
#include "cher/global.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    // camera.init(this, ui->graphicsView, Global::ini);
    // camera.setExposure(30000);
    // camera.setFrameRate(2);

    // camera.debugAllParams();
    // ui->graphicsView->setFixedWidth(Global::ini.getWidth());
    // ui->graphicsView->setFixedHeight(Global::ini.getHeight());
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
