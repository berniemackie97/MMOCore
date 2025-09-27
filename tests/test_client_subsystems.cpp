#include "mmocore/engine/client/subsystem_manager.hpp"
#include "mmocore/engine/client/client_subsystem.hpp"

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <memory>
#include <stdexcept>

namespace {

class ProbeSubsystem final : public mmocore::engine::client::ClientSubsystem {
public:
    void initialize() override { initialized = true; }
    void update(std::chrono::nanoseconds delta_time) override {
        last_delta = delta_time;
        ++updates;
    }
    void shutdown() override { shut_down = true; }

    bool initialized{false};
    bool shut_down{false};
    std::chrono::nanoseconds last_delta{std::chrono::nanoseconds::zero()};
    std::size_t updates{0};
};

}  // namespace

TEST_CASE("SubsystemManager enforces lifecycle ordering", "[client][subsystems]") {
    mmocore::engine::client::SubsystemManager manager;
    auto subsystem = std::make_unique<ProbeSubsystem>();
    auto* subsystem_ptr = subsystem.get();

    manager.add_subsystem(std::move(subsystem));
    REQUIRE(manager.subsystem_count() == 1);

    REQUIRE_THROWS_AS(manager.update_all(std::chrono::milliseconds{16}), std::logic_error);

    manager.initialize_all();
    REQUIRE(subsystem_ptr->initialized);

    manager.update_all(std::chrono::milliseconds{16});
    REQUIRE(subsystem_ptr->updates == 1);

    manager.shutdown_all();
    REQUIRE(subsystem_ptr->shut_down);
}
