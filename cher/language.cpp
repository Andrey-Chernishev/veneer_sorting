#include "language.h"
#include <QApplication>

// Add to all window classes:
// .h:
// protected:
//     void changeEvent(QEvent *event) override;
//
// .cpp:
// void MainWindow::changeEvent(QEvent *event)
// {
//     if (event->type() == QEvent::LanguageChange) {
//         ui->retranslateUi(this);
//     }
// }

bool Language::change(const QString &newLanguage)
{
    language = newLanguage;
    qApp->removeTranslator(&translator);
    // if (translator.load(":/i18n/"+qAppName()+"_"+language))
    if (translator.load("lang/"+qAppName()+"_"+language))
    {
        qApp->installTranslator(&translator);
        return true;
    }
    return false;
}

const QString &Language::getLanguage() const
{
    return language;
}
