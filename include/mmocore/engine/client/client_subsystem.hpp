#pragma once

#include <chrono>

namespace mmocore::engine::client {

/**
 * @brief Interface implemented by engine-driven client subsystems (rendering, input, audio, ...).
 */
class ClientSubsystem {
public:
    virtual ~ClientSubsystem() = default;

    /** Called during application initialization. */
    virtual void initialize() = 0;

    /** Called once per tick to advance the subsystem state. */
    virtual void update(std::chrono::nanoseconds delta_time) = 0;

    /** Called during shutdown to release resources. */
    virtual void shutdown() = 0;
};

}  // namespace mmocore::engine::client
