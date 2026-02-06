#ifndef SETTINGSWINDOW_H
#define SETTINGSWINDOW_H

#include <QDialog>
#include <QGraphicsRectItem>

#include "ids/camera.h"
#include "cher/inifile.h"
#include "cher/language.h"

namespace Ui {
class SettingsWindow;
}

class SettingsWindow : public QDialog
{
    Q_OBJECT

public:
    // explicit SettingsWindow(Camera *camera, QWidget *parent = nullptr);
    explicit SettingsWindow(Camera *_camera, IniFile *_ini, Language *_lang, QWidget *parent = nullptr);
    ~SettingsWindow();

private slots:
    void on_comboBoxLanguage_currentIndexChanged(const QString &arg1);

    void on_buttonBox_accepted();

    void on_SettingsWindow_rejected();

    void on_spinFramerate_valueChanged(double arg1);

    void on_spinExposure_valueChanged(double arg1);

    void on_spinWidth_valueChanged(int arg1);

    void on_spinLeft_valueChanged(int arg1);

    void on_SliderOffsetX_valueChanged(int arg1);

    void on_SliderWidth_valueChanged(int arg1);

    void on_SliderOffsetY_valueChanged(int arg1);

    void on_SliderHeight_valueChanged(int arg1);

    void on_spinHeight_valueChanged(int arg1);

    void on_spinTop_valueChanged(int arg1);

protected:
    void changeEvent(QEvent *event) override;

private:
    Ui::SettingsWindow *ui;
    // std::shared_ptr<Camera> camera = nullptr;
    // std::shared_ptr<IniFile> ini = nullptr;
    // std::shared_ptr<Language> lang = nullptr;
    Camera *camera;
    IniFile *ini;
    Language *lang;
    QRect m_greenRect;
    void updateGreenRect();
};

#endif // SETTINGSWINDOW_H
