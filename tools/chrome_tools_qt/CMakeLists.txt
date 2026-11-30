cmake_minimum_required(VERSION 3.16)
project(chrome-tools-qt VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

add_executable(chrome-tools-qt
    src/main.cpp
    src/CliBridge.cpp
    src/HelpDialog.cpp
    src/WizardsDialog.cpp
    src/ProjectSettingsWidget.cpp
    src/ViewModeEditorWidget.cpp
    src/MainWindow.cpp
    src/MapEditorWidget.cpp
    src/DialogEditorWidget.cpp
    src/ScriptEditorWidget.cpp
    src/AssetBrowserWidget.cpp
    src/BlueprintEditorWidget.cpp
)

target_link_libraries(chrome-tools-qt PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)
