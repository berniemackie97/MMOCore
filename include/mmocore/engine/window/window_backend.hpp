#pragma once

#include <cstdint>
#include <string>
#include <vector>

#if defined(MMOCORE_ENABLE_VULKAN)
#include <vulkan/vulkan.h>
#endif

namespace mmocore::engine::window {

/**
 * @brief Configuration options required to create a render window.
 */
struct WindowConfig {
    std::string title{"MMOCore"};
    std::uint32_t width{1280};
    std::uint32_t height{720};
    bool resizable{true};
};

/**
 * @brief Platform-agnostic windowing backend interface.
 */
class WindowBackend {
public:
    virtual ~WindowBackend() = default;

    virtual void initialize(const WindowConfig& config) = 0;
    virtual void poll_events() = 0;
    virtual void shutdown() = 0;

    [[nodiscard]] virtual void* native_handle() noexcept = 0;
    [[nodiscard]] virtual std::uint32_t width() const noexcept = 0;
    [[nodiscard]] virtual std::uint32_t height() const noexcept = 0;

#if defined(MMOCORE_ENABLE_VULKAN)
    [[nodiscard]] virtual bool supports_vulkan() const noexcept { return false; }
    [[nodiscard]] virtual std::vector<const char*> vulkan_instance_extensions() const { return {}; }
    [[nodiscard]] virtual VkSurfaceKHR create_vulkan_surface(VkInstance) { return VK_NULL_HANDLE; }
#endif
};

}  // namespace mmocore::engine::window
