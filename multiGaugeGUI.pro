QT       += core gui network
QT += serialport
QT += bluetooth
QT += graphs

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    src/BLEController.cpp \
    src/Dispatcher.cpp \
    src/MyComboDiv.cpp \
    src/MyComboOffset.cpp \
    src/MyComboSample.cpp \
    src/MyComboSource.cpp \
    src/MyLCDnumber.cpp \
    src/MyLED.cpp \
    src/MyOszi.cpp \
    src/logwindow.cpp \
    src/main.cpp \
    src/mainwindow.cpp

HEADERS += \
    include/APIData.h \
    include/BLEController.h \
    include/Dispatcher.h \
    include/MyComboDiv.h \
    include/MyComboOffset.h \
    include/MyComboSample.h \
    include/MyComboSource.h \
    include/MyLCDnumber.h \
    include/MyLED.h \
    include/MyOszi.h \
    include/logwindow.h \
    include/mainwindow.h

FORMS += \
    form/logwindow.ui \
    form/mainwindow.ui

INCLUDEPATH += include/

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    form/ressources.qrc \
    ressources.qrc

DISTFILES += \
    README.md \
    doc/README-de.md \
    icons/arrowBlue.png \
    icons/arrowGray.png \
    icons/arrowGray1.png \
    icons/arrowGray2.png \
    icons/arrowGray3.png \
    icons/arrowGray4.png \
    icons/arrowGreen.png \
    icons/arrowRed.png \
    icons/arrowYellow.png \
    icons/btIconOff_48x48.png \
    icons/btIconOn_48x48.png \
    icons/info.png \
    icons/led_black_32x32.png \
    icons/led_green_32x32.png \
    icons/led_red_32x32.png \
    icons/led_yellow_32x32.png \
    icons/ok.png \
    icons/settings.png \
    icons/start.png \
    icons/stop.png \
    icons/warning.png
