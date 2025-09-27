#include "mmocore/engine/client/window_subsystem.hpp"

#include "mmocore/engine/core/logger.hpp"

#include <stdexcept>

namespace mmocore::engine::client {

using engine::core::Logger;

WindowSubsystem::WindowSubsystem(std::unique_ptr<window::WindowBackend> backend,
                                 window::WindowConfig config)
    : backend_(std::move(backend)), config_(std::move(config)) {
    if (!backend_) {
        throw std::invalid_argument("WindowSubsystem requires a valid backend instance.");
    }
}

void WindowSubsystem::initialize() {
    backend_->initialize(config_);
    initialized_ = true;
    Logger::info("WindowSubsystem initialized window " + config_.title + '.');
}

void WindowSubsystem::update(std::chrono::nanoseconds) {
    backend_->poll_events();
}

void WindowSubsystem::shutdown() {
    backend_->shutdown();
    initialized_ = false;
    Logger::info("WindowSubsystem shutdown complete.");
}

}  // namespace mmocore::engine::client
