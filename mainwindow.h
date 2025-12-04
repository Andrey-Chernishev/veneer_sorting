#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTranslator>
#include "inifile.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void switchTranslator(const QString& filename);

private slots:
    void on_pushButtonSettings_clicked();

private:
    Ui::MainWindow *ui;
    QTranslator translator;
    IniFile iniFile;

protected:
    void changeEvent(QEvent *event) override;
};
#endif // MAINWINDOW_H
