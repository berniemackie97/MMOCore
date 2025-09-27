#pragma once

#include "mmocore/engine/window/window_backend.hpp"

namespace mmocore::engine::window {

/**
 * @brief Headless window backend used for automated testing or server builds.
 */
class NullWindowBackend final : public WindowBackend {
public:
    void initialize(const WindowConfig& config) override;
    void poll_events() override;
    void shutdown() override;

    [[nodiscard]] void* native_handle() noexcept override { return nullptr; }
    [[nodiscard]] std::uint32_t width() const noexcept override { return config_.width; }
    [[nodiscard]] std::uint32_t height() const noexcept override { return config_.height; }

#if defined(MMOCORE_ENABLE_VULKAN)
    [[nodiscard]] bool supports_vulkan() const noexcept override { return false; }
#endif

private:
    WindowConfig config_{};
    bool initialized_{false};
};

}  // namespace mmocore::engine::window
