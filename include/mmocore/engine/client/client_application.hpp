#pragma once

#include "mmocore/engine/client/subsystem_manager.hpp"
#include "mmocore/engine/core/application.hpp"

namespace mmocore::engine::client {

/**
 * @brief Engine-provided base class that manages client subsystems.
 */
class ClientApplication : public core::Application {
public:
    explicit ClientApplication(core::ApplicationConfig config,
                               core::ClockSourcePtr clock = nullptr,
                               SleepFunction sleep = {});
    ~ClientApplication() override = default;

protected:
    /** Allow derived classes to register subsystems before initialization. */
    virtual void configure_subsystems(SubsystemManager& manager) = 0;

    /** Hook invoked after subsystems are initialized. */
    virtual void on_startup();

    /** Hook invoked every frame after subsystem updates. */
    virtual void on_frame(std::chrono::nanoseconds delta_time) = 0;

    /** Hook invoked before subsystems shutdown. */
    virtual void on_teardown();

    [[nodiscard]] SubsystemManager& subsystem_manager() noexcept { return subsystem_manager_; }
    [[nodiscard]] const SubsystemManager& subsystem_manager() const noexcept { return subsystem_manager_; }

    void on_initialize() final;
    void on_tick(std::chrono::nanoseconds delta_time) final;
    void on_shutdown() final;

private:
    SubsystemManager subsystem_manager_{};
    bool configured_{false};
};

}  // namespace mmocore::engine::client
