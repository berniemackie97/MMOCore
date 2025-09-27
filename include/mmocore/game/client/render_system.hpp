#pragma once

#include "mmocore/engine/client/client_subsystem.hpp"

#include <string>

namespace mmocore::engine::rendering {
class RendererBackend;
}

namespace mmocore::engine::window {
class WindowBackend;
}

namespace mmocore::game::client {

/**
 * @brief Rendering subsystem that delegates to the selected renderer backend.
 */
class RenderSystem final : public engine::client::ClientSubsystem {
public:
    RenderSystem(engine::rendering::RendererBackend& renderer,
                 engine::window::WindowBackend& window_backend);

    void initialize() override;
    void update(std::chrono::nanoseconds delta_time) override;
    void shutdown() override;

private:
    engine::rendering::RendererBackend& renderer_;
    engine::window::WindowBackend& window_;
    bool initialized_{false};
};

}  // namespace mmocore::game::client
