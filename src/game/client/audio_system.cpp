#include "mmocore/game/client/audio_system.hpp"

#include "mmocore/engine/audio/audio_backend.hpp"
#include "mmocore/engine/core/logger.hpp"

namespace mmocore::game::client {

using engine::core::Logger;

AudioSystem::AudioSystem(engine::audio::AudioBackend& backend)
    : backend_(backend) {}

void AudioSystem::initialize() {
    backend_.initialize();
    device_ready_ = true;
    Logger::info("AudioSystem initialized.");
}

void AudioSystem::update(std::chrono::nanoseconds delta_time) {
    if (!device_ready_) {
        Logger::warn("AudioSystem update skipped: device not ready.");
        return;
    }

    backend_.mix(delta_time);
}

void AudioSystem::shutdown() {
    backend_.shutdown();
    device_ready_ = false;
    Logger::info("AudioSystem shutting down.");
}

}  // namespace mmocore::game::client
