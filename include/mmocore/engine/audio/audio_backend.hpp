#pragma once

#include <chrono>

namespace mmocore::engine::audio {

/**
 * @brief Abstract audio backend interface.
 */
class AudioBackend {
public:
    virtual ~AudioBackend() = default;

    virtual void initialize() = 0;
    virtual void mix(std::chrono::nanoseconds delta_time) = 0;
    virtual void shutdown() = 0;
};

}  // namespace mmocore::engine::audio
