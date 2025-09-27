#pragma once

#include "mmocore/engine/client/client_subsystem.hpp"

#include <chrono>
#include <memory>
#include <vector>

namespace mmocore::engine::client {

/**
 * @brief Container responsible for owning and updating client subsystems in a deterministic order.
 */
class SubsystemManager {
public:
    using SubsystemPtr = std::unique_ptr<ClientSubsystem>;

    SubsystemManager() = default;
    ~SubsystemManager();

    SubsystemManager(const SubsystemManager&) = delete;
    SubsystemManager& operator=(const SubsystemManager&) = delete;
    SubsystemManager(SubsystemManager&&) noexcept = default;
    SubsystemManager& operator=(SubsystemManager&&) noexcept = default;

    void add_subsystem(SubsystemPtr subsystem);

    void initialize_all();
    void update_all(std::chrono::nanoseconds delta_time);
    void shutdown_all() noexcept;

    [[nodiscard]] std::size_t subsystem_count() const noexcept;

private:
    std::vector<SubsystemPtr> subsystems_;
    bool initialized_{false};
};

}  // namespace mmocore::engine::client
