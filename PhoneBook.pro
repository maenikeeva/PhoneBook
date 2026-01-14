QT += core gui widgets

TARGET = PhoneBook
TEMPLATE = app

CONFIG += c++11


SOURCES += \
    CONTACT.cpp \
    FILE.cpp \
    QTfile.cpp \
    database.cpp \
    main.cpp \
    mainwindow.cpp \
    qtcontact.cpp \
    qtfile.cpp

HEADERS += \
    CONTACT.h \
    FILE.h \
    QTfile.h \
    database.h \
    mainwindow.h \
    qtcontact.h \
    qtfile.h

CONFIG += debug
