#pragma once

#include "mmocore/engine/audio/audio_backend.hpp"

namespace mmocore::engine::audio {

/**
 * @brief Fallback audio backend that discards all audio work.
 */
class NullAudioBackend final : public AudioBackend {
public:
    void initialize() override;
    void mix(std::chrono::nanoseconds delta_time) override;
    void shutdown() override;
};

}  // namespace mmocore::engine::audio
