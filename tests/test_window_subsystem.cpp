#include "mmocore/engine/client/window_subsystem.hpp"
#include "mmocore/engine/window/window_backend.hpp"

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <cstdint>

namespace {

class TestWindowBackend final : public mmocore::engine::window::WindowBackend {
public:
    void initialize(const mmocore::engine::window::WindowConfig& config) override {
        config_ = config;
        initialized = true;
    }

    void poll_events() override { ++polls; }

    void shutdown() override { initialized = false; }

    void* native_handle() noexcept override { return nullptr; }
    std::uint32_t width() const noexcept override { return config_.width; }
    std::uint32_t height() const noexcept override { return config_.height; }

    bool initialized{false};
    std::size_t polls{0};

private:
    mmocore::engine::window::WindowConfig config_{};
};

}  // namespace

TEST_CASE("WindowSubsystem controls lifetime of the window backend", "[client][window]") {
    auto backend = std::make_unique<TestWindowBackend>();
    auto* backend_ptr = backend.get();

    mmocore::engine::client::WindowSubsystem subsystem(std::move(backend),
                                                       mmocore::engine::window::WindowConfig{});

    subsystem.initialize();
    REQUIRE(backend_ptr->initialized);

    subsystem.update(std::chrono::milliseconds{16});
    REQUIRE(backend_ptr->polls == 1);

    subsystem.shutdown();
    REQUIRE_FALSE(backend_ptr->initialized);
}
