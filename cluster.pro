QT       += core gui charts

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets printsupport

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    centroid.cpp \
    experiment.cpp \
    main.cpp \
    main_algorithm.cpp \
    mainwindow.cpp \
    minkowski_distance.cpp \
    qcustomplot.cpp

HEADERS += \
    centroid.h \
    experiment.h \
    main_algorithm.h \
    mainwindow.h \
    minkowski_distance.h \
    qcustomplot.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    data.txt \
    result.txt \
    result2.txt \
    working_on_idea.txt
