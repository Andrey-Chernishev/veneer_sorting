#ifndef SETTINGSWINDOW_H
#define SETTINGSWINDOW_H

// #include "cher/camera.h"
#include <QDialog>

namespace Ui {
class SettingsWindow;
}

class SettingsWindow : public QDialog
{
    Q_OBJECT

public:
    // explicit SettingsWindow(Camera *camera, QWidget *parent = nullptr);
    explicit SettingsWindow(QWidget *parent = nullptr);
    ~SettingsWindow();

private slots:
    void on_comboBoxLanguage_currentIndexChanged(const QString &arg1);

    void on_buttonBox_accepted();

    void on_SettingsWindow_rejected();

    void on_spinFramerate_valueChanged(double arg1);

    void on_spinExposure_valueChanged(double arg1);

    void on_spinWidth_valueChanged(int arg1);

    void on_spinLeft_valueChanged(int arg1);

protected:
    void changeEvent(QEvent *event) override;

private:
    Ui::SettingsWindow *ui;
    // Camera *m_camera;
};

#endif // SETTINGSWINDOW_H
