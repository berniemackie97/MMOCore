#include "mmocore/engine/core/tick_rate_controller.hpp"

#include "mmocore/engine/core/clock.hpp"

#include <catch2/catch_test_macros.hpp>

namespace {

class ManualClock final : public mmocore::engine::core::ClockSource {
public:
    explicit ManualClock(std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now())
        : current_(start) {}

    std::chrono::steady_clock::time_point now() const override { return current_; }

    void advance(std::chrono::nanoseconds delta) { current_ += delta; }

private:
    std::chrono::steady_clock::time_point current_;
};

}  // namespace

TEST_CASE("TickRateController returns target delta for the first tick", "[core][tick]") {
    auto clock = std::make_shared<ManualClock>();
    const auto max_delta = std::chrono::milliseconds{200};

    mmocore::engine::core::TickRateController controller(60.0, max_delta, clock, {});

    const auto frame = controller.begin_tick();
    REQUIRE(frame.delta_time == controller.target_frame_duration());
}

TEST_CASE("TickRateController clamps large deltas to the configured maximum", "[core][tick]") {
    auto clock = std::make_shared<ManualClock>();
    const auto max_delta = std::chrono::milliseconds{200};

    mmocore::engine::core::TickRateController controller(30.0, max_delta, clock, {});

    controller.begin_tick();  // Prime controller.
    clock->advance(std::chrono::seconds{10});

    const auto frame = controller.begin_tick();
    REQUIRE(frame.delta_time == max_delta);
}

TEST_CASE("TickRateController sleeps for the remaining frame time", "[core][tick]") {
    auto clock = std::make_shared<ManualClock>();
    const auto max_delta = std::chrono::milliseconds{200};

    std::chrono::nanoseconds slept = std::chrono::nanoseconds::zero();
    mmocore::engine::core::TickRateController controller(
        20.0,
        max_delta,
        clock,
        [&](std::chrono::nanoseconds duration) {
            slept += duration;
        });

    const auto frame = controller.begin_tick();

    // Simulate the work finishing halfway through the frame.
    clock->advance(controller.target_frame_duration() / 2);
    controller.end_tick(frame);

    REQUIRE(slept == controller.target_frame_duration() / 2);
}
