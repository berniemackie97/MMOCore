#pragma once

#include "mmocore/engine/window/window_backend.hpp"

#include <vector>

struct SDL_Window;

namespace mmocore::engine::window {

/**
 * @brief SDL-powered window backend that supports Vulkan surfaces.
 */
class SdlWindowBackend final : public WindowBackend {
public:
    SdlWindowBackend();
    ~SdlWindowBackend() override;

    void initialize(const WindowConfig& config) override;
    void poll_events() override;
    void shutdown() override;

    [[nodiscard]] void* native_handle() noexcept override;
    [[nodiscard]] std::uint32_t width() const noexcept override;
    [[nodiscard]] std::uint32_t height() const noexcept override;

#if defined(MMOCORE_ENABLE_VULKAN)
    [[nodiscard]] bool supports_vulkan() const noexcept override { return true; }
    [[nodiscard]] std::vector<const char*> vulkan_instance_extensions() const override;
    [[nodiscard]] VkSurfaceKHR create_vulkan_surface(VkInstance instance) override;
#endif

    [[nodiscard]] SDL_Window* sdl_window() noexcept { return window_; }

private:
    void ensure_sdl_initialized();
    void shutdown_sdl();

    SDL_Window* window_{nullptr};
    WindowConfig config_{};
    bool owns_sdl_{false};
};

}  // namespace mmocore::engine::window
