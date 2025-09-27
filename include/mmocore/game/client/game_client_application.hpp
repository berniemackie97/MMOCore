#pragma once

#include "mmocore/engine/audio/audio_backend.hpp"
#include "mmocore/engine/client/client_application.hpp"
#include "mmocore/engine/client/subsystem_manager.hpp"
#include "mmocore/engine/client/window_subsystem.hpp"
#include "mmocore/engine/input/input_backend.hpp"
#include "mmocore/engine/rendering/renderer_backend.hpp"
#include "mmocore/engine/window/window_backend.hpp"

#include <memory>

namespace mmocore::game::client {

/**
 * @brief Game-specific client application that wires engine subsystems together.
 */
class GameClientApplication final : public engine::client::ClientApplication {
public:
    GameClientApplication();

protected:
    void configure_subsystems(engine::client::SubsystemManager& manager) override;
    void on_startup() override;
    void on_frame(std::chrono::nanoseconds delta_time) override;
    void on_teardown() override;

private:
    std::unique_ptr<engine::window::WindowBackend> window_;
    std::unique_ptr<engine::rendering::RendererBackend> renderer_;
    std::unique_ptr<engine::input::InputBackend> input_;
    std::unique_ptr<engine::audio::AudioBackend> audio_;

    engine::window::WindowConfig window_config_{};
    std::chrono::nanoseconds heartbeat_accumulator_{std::chrono::nanoseconds::zero()};
};

}  // namespace mmocore::game::client
