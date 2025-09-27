#include "mmocore/engine/core/clock.hpp"

namespace mmocore::engine::core {

std::chrono::steady_clock::time_point SteadyClockSource::now() const {
    return std::chrono::steady_clock::now();
}

}  // namespace mmocore::engine::core
