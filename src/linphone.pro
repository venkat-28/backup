QT += core gui widgets quick quickwidgets

TARGET = linphone
TEMPLATE = app

CONFIG += c++11
QMAKE_CXXFLAGS_WARN_ON = -Wall -Wno-unused-parameter -Wno-unused-variable

SOURCES += main.cpp\
    ciws_core.cpp \
    numpad_adpass_tab.cpp \
    password_change.cpp \
    record_settings.cpp \
    ui/config_authentication.cpp \
    ui/configure.cpp \
    ui/cust_conf.cpp \
    ui/numpad.cpp \
    ui/accountpreferences.cpp\
    proxy.cpp \
    ui/numpad_tab.cpp


HEADERS  += \
    ciws_core.h \
    numpad_adpass_tab.h \
    password_change.h \
    record_settings.h \
    ui/UpwardComboBox.h \
    ui/config_authentication.h \
    ui/configure.h \
    ui/cust_conf.h \
    ui/numpad.h \
    ui/accountpreferences.h\
    proxy.h \
    ui/numpad_tab.h

FORMS    += \
    numpad_adpass_tab.ui \
    password_change.ui \
    record_settings.ui \
    ui/accountpreferences.ui \
    ui/config_authentication.ui \
    ui/configure.ui \
    ui/cust_conf.ui \
    ui/numpad.ui \
    ui/numpad_tab.ui

INCLUDEPATH = \
    /home/user/venkat/linphone-sdk-5.4.4/liblinphone/include \
    /home/user/venkat/linphone-sdk-5.4.4/mediastreamer2/include \
    /home/user/venkat/linphone-sdk-5.4.4/ortp/include \
    /home/user/venkat/linphone-sdk-5.4.4/bctoolbox/include \
    /home/user/venkat/linphone-sdk-5.4.4/belle-sip/include \
    /home/user/venkat/linphone-sdk-5.4.4/bzrtp/include \
    /home/user/venkat/linphone-sdk-5.4.4/belr/include \
    ui \
    models


LIBS += -L/home/user/venkat/linphone-sdk-5.4.4/build/lib \
-llinphone \
-lmediastreamer2 \
-lortp \
-lspeex \
-lspeexdsp \
-lz \
-lsrtp2 \
-lbelle-sip \
-lbelr \
-lbzrtp \
-lxml2 \
-ljsoncpp \
-lasound \
-lpulse \
-lbctoolbox \
-lpthread


# INCLUDEPATH += /media/user/rootfs/usr/local/include
# LIBS += -L/media/user/rootfs/usr/local/lib -llinphone -lpthread  -lmediastreamer2  -lortp -lspeex -lspeexdsp  -lz  -lsrtp2 -lbelle-sip -lbelr -lbzrtp -lxml2 -lbctoolbox-tester -lsqlite3 -ljsoncpp  -lasound -lpulse  -lbctoolbox -lmbedtls -lmbedcrypto -lmbedx509

#LIBS += -llinphone -lpthread -lmediastreamer -lbellesip  -lortp -lspeex -ljsoncpp
#INCLUDEPATH += ui models

#macx:LIBS+= -L/usr/local/lib
#macx:INCLUDEPATH += /usr/local/include

RESOURCES += \
    ui/images.qrc
