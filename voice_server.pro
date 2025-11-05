QT       += core gui network multimedia texttospeech

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17
QMAKE_CXXFLAGS += -execution-charset:utf-8
QMAKE_CXXFLAGS += -source-charset:utf-8
# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    QsLog/QsLog.cpp \
    QsLog/QsLogDest.cpp \
    QsLog/QsLogDestConsole.cpp \
    QsLog/QsLogDestFile.cpp \
    QsLog/QsLogDestFunctor.cpp \
    agorartcmanager.cpp \
    agorartmmanager.cpp \
    audiorequestdialog.cpp \
    calldialog.cpp \
    clickablelabel.cpp \
    cmdhandler.cpp \
    commandprocessor.cpp \
    detectdialog.cpp \
    fileparser.cpp \
    main.cpp \
    mainwidget.cpp \
    pwdialog.cpp \
    settextdialog.cpp \
    speechdialog.cpp \
    timenotifier.cpp \
    weatherinfowidget.cpp

HEADERS += \
    QsLog/QsLog.h \
    QsLog/QsLogDest.h \
    QsLog/QsLogDestConsole.h \
    QsLog/QsLogDestFile.h \
    QsLog/QsLogDestFunctor.h \
    QsLog/QsLogDisableForThisFile.h \
    QsLog/QsLogLevel.h \
    agorartcmanager.h \
    agorartmmanager.h \
    audiorequestdialog.h \
    autoscrolltextedit.h \
    calldialog.h \
    clickablelabel.h \
    cmdhandler.h \
    commandprocessor.h \
    detectdialog.h \
    fileparser.h \
    mainwidget.h \
    pwdialog.h \
    qzipwriter_p.h \
    settextdialog.h \
    speechdialog.h \
    timenotifier.h \
    weatherinfowidget.h

FORMS += \
    audiorequestdialog.ui \
    calldialog.ui \
    detectdialog.ui \
    mainwidget.ui \
    pwdialog.ui \
    settextdialog.ui \
    speechdialog.ui \
    weatherinfowidget.ui
INCLUDEPATH += $$PWD/lib
DEPENDPATH += $$PWD/lib
INCLUDEPATH += $$PWD/include
include($$PWD/QXlsx/QXlsx.pri)
DEPENDPATH += $$PWD/include
LIBS += -L$$PWD/lib/ -lagora_rtc_sdk.dll

LIBS += -L$$PWD/lib/ -lagora_rtm_sdk.dll
LIBS += -L$$PWD/lib/ -lagora_rtm_sdk
# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
RC_ICONS = icon.ico
RESOURCES += \
    resource.qrc

DISTFILES += \
    QsLog/QsLog.pri \
    QXlsx/QXlsx.pri \
    images/background1.png

SUBDIRS += \
    QsLog/QsLogSharedLibrary.pro
