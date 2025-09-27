#pragma once

#include <chrono>

namespace mmocore::engine::input {

/**
 * @brief Abstract input backend. Concrete implementations wrap platform APIs.
 */
class InputBackend {
public:
    virtual ~InputBackend() = default;

    virtual void initialize() = 0;
    virtual void poll(std::chrono::nanoseconds delta_time) = 0;
    virtual void shutdown() = 0;
};

}  // namespace mmocore::engine::input
