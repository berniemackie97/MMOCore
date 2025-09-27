#pragma once

#include "mmocore/engine/core/application_config.hpp"
#include "mmocore/engine/core/clock.hpp"
#include "mmocore/engine/core/tick_rate_controller.hpp"

#include <atomic>
#include <cstdint>

namespace mmocore::engine::core {

/**
 * @brief Base class shared by all engine applications (client, tools, dedicated servers).
 *
 * Derived applications implement domain-specific initialization and tick behaviour while this
 * class manages the fixed-step loop semantics.
 */
class Application {
public:
    using SleepFunction = TickRateController::SleepFunction;

    explicit Application(ApplicationConfig config,
                         ClockSourcePtr clock = nullptr,
                         SleepFunction sleep = {});
    virtual ~Application() = default;

    int run();

    [[nodiscard]] std::uint64_t tick_count() const noexcept { return tick_counter_; }

protected:
    virtual void on_initialize();
    virtual void on_tick(std::chrono::nanoseconds delta_time) = 0;
    virtual void on_shutdown();

    void request_stop() noexcept;
    [[nodiscard]] bool is_running() const noexcept { return running_; }
    [[nodiscard]] const ApplicationConfig& config() const noexcept { return config_; }
    [[nodiscard]] ClockSourcePtr clock() const noexcept { return clock_; }

private:
    ApplicationConfig config_;
    ClockSourcePtr clock_;
    SleepFunction sleep_;
    bool running_{false};
    std::uint64_t tick_counter_{0};
};

}  // namespace mmocore::engine::core
