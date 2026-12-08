
set(CMAKE_AUTOMOC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

find_package(Qt6 COMPONENTS Widgets REQUIRED)

# All application code except main(), so tests can link against it
add_library(
    pacgen_core STATIC
    pacgen.cpp
    controller.cpp
    gui/controlPanel.cpp
    gui/packetPanel.cpp
    gui/messagePanel.cpp
    gui/tab/tabApp.cpp
    gui/tab/tabLink.cpp
    gui/tab/tabInternet.cpp
    gui/tab/tabTransport.cpp
)

target_include_directories(pacgen_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}" "${PROJECT_BINARY_DIR}")
target_link_libraries(pacgen_core PUBLIC Qt6::Widgets)

add_executable(Pacgen main.cpp)
target_link_libraries(Pacgen PRIVATE pacgen_core)
