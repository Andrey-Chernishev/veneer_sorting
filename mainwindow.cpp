#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "settingswindow.h"

#include <QApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , iniFile(qAppName()+".ini")
{
    QString str = QApplication::applicationName();
    ui->setupUi(this);
    if (translator.load(":/i18n/"+qAppName()+"_"+iniFile.getLanguage()))
        qApp->installTranslator(&translator);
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
    SettingsWindow sw;
    sw.setModal(true);
    sw.exec();
}

void MainWindow::switchTranslator(const QString &Language)
{
//    qApp->removeTranslator(&translator);
//    if(translator.load(":/i18n/" + qApp->applicationName() + "_" + Language))
//        qApp->installTranslator(&translator);
}
