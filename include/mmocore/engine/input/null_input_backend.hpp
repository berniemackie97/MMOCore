#pragma once

#include "mmocore/engine/input/input_backend.hpp"

namespace mmocore::engine::input {

/**
 * @brief Fallback input backend that does nothing. Useful for headless tests.
 */
class NullInputBackend final : public InputBackend {
public:
    void initialize() override;
    void poll(std::chrono::nanoseconds delta_time) override;
    void shutdown() override;
};

}  // namespace mmocore::engine::input
