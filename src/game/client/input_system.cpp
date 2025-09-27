#include "mmocore/game/client/input_system.hpp"

#include "mmocore/engine/input/input_backend.hpp"
#include "mmocore/engine/core/logger.hpp"

namespace mmocore::game::client {

using engine::core::Logger;

InputSystem::InputSystem(engine::input::InputBackend& backend)
    : backend_(backend) {}

void InputSystem::initialize() {
    backend_.initialize();
    sampled_inputs_ = 0;
    Logger::info("InputSystem initialized.");
}

void InputSystem::update(std::chrono::nanoseconds delta_time) {
    backend_.poll(delta_time);
    ++sampled_inputs_;
}

void InputSystem::shutdown() {
    backend_.shutdown();
    Logger::info("InputSystem shutting down.");
}

}  // namespace mmocore::game::client
