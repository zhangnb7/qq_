QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

LIBS +=\
    -lWs2_32
SOURCES += \
    chardialog.cpp \
    ckernel.cpp \
    frienditem.cpp \
    friendlist.cpp \
    main.cpp \
    loindialog.cpp \
    mediator02/INetMediator02.cpp \
    mediator02/TcpClientMediator02.cpp \
    mediator02/TcpServerMediator02.cpp \
    mediator02/UdpMediator02.cpp \
    net02/TcpClient02.cpp \
    net02/TcpServer02.cpp \
    net02/Udp02.cpp

HEADERS += \
    chardialog.h \
    ckernel.h \
    frienditem.h \
    friendlist.h \
    loindialog.h \
    mediator02/INetMediator02.h \
    mediator02/TcpClientMediator02.h \
    mediator02/TcpServerMediator02.h \
    mediator02/UdpMediator02.h \
    net02/INet02.h \
    net02/TcpClient02.h \
    net02/TcpServer02.h \
    net02/Udp02.h \
    net02/netmacro02.h

FORMS += \
    chardialog.ui \
    frienditem.ui \
    friendlist.ui \
    loindialog.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    res.qrc
