#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "ids/camera.h"
#include "cher/inifile.h"
#include "cher/language.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_actionSettings_triggered();

private:
    Ui::MainWindow *ui;
    std::shared_ptr<Camera> camera = nullptr;
    std::shared_ptr<IniFile> ini = nullptr;
    std::shared_ptr<Language> lang = nullptr;

protected:
    void changeEvent(QEvent *event) override;
};
#endif // MAINWINDOW_H
