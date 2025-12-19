#ifndef SETTINGSWINDOW_H
#define SETTINGSWINDOW_H

#include <QDialog>
#include "inifile.h"
#include "language.h"

namespace Ui {
class SettingsWindow;
}

class SettingsWindow : public QDialog
{
    Q_OBJECT

public:
    explicit SettingsWindow(IniFile &iniFile, Language &language, QWidget *parent = nullptr);
    ~SettingsWindow();

private slots:
    void on_comboBoxLanguage_currentIndexChanged(const QString &arg1);

    void on_buttonBox_accepted();

    void on_SettingsWindow_rejected();

protected:
    void changeEvent(QEvent *event) override;

private:
    Ui::SettingsWindow *ui;
    IniFile &iniFile;
    Language &language;
};

#endif // SETTINGSWINDOW_H
