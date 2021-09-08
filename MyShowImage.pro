QT       += core gui
QMAKE_CXXFLAGS += /wd"4819"

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

Debug {
        contains(QMAKE_COMPILER_DEFINES, _WIN64) {
                LIBS += -L$$PWD/Depends/x64/            -lMVSDKmd
                LIBS += -L$$PWD/Depends/x64/	        -lImageConvert
                DESTDIR = ./Bin/x64
        }
        else {
                LIBS += -L$$PWD/Depends/win32/          -lMVSDKmd
                LIBS += -L$$PWD/Depends/win32/	        -lImageConvert
                DESTDIR = ./Bin/win32
        }
}

else {
        contains(QMAKE_COMPILER_DEFINES, _WIN64) {
                LIBS += -L$$PWD/Depends/x64/            -lMVSDKmd
                LIBS += -L$$PWD/Depends/x64/	        -lImageConvert
                DESTDIR = ./Bin/x64
        }
        else {
                LIBS += --L$$PWD/Depends/win32/         -lMVSDKmd
                LIBS += -L$$PWD/Depends/win32/	        -lImageConvert
                DESTDIR = ./Bin/win32
        }
}

INCLUDEPATH = ./Include

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    cframeinfolist.cpp \
    displayframethread.cpp \
    form.cpp \
    getframethread.cpp \
    main.cpp \
    mycammerwidget.cpp

HEADERS += \
    AcquisitionMode.h \
    cFrameInfo.h \
    cframeinfolist.h \
    displayframethread.h \
    form.h \
    getframethread.h \
    mycammerwidget.h

FORMS += \
    form.ui \
    mycammerwidget.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
