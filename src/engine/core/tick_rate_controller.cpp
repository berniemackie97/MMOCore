#include "mmocore/engine/core/tick_rate_controller.hpp"

#include "mmocore/engine/core/clock.hpp"

#include <cmath>
#include <stdexcept>
#include <thread>

namespace mmocore::engine::core {

TickRateController::TickRateController(double ticks_per_second,
                                       std::chrono::nanoseconds max_delta,
                                       ClockSourcePtr clock,
                                       SleepFunction sleep)
    : ticks_per_second_(ticks_per_second),
      target_frame_duration_(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::duration<double>(1.0 / ticks_per_second))),
      max_delta_(max_delta),
      clock_(std::move(clock)),
      sleep_(std::move(sleep)) {
    if (!(ticks_per_second_ > 0.0)) {
        throw std::invalid_argument("Tick rate must be strictly positive.");
    }

    if (max_delta_ <= std::chrono::nanoseconds::zero()) {
        throw std::invalid_argument("Maximum delta must be positive.");
    }

    if (!clock_) {
        clock_ = std::make_shared<SteadyClockSource>();
    }

    if (!sleep_) {
        sleep_ = default_sleep();
    }
}

TickFrame TickRateController::begin_tick() {
    const auto now = clock_->now();

    if (!has_previous_tick_) {
        has_previous_tick_ = true;
        previous_tick_time_ = now;
        return TickFrame{now, target_frame_duration_, target_frame_duration_};
    }

    auto delta = std::chrono::duration_cast<std::chrono::nanoseconds>(now - previous_tick_time_);
    previous_tick_time_ = now;

    if (delta < std::chrono::nanoseconds::zero()) {
        delta = std::chrono::nanoseconds::zero();
    }

    if (delta > max_delta_) {
        delta = max_delta_;
    }

    return TickFrame{now, delta, target_frame_duration_};
}

void TickRateController::end_tick(const TickFrame& frame) {
    const auto end_time = clock_->now();
    const auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end_time - frame.start_time);

    if (elapsed < frame.target_frame_duration) {
        sleep_(frame.target_frame_duration - elapsed);
    }
}

TickRateController::SleepFunction TickRateController::default_sleep() {
    return [](std::chrono::nanoseconds duration) {
        if (duration > std::chrono::nanoseconds::zero()) {
            std::this_thread::sleep_for(duration);
        }
    };
}

}  // namespace mmocore::engine::core
