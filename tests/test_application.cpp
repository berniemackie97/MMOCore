#include "mmocore/engine/core/application.hpp"
#include "mmocore/engine/core/logger.hpp"

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <memory>
#include <vector>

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

class TestApplication final : public mmocore::engine::core::Application {
public:
    explicit TestApplication(std::shared_ptr<ManualClock> clock)
        : mmocore::engine::core::Application(mmocore::engine::core::ApplicationConfig{
              "Test Application",
              10.0,
              std::chrono::milliseconds{200},
              false},
              clock,
              [](std::chrono::nanoseconds) {}),
          clock_(std::move(clock)) {}

    void on_initialize() override { initialize_called = true; }

    void on_tick(std::chrono::nanoseconds delta_time) override {
        deltas.push_back(delta_time);
        ++ticks_processed;

        if (ticks_processed >= desired_ticks) {
            request_stop();
        }

        const auto target = std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::duration<double>(1.0 / config().target_tick_rate));
        clock_->advance(target);
    }

    void on_shutdown() override { shutdown_called = true; }

    std::size_t desired_ticks{3};
    std::size_t ticks_processed{0};
    bool initialize_called{false};
    bool shutdown_called{false};
    std::vector<std::chrono::nanoseconds> deltas;

private:
    std::shared_ptr<ManualClock> clock_;
};

}  // namespace

TEST_CASE("Application base class drives the configured number of ticks", "[core][application]") {
    auto clock = std::make_shared<ManualClock>();
    mmocore::engine::core::Logger::set_sink([](mmocore::engine::core::LogLevel, std::string_view) {});

    TestApplication app(clock);
    app.desired_ticks = 4;

    const int exit_code = app.run();

    REQUIRE(exit_code == 0);
    REQUIRE(app.initialize_called);
    REQUIRE(app.shutdown_called);
    REQUIRE(app.tick_count() == app.desired_ticks);
    REQUIRE(app.deltas.size() == app.desired_ticks);

    // Restore the default console logger for other tests.
    mmocore::engine::core::Logger::set_sink({});
}
