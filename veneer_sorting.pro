QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    inifile.cpp \
    language.cpp \
    main.cpp \
    mainwindow.cpp \
    settingswindow.cpp

HEADERS += \
    inifile.h \
    language.h \
    mainwindow.h \
    settingswindow.h

FORMS += \
    mainwindow.ui \
    settingswindow.ui

TRANSLATIONS += \
    Lang/veneer_sorting_ru_RU.ts \
    Lang/veneer_sorting_be_BY.ts \
    Lang/veneer_sorting_zh_CN.ts \
    Lang/veneer_sorting_ja_JP.ts \
    Lang/veneer_sorting_pt_PT.ts

CONFIG += lrelease
CONFIG += embed_translations

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    ../build-veneer_sorting-Desktop-Debug/veneer_sorting.ini \
    Lang/veneer_sorting_be_BY.ts \
    Lang/veneer_sorting_en_US.ts \
    Lang/veneer_sorting_ja_JP.ts \
    Lang/veneer_sorting_pt_PT.ts \
    Lang/veneer_sorting_ru_RU.ts \
    Lang/veneer_sorting_zh_CN.ts \
    veneer_sorting.ini \
    veneer_sorting_be_BY.ts
