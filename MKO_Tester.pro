QT       += core gui widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = MKO_Tester_Qt
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    presenter.cpp \
    filetesting.cpp \
    main.cpp \
    mainwindow.cpp \
    WDMTMKv2.cpp \
    manualtesting.cpp \
    radartesting.cpp \
    tmk_file.cpp \
    tmk_main.cpp \
    tmk_manual.cpp \
    tmk_radar.cpp \
    tmk_utils.cpp

HEADERS += \
    presenter.h \
    filetesting.h \
    mainwindow.h \
    WDMTMKv2.h \
    manualtesting.h \
    radartesting.h \
    tmk_driver.h \
    tmk_file.h \
    tmk_main.h \
    tmk_manual.h \
    tmk_radar.h \
    tmk_utils.h \
    tmk_variables.h \

FORMS += \
    filetesting.ui \
    mainwindow.ui \
    manualtesting.ui \
    radartesting.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target


# Настройки для Windows
win32 {
    LIBS += -luser32 -lkernel32
}

# Кодировка файлов
CODECFORSRC = UTF-8

DISTFILES += \
    MKO_Tester

TARGET = MKO_Tester
TEMPLATE = app
QT += widgets
RESOURCES += resources.qrc
