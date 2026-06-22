QT       += core gui sql network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    borc_2377.cpp \
    giris_2377.cpp \
    kitap_2377.cpp \
    main.cpp \
    main_2377.cpp \
    odunc_al_2377.cpp \
    odunc_ver_2377.cpp \
    uye_2377.cpp

HEADERS += \
    borc_2377.h \
    giris_2377.h \
    kitap_2377.h \
    main_2377.h \
    odunc_al_2377.h \
    odunc_ver_2377.h \
    uye_2377.h

FORMS += \
    borc_2377.ui \
    giris_2377.ui \
    kitap_2377.ui \
    main_2377.ui \
    odunc_al_2377.ui \
    odunc_ver_2377.ui \
    uye_2377.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    kaynak_2377.qrc
