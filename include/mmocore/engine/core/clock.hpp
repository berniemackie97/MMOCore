#pragma once

#include <chrono>
#include <memory>

namespace mmocore::engine::core {

/**
 * @brief Dependency-injection friendly time source for deterministic tests.
 */
class ClockSource {
public:
    virtual ~ClockSource() = default;
    virtual std::chrono::steady_clock::time_point now() const = 0;
};

using ClockSourcePtr = std::shared_ptr<const ClockSource>;

/**
 * @brief Production clock implementation backed by std::chrono::steady_clock.
 */
class SteadyClockSource final : public ClockSource {
public:
    std::chrono::steady_clock::time_point now() const override;
};

}  // namespace mmocore::engine::core
