#include "mmocore/engine/core/application.hpp"

#include "mmocore/engine/core/logger.hpp"

#include <exception>
#include <string>

namespace mmocore::engine::core {

Application::Application(ApplicationConfig config,
                         ClockSourcePtr clock,
                         SleepFunction sleep)
    : config_(std::move(config)),
      clock_(std::move(clock)),
      sleep_(std::move(sleep)) {
    config_.validate();

    if (!clock_) {
        clock_ = std::make_shared<SteadyClockSource>();
    }

    if (!sleep_) {
        sleep_ = TickRateController::default_sleep();
    }
}

int Application::run() {
    TickRateController tick_controller(config_.target_tick_rate, config_.max_tick_delta, clock_, sleep_);

    running_ = true;
    tick_counter_ = 0;

    Logger::info(config_.application_name + " starting up.");

    bool initialized = false;
    try {
        on_initialize();
        initialized = true;

        while (running_) {
            const TickFrame frame = tick_controller.begin_tick();

            on_tick(frame.delta_time);
            ++tick_counter_;

            if (running_) {
                tick_controller.end_tick(frame);
            }
        }
    } catch (const std::exception& ex) {
        Logger::error(std::string{"Unhandled exception in application loop: "} + ex.what());
        running_ = false;
        if (initialized) {
            try {
                on_shutdown();
            } catch (const std::exception& shutdown_ex) {
                Logger::error(std::string{"Shutdown handler threw: "} + shutdown_ex.what());
            }
        }
        throw;
    } catch (...) {
        Logger::critical("Unhandled non-standard exception in application loop.");
        running_ = false;
        if (initialized) {
            try {
                on_shutdown();
            } catch (...) {
                Logger::critical("Shutdown handler threw a non-standard exception.");
            }
        }
        throw;
    }

    if (initialized) {
        on_shutdown();
    }

    Logger::info(config_.application_name + " stopped.");
    return 0;
}

void Application::on_initialize() {
    Logger::debug(config_.application_name + " initialization hook called.");
}

void Application::on_shutdown() {
    Logger::debug(config_.application_name + " shutdown hook called.");
}

void Application::request_stop() noexcept {
    running_ = false;
}

}  // namespace mmocore::engine::core
