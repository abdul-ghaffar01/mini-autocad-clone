cmake_minimum_required(VERSION 3.20)
project(MiniAutoCAD VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Qt6 packages
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Svg PrintSupport)

set(SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/Canvas.cpp
    src/Scene.cpp
    src/ToolManager.cpp
    src/PropertiesPanel.cpp
    src/FileOps.cpp
    src/tools/BaseTool.cpp
    src/tools/SelectTool.cpp
    src/tools/LineTool.cpp
    src/tools/RectTool.cpp
    src/tools/CircleTool.cpp
    src/tools/EllipseTool.cpp
    src/tools/PolylineTool.cpp
    src/tools/TextTool.cpp
    src/items/LineItem.cpp
    src/items/RectItem.cpp
    src/items/CircleItem.cpp
    src/items/EllipseItem.cpp
    src/items/PolylineItem.cpp
    src/items/TextItem.cpp
)

set(HEADERS
    src/MainWindow.h
    src/Canvas.h
    src/Scene.h
    src/ToolManager.h
    src/PropertiesPanel.h
    src/FileOps.h
    src/tools/BaseTool.h
    src/tools/SelectTool.h
    src/tools/LineTool.h
    src/tools/RectTool.h
    src/tools/CircleTool.h
    src/tools/EllipseTool.h
    src/tools/PolylineTool.h
    src/tools/TextTool.h
    src/items/LineItem.h
    src/items/RectItem.h
    src/items/CircleItem.h
    src/items/EllipseItem.h
    src/items/PolylineItem.h
    src/items/TextItem.h
)

add_executable(MiniAutoCAD ${SOURCES} ${HEADERS})

target_include_directories(MiniAutoCAD PRIVATE src)

target_link_libraries(MiniAutoCAD PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Svg
    Qt6::PrintSupport
)

# macOS bundle
set_target_properties(MiniAutoCAD PROPERTIES
    MACOSX_BUNDLE TRUE
    MACOSX_BUNDLE_GUI_IDENTIFIER com.miniautocad.app
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
)
