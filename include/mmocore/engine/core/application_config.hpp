#pragma once

#include <chrono>
#include <string>

namespace mmocore::engine::core {

/**
 * @brief Configuration values shared by all engine-driven applications.
 *
 * The configuration object keeps runtime settings small and intentional so that
 * bootstrapping logic remains approachable for new contributors.
 */
struct ApplicationConfig {
    /** Human-readable name used for window titles, logs and telemetry. */
    std::string application_name;

    /** Target number of ticks (simulation steps) per second. Must be positive. */
    double target_tick_rate;

    /**
     * Maximum delta that will be delivered to a single tick. Deltas larger than
     * this value are clamped to avoid giant simulation steps after a stall.
     */
    std::chrono::nanoseconds max_tick_delta;

    /** Optional flag that allows headless builds to silence the console logger. */
    bool enable_console_logging;

    ApplicationConfig(
        std::string name = "MMOCore",
        double tick_rate = 30.0,
        std::chrono::nanoseconds max_delta = std::chrono::milliseconds{250},
        bool console_logging = true);

    /** Throws std::invalid_argument when configuration values are unacceptable. */
    void validate() const;
};

}  // namespace mmocore::engine::core
