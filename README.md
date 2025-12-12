# CPU Scheduling Simulator

A CPU scheduling simulator with both CLI and GUI front-ends.
Core scheduling logic is shared between the interfaces.

## Tooling

- MinGW
- imgui
- msys2 mingw64 terminal - becuase make file doesn't work with msys
- pacman (optional)
- mingw-w64-x86_64-cmake
- vscode + .vscode tools

# Tooling Verification

```bash
echo $MSYSTEM
gcc --version
g++ --version
ls external/imgui
```

## Guides

- Check VCPKG.md for package manager installation
- Check GUI-LIBS for basic GUI Library installation and CMakeLists

## Build and Run

### CLI

#### BUILD

rm -rf build
cmake -G "MinGW Makefiles" -S . -B build
cmake --build build

```
./build/bin/cpu_sim_cli.exe   # CLI interface
./build/bin/cpu_sim_gui.exe   # GUI interface (when implemented)
```

## Entry Point

1. CLI: src/cli/main.cpp → main()
2. GUI: src/gui/main.cpp → main()

## Structure

```
cpu_scheduler/
├─ external
│  ├─ imgui/
|  |   └─ backend/
├─ src/
│  ├─ core/          # Core logic (scheduler.cpp / scheduler.h)
|  |   ├─ scheduler.cpp
|  |   └─ scheduler.h
│  ├─ cli/           # CLI front-end (main.cpp)
|  |   └─ main.cpp
│  └─ gui/           # GUI front-end (main.cpp)
|      └─ main.cpp
├─ bin/              # Compiled executables
├─ build/            # CMake build directory
├─ CMakeLists.md     # ONLY 1 AT ROOT
├─ GUI-LIBS.md
├─ README.md
├─ VCPKG.md
```

- Core library: Handles scheduling algorithms and metrics.
- CLI/GUI: Independent front-ends using the core logic.
