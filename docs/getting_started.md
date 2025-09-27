# Getting Started

Welcome to MMOCore! This guide walks you through preparing your development environment and explains the conventions we follow across the codebase.

## Prerequisites
- A C++23-capable compiler (MSVC 19.3+, Clang 16+, GCC 13+).
- CMake 3.26 or newer.
- Ninja or your platform's native build tools (Visual Studio on Windows, Make on Unix).
- Vulkan SDK (optional, required for the Vulkan renderer backend).
- Git (optional but recommended).

## Building the Project
```sh
cmake -S . -B build
cmake --build build --config Debug
```

Disable optional backends explicitly when needed:
```sh
cmake -S . -B build \
  -DMMOCore_ENABLE_VULKAN=OFF \
  -DMMOCore_ENABLE_SDL=OFF
```

### macOS & Linux Notes
Use Clang or GCC with the Ninja generator for the fastest iteration:
```sh
cmake -S . -B build -G Ninja
cmake --build build
```

### Windows Notes
The default generator targets Visual Studio 2022. Pass `-A x64` explicitly if your environment defaults to Win32.

## Running the Tests
```sh
ctest --test-dir build -C Debug --output-on-failure
```

Tests are required for new features whenever it is reasonable to provide coverage. Follow the existing naming style (`test_<system>.cpp`) when adding cases. Recent examples show how to validate the client subsystem lifecycle, the window subsystem and the networking manager without relying on real hardware.

## Directory Conventions
- `include/mmocore/engine/` ? reusable engine APIs (core loop, windowing, subsystems, backends, networking).
- `include/mmocore/game/` ? game-specific extensions that plug into the engine.
- `src/engine/` ? engine implementation.
- `src/game/` ? game-layer code that orchestrates subsystems and gameplay.
- `src/apps/` ? executable entry points.
- `tests/` ? unit tests mirroring the engine/game layout.
- `docs/` ? design notes and onboarding guides.

## Coding Standards
- Prefer expressive names (`current_player_health` over `cph`).
- Keep functions focused; extract helpers when behaviour grows complex.
- Add concise comments explaining *why* the code exists when it is not obvious.
- Stick to RAII for resource management and avoid raw owning pointers.
- Favour standard library facilities (`std::vector`, `std::string`) over manual memory management.

## Contributing Workflow
1. Create a topic branch.
2. Write code and accompanying tests.
3. Build and run `ctest` locally.
4. Format/organise includes (tooling will be added in a future update).
5. Submit a reviewable change with a summary of the behaviour and test results.

Welcome aboard, and happy hacking!
