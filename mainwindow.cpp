#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "settingswindow.h"

// #include <peak_afl/peak_afl.hpp>
#include <peak/peak.hpp>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    iniFile(qAppName()+".ini")
{
    ui->setupUi(this);
    language.change(iniFile.getLanguage());

    // initialize IDS peak genericAPI library
    // peak::Library::Initialize();
    // peak::afl::library::Init();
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
    ui->pushButtonSettings->adjustSize();
}

void MainWindow::on_pushButtonSettings_clicked()
{
    SettingsWindow sw(iniFile, language);
    sw.setModal(true);
    sw.exec();
}
