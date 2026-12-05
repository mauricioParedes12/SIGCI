cmake_minimum_required(VERSION 3.21)

project(SIGCI
    VERSION 0.1.0
    DESCRIPTION "Sistema de Gestion y Control de Inventarios"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 REQUIRED COMPONENTS
    Quick
    QuickControls2
    Sql
)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(SIGCI
    src/main.cpp
    include/database/DatabaseManager.hpp
    src/database/DatabaseManager.cpp
)

set_source_files_properties(
    gui/Main.qml
    PROPERTIES QT_RESOURCE_ALIAS Main.qml
)

qt_add_qml_module(SIGCI
    URI SIGCI
    VERSION 1.0

    QML_FILES
        gui/Main.qml
)

target_include_directories(SIGCI PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(SIGCI PRIVATE
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::Sql
)
