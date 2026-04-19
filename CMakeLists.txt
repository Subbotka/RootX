cmake_minimum_required(VERSION 3.16)

project(RootX VERSION 0.1 LANGUAGES CXX)

add_compile_options(-fPIC)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/Models/Ui")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(ROOT_DIR "$ENV{HOME}/root_install")
find_package(ROOT REQUIRED PATHS ${ROOT_DIR})

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets WebEngineCore WebEngineWidgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets WebEngineCore WebEngineWidgets)

set(PROJECT_SOURCES
    main.cpp
    app_img.qrc
    Models/Lib/TCanvasWidget.cpp
    Models/Src/mainwindow.cpp
    Models/Src/fileFolder.cpp
    Models/Src/objects.cpp
    Models/Src/imagecontroller.cpp
    Models/Src/elements.cpp
    Models/Src/gamelauncher.cpp
    Models/Src/loading.cpp
    Models/Src/notify.cpp
    Models/Src/folderobject.cpp
    Models/Head/mainwindow.h
    Models/Head/objects.h
    Models/Head/imagecontroller.h
    Models/Head/elements.h
    Models/Head/gamelauncher.h
    Models/Head/loading.h
    Models/Head/notify.h
    Models/Ui/mainwindow.ui
    Models/Ui/objects.ui
    Models/Ui/loading.ui
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_add_executable(RootX
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
else()
    if(ANDROID)
        add_library(RootX SHARED ${PROJECT_SOURCES})
    else()
        add_executable(RootX ${PROJECT_SOURCES})
    endif()
endif()

target_include_directories(RootX PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")

target_link_libraries(RootX
    PRIVATE
        Qt${QT_VERSION_MAJOR}::Widgets
        Qt${QT_VERSION_MAJOR}::WebEngineCore
        Qt${QT_VERSION_MAJOR}::WebEngineWidgets
        ROOT::Core
        ROOT::RIO
        ROOT::Tree
        ROOT::Gpad
        ROOT::Geom
        ROOT::ROOTWebDisplay
        ROOT::WebGui6
)

set_target_properties(RootX PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS RootX
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(RootX)
endif()
