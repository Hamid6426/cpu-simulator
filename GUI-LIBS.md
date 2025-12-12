# GUI Libs

## 1. QT

```
vcpkg install qt6
```

```
// CMakeLists.txt
cmake_minimum_required(VERSION 3.16)
project(cpu_scheduler_gui)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Core library
add_library(core STATIC ../core/scheduler.cpp)
target_include_directories(core PUBLIC ../core)

# Qt GUI
find_package(Qt6 COMPONENTS Widgets REQUIRED)

add_executable(cpu_gui main.cpp)
target_link_libraries(cpu_gui core Qt6::Widgets)
```

---

## 2. IMGUI

```
vcpkg install imgui
```

```
// CMakeLists.txt
add_executable(cpu_sim_gui src/gui/main.cpp)
target_link_libraries(cpu_sim_gui core imgui)
```

---

## 3. SDL2

```
vcpkg install sdl2 sdl2-image
```

```
// CMakeLists.txt
find_package(SDL2 REQUIRED)
include_directories(${SDL2_INCLUDE_DIRS})
add_executable(cpu_sim_gui src/gui/main.cpp)
target_link_libraries(cpu_sim_gui core ${SDL2_LIBRARIES})
```

---

## 4. WXWIDGETS

```
vcpkg install wxwidgets
```

```
// CMakeLists.txt
find_package(wxWidgets REQUIRED COMPONENTS core base)
include(${wxWidgets_USE_FILE})

add_executable(cpu_sim_gui src/gui/main.cpp)
target_link_libraries(cpu_sim_gui core ${wxWidgets_LIBRARIES})
```
