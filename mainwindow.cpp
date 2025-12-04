#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "settingswindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , iniFile(qAppName()+".ini")
{
    ui->setupUi(this);
    language.loadLanguage(iniFile.getLanguage());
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

void MainWindow::on_pushButtonSettings_clicked()
{
    SettingsWindow sw(iniFile);
    sw.setModal(true);
    sw.exec();
}
