QT += widgets
CONFIG += c++11
TEMPLATE = app
TARGET = EventFilterDemo

SOURCES += \
    main.cpp \
    digitfilter.cpp \
    hotkeyfilter.cpp \
    mainwindow.cpp

HEADERS += \
    digitfilter.h \
    hotkeyfilter.h \
    mainwindow.h

msvc {
    QMAKE_CXXFLAGS += /utf-8
}
