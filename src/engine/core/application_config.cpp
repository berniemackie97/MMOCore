#include "mmocore/engine/core/application_config.hpp"

#include <sstream>
#include <stdexcept>

namespace mmocore::engine::core {

ApplicationConfig::ApplicationConfig(
    std::string name,
    double tick_rate,
    std::chrono::nanoseconds max_delta,
    bool console_logging)
    : application_name(std::move(name)),
      target_tick_rate(tick_rate),
      max_tick_delta(max_delta),
      enable_console_logging(console_logging) {}

void ApplicationConfig::validate() const {
    if (application_name.empty()) {
        throw std::invalid_argument("Application name cannot be empty.");
    }

    if (!(target_tick_rate > 0.0)) {
        throw std::invalid_argument("Target tick rate must be strictly positive.");
    }

    if (max_tick_delta <= std::chrono::nanoseconds::zero()) {
        throw std::invalid_argument("Maximum tick delta must be positive.");
    }
}

}  // namespace mmocore::engine::core
