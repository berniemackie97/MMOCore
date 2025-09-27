#include "mmocore/engine/audio/null_audio_backend.hpp"

#include "mmocore/engine/core/logger.hpp"

namespace mmocore::engine::audio {

using core::Logger;

void NullAudioBackend::initialize() {
    Logger::info("NullAudioBackend initialized. No audio output will be produced.");
}

void NullAudioBackend::mix(std::chrono::nanoseconds) {
    // No-op
}

void NullAudioBackend::shutdown() {
    Logger::info("NullAudioBackend shutting down.");
}

}  // namespace mmocore::engine::audio
