#pragma once

#include "mmocore/engine/client/client_subsystem.hpp"

#include <chrono>
#include <cstddef>

namespace mmocore::engine::input {
class InputBackend;
}

namespace mmocore::game::client {

/**
 * @brief Input subsystem that polls the selected input backend.
 */
class InputSystem final : public engine::client::ClientSubsystem {
public:
    explicit InputSystem(engine::input::InputBackend& backend);

    void initialize() override;
    void update(std::chrono::nanoseconds delta_time) override;
    void shutdown() override;

    [[nodiscard]] std::size_t sampled_input_count() const noexcept { return sampled_inputs_; }

private:
    engine::input::InputBackend& backend_;
    std::size_t sampled_inputs_{0};
};

}  // namespace mmocore::game::client
