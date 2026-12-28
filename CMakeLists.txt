cmake_minimum_required(VERSION 3.19)
project(Utools-gui LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets LinguistTools Network Gui)

qt_standard_project_setup()

qt_add_executable(Utools-gui
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)

qt_add_translations(
    TARGETS Utools-gui
    TS_FILES Utools-gui_zh_CN.ts
)

target_link_libraries(Utools-gui
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Network
        Qt::Gui
)

install(TARGETS Utools-gui
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Utools-gui
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
