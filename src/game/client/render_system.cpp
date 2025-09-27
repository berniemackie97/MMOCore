#include "mmocore/game/client/render_system.hpp"

#include "mmocore/engine/rendering/renderer_backend.hpp"
#include "mmocore/engine/window/window_backend.hpp"
#include "mmocore/engine/core/logger.hpp"

namespace mmocore::game::client {

using engine::core::Logger;

RenderSystem::RenderSystem(engine::rendering::RendererBackend& renderer,
                           engine::window::WindowBackend& window_backend)
    : renderer_(renderer), window_(window_backend) {}

void RenderSystem::initialize() {
    renderer_.set_window(&window_);
    renderer_.initialize();
    initialized_ = true;
    Logger::info("RenderSystem initialized using provided renderer backend.");
}

void RenderSystem::update(std::chrono::nanoseconds delta_time) {
    if (!initialized_) {
        Logger::warn("RenderSystem update invoked before initialization.");
        return;
    }

    renderer_.render_frame(delta_time);
}

void RenderSystem::shutdown() {
    renderer_.shutdown();
    initialized_ = false;
    Logger::info("RenderSystem shutdown complete.");
}

}  // namespace mmocore::game::client
