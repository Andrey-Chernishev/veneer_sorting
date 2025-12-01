#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "settingswindow.h"

#include <QApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    QString str = QApplication::applicationName();
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButtonSettings_clicked()
{
    SettingsWindow sw;
    sw.setModal(true);
    sw.ui->
    sw.exec();
}
