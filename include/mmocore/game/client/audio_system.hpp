#pragma once

#include "mmocore/engine/client/client_subsystem.hpp"

namespace mmocore::engine::audio {
class AudioBackend;
}

namespace mmocore::game::client {

/**
 * @brief Audio subsystem that drives the configured audio backend.
 */
class AudioSystem final : public engine::client::ClientSubsystem {
public:
    explicit AudioSystem(engine::audio::AudioBackend& backend);

    void initialize() override;
    void update(std::chrono::nanoseconds delta_time) override;
    void shutdown() override;

    [[nodiscard]] bool device_ready() const noexcept { return device_ready_; }

private:
    engine::audio::AudioBackend& backend_;
    bool device_ready_{false};
};

}  // namespace mmocore::game::client
