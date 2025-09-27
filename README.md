# MMOCore

MMOCore is a clean-room C++23 MMORPG engine prototype inspired by classic titles such as RuneScape, Conquer Online and Project Zomboid. The long-term goal is to provide a fully cross-platform client and dedicated server with a strong focus on readability, testability and maintainability.

## Guiding Principles
- Keep the engine reusable: the runtime, client loop, server stack and windowing/rendering/input/audio backends live in the `engine` module while game code depends on those abstractions.
- Target Windows, macOS and Linux from a single codebase by relying on modern ISO C++ and portable libraries.
- Offer beginner-friendly code: descriptive names, intentional comments and a strong unit test safety net.
- Embrace incremental development with continuous testing.

## Repository Layout
- `CMakeLists.txt` ? top-level build script.
- `cmake/` ? helper CMake modules used for dependency management.
- `include/mmocore/` ? public headers split between `engine/` and `game/` APIs.
- `src/engine/` ? reusable engine/runtime code (core loop, window subsystem, rendering/input/audio backends, networking).
- `src/game/` ? MMO-specific glue that wires gameplay subsystems into the engine.
- `src/apps/` ? thin executables for the game client and dedicated server.
- `tests/` ? Catch2-powered unit tests executed via CTest.
- `docs/` ? reference documentation for contributors.

## Quick Start
1. **Configure** the project
   ```sh
   cmake -S . -B build
   ```
2. **Build** the debug binaries
   ```sh
   cmake --build build --config Debug
   ```
3. **Run the automated tests**
   ```sh
   ctest --test-dir build -C Debug --output-on-failure
   ```

On single-configuration generators (e.g., Ninja, Unix Makefiles) omit `--config Debug`.

### Renderer & Window Backends
- Vulkan is enabled automatically when the SDK is detected. Pass `-DMMOCore_ENABLE_VULKAN=OFF` to fall back to the null renderer.
- SDL2 is fetched automatically to provide the cross-platform window backend. Pass `-DMMOCore_ENABLE_SDL=OFF` to build headless with the null window backend.
- The engine keeps rendering/input/audio/window backends pluggable so that future iterations can integrate native or third-party implementations without touching gameplay code.

## Next Steps
- Replace the placeholder renderer/input/audio/window backends with production-ready implementations.
- Extend the networking layer beyond the loopback transport and define the serialization/protocol surface.
- Flesh out tooling and gameplay systems on top of the reusable engine APIs.

Refer to `docs/` for deeper architectural notes and onboarding guidance.
