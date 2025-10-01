TEMPLATE = app
CONFIG += console c++11
CONFIG += app_bundle
QT += widgets

CONFIG += main.cpp

HEADERS += \
    CPU/ALU.h \
    CPU/Control.h \
    CPU/CPU.h \
    CPU/OperationMacros.h

SOURCES += \
    main.cpp




#unix:!macx: LIBS += -L$$PWD/../Libraries/SFML-2.5.1/lib/ -lsfml-graphics

#INCLUDEPATH += $$PWD/../Libraries/SFML-2.5.1/include/SFML/Graphics
#DEPENDPATH += $$PWD/../Libraries/SFML-2.5.1/include/SFML/Graphics

#unix:!macx: LIBS += -L$$PWD/../Libraries/SFML-2.5.1/lib/ -lsfml-window

#INCLUDEPATH += $$PWD/../Libraries/SFML-2.5.1/include/SFML/Window
#DEPENDPATH += $$PWD/../Libraries/SFML-2.5.1/include/SFML/Window

#win32:CONFIG(release, debug|release): LIBS += -L$$PWD/../Libraries/SFML-2.5.1/lib/release/ -lsfml-system
#else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/../Libraries/SFML-2.5.1/lib/debug/ -lsfml-system
#else:unix: LIBS += -L$$PWD/../Libraries/SFML-2.5.1/lib/ -lsfml-system

#INCLUDEPATH += $$PWD/../Libraries/SFML-2.5.1/include/SFML/System
#DEPENDPATH += $$PWD/../Libraries/SFML-2.5.1/include/SFML/System
