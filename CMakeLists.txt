cmake_minimum_required(VERSION 3.16)
project(cpu_scheduler)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Core library
add_library(core STATIC src/core/scheduler.cpp)
target_include_directories(core PUBLIC src/core)

# CLI executable
add_executable(cpu_sim_cli src/cli/main.cpp)
target_link_libraries(cpu_sim_cli core)
target_include_directories(cpu_sim_cli PUBLIC src/core)

# GUI executable
add_executable(cpu_sim_gui
    src/gui/main.cpp
    src/core/scheduler.cpp
    src/core/scheduler.h
    external/imgui/imgui.cpp
    external/imgui/imgui_draw.cpp
    external/imgui/imgui_tables.cpp
    external/imgui/imgui_widgets.cpp
    external/imgui/backends/imgui_impl_win32.cpp
    external/imgui/backends/imgui_impl_opengl3.cpp
)

target_link_libraries(cpu_sim_gui core opengl32 gdi32 dwmapi)

target_include_directories(cpu_sim_gui PUBLIC
    src/core
    external/imgui
    external/imgui/backends
)