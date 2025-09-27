#include "mmocore/engine/rendering/null_renderer.hpp"

#include "mmocore/engine/core/logger.hpp"

namespace mmocore::engine::rendering {

using core::Logger;

NullRenderer::NullRenderer(std::string name) : name_(std::move(name)) {}

void NullRenderer::initialize() {
    Logger::warn(name_ + ": running without a real rendering backend.");
    initialized_ = true;
}

void NullRenderer::render_frame(std::chrono::nanoseconds) {
    if (!initialized_) {
        Logger::warn(name_ + ": render_frame called before initialize.");
    }
}

void NullRenderer::resize(std::uint32_t, std::uint32_t) {
    // No-op
}

void NullRenderer::shutdown() {
    if (initialized_) {
        Logger::info(name_ + ": shutting down.");
        initialized_ = false;
    }
}

}  // namespace mmocore::engine::rendering
