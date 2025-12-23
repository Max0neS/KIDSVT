cmake_minimum_required(VERSION 3.20)
project(MemoryTest VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Core5Compat Svg)

include_directories(include)

# СНАЧАЛА создаём исполняемый файл
add_executable(MemoryTest
    include/CellFaultDialog.h
    include/FaultDelegate.h
    include/InfoWindow.h
    include/MainWindow.h
    include/Memory.h
    include/MemoryCell.h
    include/NotificationManager.h
    include/NotificationWidget.h
    include/style.h
    include/Tests.h
    include/TestWindow.h

    src/CellFaultDialog.cpp
    src/FaultDelegate.cpp
    src/InfoWindow.cpp
    src/main.cpp
    src/MainWindow.cpp
    src/Memory.cpp
    src/MemoryCell.cpp
    src/NotificationManager.cpp
    src/NotificationWidget.cpp
    src/style.cpp
    src/Tests.cpp
    src/TestWindow.cpp
    resources.qrc
)

target_link_libraries(MemoryTest PRIVATE
    Qt6::Widgets
    Qt6::Svg
)

if(WIN32)
    target_link_libraries(MemoryTest PRIVATE dwmapi)
endif()
