#include "mmocore/engine/client/client_application.hpp"

#include "mmocore/engine/core/logger.hpp"

namespace mmocore::engine::client {

using core::Logger;

ClientApplication::ClientApplication(core::ApplicationConfig config,
                                     core::ClockSourcePtr clock,
                                     SleepFunction sleep)
    : core::Application(std::move(config), std::move(clock), std::move(sleep)) {}

void ClientApplication::on_initialize() {
    if (!configured_) {
        configure_subsystems(subsystem_manager_);
        configured_ = true;
    }

    subsystem_manager_.initialize_all();
    on_startup();
}

void ClientApplication::on_tick(std::chrono::nanoseconds delta_time) {
    subsystem_manager_.update_all(delta_time);
    on_frame(delta_time);
}

void ClientApplication::on_shutdown() {
    on_teardown();
    subsystem_manager_.shutdown_all();
    core::Application::on_shutdown();
}

void ClientApplication::on_startup() {
    Logger::debug("ClientApplication on_startup hook executed.");
}

void ClientApplication::on_teardown() {
    Logger::debug("ClientApplication on_teardown hook executed.");
}

}  // namespace mmocore::engine::client
