cmake_minimum_required(VERSION 3.16)
project(SEA_AuditDashboard VERSION 2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Core Gui Network Concurrent)

set(SOURCES
    main.cpp
    SystemCollector.cpp
    StyleTheme.cpp
    DashboardWindow.cpp
    widgets/GaugeWidget.cpp
    widgets/MetricCard.cpp
    widgets/SectionHeader.cpp
    widgets/ProcessTable.cpp
    widgets/NetworkPanel.cpp
    widgets/StorageBar.cpp
)

set(HEADERS
    SystemCollector.h
    StyleTheme.h
    DashboardWindow.h
    widgets/GaugeWidget.h
    widgets/MetricCard.h
    widgets/SectionHeader.h
    widgets/ProcessTable.h
    widgets/NetworkPanel.h
    widgets/StorageBar.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Widgets
    Qt6::Core
    Qt6::Gui
    Qt6::Network
    Qt6::Concurrent
)

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
