#include "mmocore/engine/input/null_input_backend.hpp"

#include "mmocore/engine/core/logger.hpp"

namespace mmocore::engine::input {

using core::Logger;

void NullInputBackend::initialize() {
    Logger::info("NullInputBackend initialized. No input will be captured.");
}

void NullInputBackend::poll(std::chrono::nanoseconds) {
    // No-op
}

void NullInputBackend::shutdown() {
    Logger::info("NullInputBackend shutting down.");
}

}  // namespace mmocore::engine::input
