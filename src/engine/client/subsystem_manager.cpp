#include "mmocore/engine/client/subsystem_manager.hpp"

#include "mmocore/engine/core/logger.hpp"

#include <stdexcept>

namespace mmocore::engine::client {

using core::Logger;

SubsystemManager::~SubsystemManager() {
    shutdown_all();
}

void SubsystemManager::add_subsystem(SubsystemPtr subsystem) {
    if (!subsystem) {
        throw std::invalid_argument("Subsystem pointer cannot be null.");
    }

    if (initialized_) {
        throw std::logic_error("Cannot add subsystem after initialization.");
    }

    subsystems_.emplace_back(std::move(subsystem));
}

void SubsystemManager::initialize_all() {
    if (initialized_) {
        throw std::logic_error("Subsystems already initialized.");
    }

    for (auto& subsystem : subsystems_) {
        subsystem->initialize();
    }

    initialized_ = true;
}

void SubsystemManager::update_all(std::chrono::nanoseconds delta_time) {
    if (!initialized_) {
        throw std::logic_error("Subsystems must be initialized before updating.");
    }

    for (auto& subsystem : subsystems_) {
        subsystem->update(delta_time);
    }
}

void SubsystemManager::shutdown_all() noexcept {
    if (!initialized_) {
       return;
    }

    for (auto it = subsystems_.rbegin(); it != subsystems_.rend(); ++it) {
        if (*it) {
            try {
                (*it)->shutdown();
            } catch (const std::exception& ex) {
                Logger::error(std::string{"Subsystem shutdown error: "} + ex.what());
            } catch (...) {
                Logger::error("Subsystem shutdown encountered an unknown exception.");
            }
        }
    }

    initialized_ = false;
}

std::size_t SubsystemManager::subsystem_count() const noexcept {
    return subsystems_.size();
}

}  // namespace mmocore::engine::client
