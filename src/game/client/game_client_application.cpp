#include "mmocore/game/client/game_client_application.hpp"

#include "mmocore/engine/audio/null_audio_backend.hpp"
#include "mmocore/engine/client/window_subsystem.hpp"
#include "mmocore/engine/core/logger.hpp"
#include "mmocore/engine/input/null_input_backend.hpp"
#include "mmocore/engine/rendering/null_renderer.hpp"
#include "mmocore/engine/rendering/vulkan_renderer.hpp"
#if defined(MMOCORE_ENABLE_SDL)
#include "mmocore/engine/window/sdl_window_backend.hpp"
#endif
#include "mmocore/engine/window/null_window_backend.hpp"
#include "mmocore/game/client/audio_system.hpp"
#include "mmocore/game/client/input_system.hpp"
#include "mmocore/game/client/render_system.hpp"

#include <chrono>
#include <iomanip>
#include <memory>
#include <sstream>

namespace mmocore::game::client {

namespace {

std::unique_ptr<engine::window::WindowBackend> create_window_backend() {
#if defined(MMOCORE_ENABLE_SDL)
    return std::make_unique<engine::window::SdlWindowBackend>();
#else
    return std::make_unique<engine::window::NullWindowBackend>();
#endif
}

std::unique_ptr<engine::rendering::RendererBackend> create_renderer_backend(bool prefer_vulkan) {
#if defined(MMOCORE_ENABLE_VULKAN)
    if (prefer_vulkan) {
        return std::make_unique<engine::rendering::VulkanRenderer>();
    }
    return std::make_unique<engine::rendering::NullRenderer>("NullRenderer (window lacks Vulkan)");
#else
    (void)prefer_vulkan;
    return std::make_unique<engine::rendering::NullRenderer>("NullRenderer (no Vulkan support)");
#endif
}

}  // namespace

using engine::core::Logger;

GameClientApplication::GameClientApplication()
    : engine::client::ClientApplication(engine::core::ApplicationConfig{
          "MMOCore Client",
          60.0,
          std::chrono::milliseconds{250},
          true}) {
    window_config_.title = "MMOCore Client";
}

void GameClientApplication::configure_subsystems(engine::client::SubsystemManager& manager) {
    if (!window_) {
        window_ = create_window_backend();
    }

    if (!input_) {
        input_ = std::make_unique<engine::input::NullInputBackend>();
    }

    if (!audio_) {
        audio_ = std::make_unique<engine::audio::NullAudioBackend>();
    }

    auto* window_backend = window_.get();
#if defined(MMOCORE_ENABLE_VULKAN)
    const bool window_supports_vulkan = window_backend != nullptr && window_backend->supports_vulkan();
#else
    const bool window_supports_vulkan = false;
#endif

    if (!renderer_) {
        renderer_ = create_renderer_backend(window_supports_vulkan);
        if (!window_supports_vulkan) {
            Logger::warn("Window backend does not expose Vulkan surfaces. Falling back to null renderer.");
        }
    }

    manager.add_subsystem(std::make_unique<engine::client::WindowSubsystem>(std::move(window_), window_config_));
    manager.add_subsystem(std::make_unique<InputSystem>(*input_));
    manager.add_subsystem(std::make_unique<AudioSystem>(*audio_));

    manager.add_subsystem(std::make_unique<RenderSystem>(*renderer_, *window_backend));
}

void GameClientApplication::on_startup() {
    Logger::info("Client systems online. Preparing gameplay subsystems.");
}

void GameClientApplication::on_frame(std::chrono::nanoseconds delta_time) {
    heartbeat_accumulator_ += delta_time;

    if (heartbeat_accumulator_ >= std::chrono::seconds{1}) {
        std::ostringstream oss;
        oss << "Client heartbeat. Ticks processed: " << tick_count();
        Logger::debug(oss.str());
        heartbeat_accumulator_ = std::chrono::nanoseconds::zero();
    }

    // TODO: Advance simulation, process player input and render the next frame.
}

void GameClientApplication::on_teardown() {
    Logger::info("Client systems shutting down. Releasing resources.");
}

}  // namespace mmocore::game::client
