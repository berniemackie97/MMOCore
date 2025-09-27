#pragma once

#include "mmocore/engine/client/client_subsystem.hpp"
#include "mmocore/engine/window/window_backend.hpp"

#include <memory>

namespace mmocore::engine::client {

/**
 * @brief Client subsystem responsible for owning the presentation window.
 */
class WindowSubsystem final : public ClientSubsystem {
public:
    WindowSubsystem(std::unique_ptr<window::WindowBackend> backend,
                    window::WindowConfig config);

    void initialize() override;
    void update(std::chrono::nanoseconds delta_time) override;
    void shutdown() override;

    [[nodiscard]] window::WindowBackend& backend() noexcept { return *backend_; }
    [[nodiscard]] const window::WindowBackend& backend() const noexcept { return *backend_; }

private:
    std::unique_ptr<window::WindowBackend> backend_;
    window::WindowConfig config_;
    bool initialized_{false};
};

}  // namespace mmocore::engine::client
