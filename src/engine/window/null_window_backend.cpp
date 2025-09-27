#include "mmocore/engine/window/null_window_backend.hpp"

#include "mmocore/engine/core/logger.hpp"

namespace mmocore::engine::window {

using engine::core::Logger;

void NullWindowBackend::initialize(const WindowConfig& config) {
    config_ = config;
    initialized_ = true;
    Logger::info("NullWindowBackend initialized. No visual output will be produced.");
}

void NullWindowBackend::poll_events() {
    if (!initialized_) {
        Logger::warn("NullWindowBackend poll_events called before initialization.");
    }
}

void NullWindowBackend::shutdown() {
    if (initialized_) {
        Logger::info("NullWindowBackend shutting down.");
        initialized_ = false;
    }
}

}  // namespace mmocore::engine::window
