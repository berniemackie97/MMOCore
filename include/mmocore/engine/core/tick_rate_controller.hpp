#pragma once

#include "mmocore/engine/core/clock.hpp"

#include <chrono>
#include <functional>
#include <memory>

namespace mmocore::engine::core {

/**
 * @brief Output from TickRateController::begin_tick describing the current frame.
 */
struct TickFrame {
    std::chrono::steady_clock::time_point start_time;
    std::chrono::nanoseconds delta_time;
    std::chrono::nanoseconds target_frame_duration;
};

/**
 * @brief Drives deterministic fixed-step simulation updates for both client and server.
 */
class TickRateController {
public:
    using SleepFunction = std::function<void(std::chrono::nanoseconds)>;

    TickRateController(double ticks_per_second,
                       std::chrono::nanoseconds max_delta,
                       ClockSourcePtr clock,
                       SleepFunction sleep);

    TickFrame begin_tick();
    void end_tick(const TickFrame& frame);

    [[nodiscard]] double ticks_per_second() const noexcept { return ticks_per_second_; }
    [[nodiscard]] std::chrono::nanoseconds target_frame_duration() const noexcept { return target_frame_duration_; }

    static SleepFunction default_sleep();

private:
    double ticks_per_second_;
    std::chrono::nanoseconds target_frame_duration_;
    std::chrono::nanoseconds max_delta_;
    ClockSourcePtr clock_;
    SleepFunction sleep_;
    std::chrono::steady_clock::time_point previous_tick_time_{};
    bool has_previous_tick_{false};
};

}  // namespace mmocore::engine::core
