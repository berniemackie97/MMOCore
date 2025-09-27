# Architecture Overview

This document captures the high-level structure of MMOCore so that new contributors can reason about the engine without reading every source file.

## Layered Layout
- **Engine Runtime (`mmocore_engine`)** ? foundational systems shared by tools, the game client and the dedicated server. It provides application lifetime management, deterministic timing, logging, window/subsystem orchestration, renderer/input/audio backends and the networking fabric.
- **Game Modules (`mmocore_game_client` / `mmocore_game_server`)** ? MMO-specific glue that wires gameplay logic into the engine APIs without polluting the reusable runtime.
- **Applications (`src/apps/`)** ? thin binaries that host the game client or the dedicated server by delegating to the appropriate game module.

Public headers are organised beneath `include/mmocore/engine/` and `include/mmocore/game/`, keeping the engine reusable while allowing game code to extend it cleanly.

## Lifecycle Flow
1. The executable constructs the requested game application (`GameClientApplication`, `GameServerApplication`).
2. The base `engine::core::Application` validates configuration and instantiates a `TickRateController` to maintain fixed-step simulation timing.
3. Each loop iteration:
   - `begin_tick()` measures the elapsed time using the injected `ClockSource`.
   - The engine-specific delegate (`ClientApplication`/`ServerApplication`) updates subsystems or networking.
   - `end_tick()` sleeps for the remaining frame budget to honour the target tick rate.
4. `request_stop()` shuts down the loop and the application releases resources in reverse order.

The client relies on `engine::client::SubsystemManager` to update the window subsystem first, followed by input, audio and rendering. Rendering backends receive the active window handle (SDL2 today, null fallback otherwise) so that Vulkan swapchain integration can happen without touching gameplay code. The server owns an `engine::server::NetworkManager`, which pumps transport events into callback hooks implemented by the game module.

## Rendering, Windowing, Input and Audio
The engine exposes abstract backends (`RendererBackend`, `WindowBackend`, `InputBackend`, `AudioBackend`). SDL2 provides the default cross-platform window implementation and automatically falls back to the headless backend when SDL is disabled or unavailable. The renderer factory prefers Vulkan when the SDK is present, otherwise running with the null renderer to keep automated environments stable. Platform-specific implementations can be plugged in by providing new backend classes.

## Networking
`NetworkManager` coordinates the selected transport (currently a loopback transport for local testing) and dispatches events to pluggable `NetworkEventListener` implementations. This keeps the server logic agnostic of the underlying I/O strategy while allowing the tests to validate behaviour without real networking stacks.

## Testing
Time and sleeping are injected via `ClockSource` and `TickRateController::SleepFunction`, enabling deterministic unit tests. Client subsystems (including the new window subsystem) are tested to ensure lifecycle ordering and ownership behaviour, and the networking tests exercise connection, broadcast and listener dispatch semantics in isolation from real networking stacks.

## Planned Extensions
- **Rendering and Asset Pipeline** ? solidify the Vulkan backend, add windowing integration, hot-reloadable assets and headless rendering paths.
- **Networking** ? replace the loopback transport with an async socket backend (e.g., ASIO/libuv), define binary protocols and introduce authentication.
- **Simulation Framework** ? layer an ECS-driven gameplay model on top of the engine runtime.
- **Tooling** ? offline asset processing, world editing tools and automation harnesses that reuse the engine libraries.

Each significant subsystem will come with its own design document under `docs/` and dedicated automated tests as it evolves.
