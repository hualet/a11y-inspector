cmake_minimum_required(VERSION 3.21)

project(a11y-inspector
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Gui Quick Qml Widgets)
qt_standard_project_setup(REQUIRES 6.6)

# DTK6 Declarative (pulls in Dtk6Core, Dtk6Gui, Qt6::Qml/Quick)
find_package(Dtk6Declarative REQUIRED)
find_package(Dtk6Widget REQUIRED)

# AT-SPI2 (no CMake config, use pkg-config)
find_package(PkgConfig REQUIRED)
pkg_check_modules(ATSPI2 REQUIRED IMPORTED_TARGET atspi-2)
pkg_check_modules(GOBJECT REQUIRED IMPORTED_TARGET gobject-2.0)

# ---- Executable ----
qt_add_executable(a11y-inspector
    src/main.cpp
    src/AtspiCore/AtspiBridge.h
    src/AtspiCore/AtspiBridge.cpp
    src/AtspiCore/AtspiHandle.h
    src/AtspiCore/AtspiHandle.cpp
    src/AtspiCore/AtspiEventListener.h
    src/AtspiCore/AtspiEventListener.cpp
    src/AtspiCore/HotkeyManager.h
    src/AtspiCore/HotkeyManager.cpp
    src/models/AccessibleTreeModel.h
    src/models/AccessibleTreeModel.cpp
    src/models/EventMonitorModel.h
    src/models/EventMonitorModel.cpp
    src/models/BookmarkStore.h
    src/models/BookmarkStore.cpp
    src/models/InterfaceInspector.h
    src/models/InterfaceInspector.cpp
    src/models/inspector/AtspiUtils.h
    src/models/inspector/InspectorSection.h
    src/models/inspector/AccessibleInspector.h
    src/models/inspector/AccessibleInspector.cpp
    src/models/inspector/ApplicationInspector.h
    src/models/inspector/ApplicationInspector.cpp
    src/models/inspector/ComponentInspector.h
    src/models/inspector/ComponentInspector.cpp
    src/models/inspector/ActionInspector.h
    src/models/inspector/ActionInspector.cpp
    src/models/inspector/TextInspector.h
    src/models/inspector/TextInspector.cpp
    src/models/inspector/ValueInspector.h
    src/models/inspector/ValueInspector.cpp
    src/models/inspector/SelectionInspector.h
    src/models/inspector/SelectionInspector.cpp
    src/models/inspector/DocumentInspector.h
    src/models/inspector/DocumentInspector.cpp
    src/models/inspector/ImageInspector.h
    src/models/inspector/ImageInspector.cpp
    src/models/inspector/HypertextInspector.h
    src/models/inspector/HypertextInspector.cpp
    src/models/inspector/TableInspector.h
    src/models/inspector/TableInspector.cpp
    src/models/inspector/TableCellInspector.h
    src/models/inspector/TableCellInspector.cpp
    src/models/inspector/EditableTextInspector.h
    src/models/inspector/EditableTextInspector.cpp
    src/Highlighter.h
    src/Highlighter.cpp
)

# ---- QML module (linked into the executable) ----
# Theme is a QML singleton (pragma Singleton); mark it so the qt_add_qml_module
# registers it as one instead of an instantiable type.
set_source_files_properties(src/qml/Theme.qml
    PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

qt_add_qml_module(a11y-inspector
    URI A11yInspector
    VERSION 1.0
    QML_FILES
        src/qml/Theme.qml
        src/qml/main.qml
        src/qml/TreePanel.qml
        src/qml/InterfacePanel.qml
        src/qml/EventMonitorPanel.qml
        src/qml/BookmarksMenu.qml
        src/qml/BookmarksDialog.qml
        src/qml/HighlightOverlay.qml
        src/qml/components/SectionCard.qml
        src/qml/components/KVRow.qml
        src/qml/components/StateChip.qml
        src/qml/sections/AccessibleSection.qml
        src/qml/sections/ActionSection.qml
        src/qml/sections/ComponentSection.qml
        src/qml/sections/DocumentSection.qml
        src/qml/sections/ImageSection.qml
        src/qml/sections/EditableTextSection.qml
        src/qml/sections/HypertextSection.qml
        src/qml/sections/TableSection.qml
        src/qml/sections/TableCellSection.qml
        src/qml/sections/TextSection.qml
        src/qml/sections/ValueSection.qml
        src/qml/sections/ApplicationSection.qml
        src/qml/sections/SelectionSection.qml
    RESOURCES
        src/qml/images/role-placeholder.svg
)

target_link_libraries(a11y-inspector PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Quick
    Qt6::Qml
    Qt6::Widgets
    Dtk6::Declarative
    Dtk6::Widget
    PkgConfig::ATSPI2
    PkgConfig::GOBJECT
)

target_include_directories(a11y-inspector PRIVATE
    src
    src/AtspiCore
    src/models
    ${ATSPI2_INCLUDE_DIRS}
)

target_compile_definitions(a11y-inspector PRIVATE
    QT_DISABLE_DEPRECATED_BEFORE=0x060000
)

# Let QML engine find org.deepin.dtk at runtime (system path is searched by
# default; be explicit so it also works from the build dir).
set_target_properties(a11y-inspector PROPERTIES
    QT_QML_IMPORT_PATH "/usr/lib/x86_64-linux-gnu/qt6/qml"
)

install(TARGETS a11y-inspector RUNTIME DESTINATION bin)
