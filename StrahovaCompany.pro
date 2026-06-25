QT += core gui widgets sql

CONFIG += c++17

# Назва виконуваного файлу та тип проєкту
TARGET = StrahovaCompany
TEMPLATE = app

# Кодування вихідних файлів — UTF-8
CONFIG += utf8_source

SOURCES += \
    main.cpp \
    domain/person.cpp \
    domain/client.cpp \
    domain/staff.cpp \
    domain/insurancepolicy.cpp \
    domain/policies.cpp \
    db/databasemanager.cpp \
    ui/loginwindow.cpp \
    ui/registerdialog.cpp \
    ui/clientdialog.cpp \
    ui/policydialog.cpp \
    ui/claimdialog.cpp \
    ui/aboutdialog.cpp \
    ui/settingsdialog.cpp \
    ui/mainwindow.cpp

HEADERS += \
    domain/person.h \
    domain/client.h \
    domain/staff.h \
    domain/insurancepolicy.h \
    domain/policies.h \
    db/databasemanager.h \
    ui/loginwindow.h \
    ui/registerdialog.h \
    ui/clientdialog.h \
    ui/policydialog.h \
    ui/claimdialog.h \
    ui/aboutdialog.h \
    ui/settingsdialog.h \
    ui/mainwindow.h

RESOURCES += \
    resources/resources.qrc

# Правила розгортання за замовчуванням
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
