#pragma once

#include "mmocore/engine/rendering/renderer_backend.hpp"

#include <memory>
#include <optional>

struct VkInstance_T;
struct VkDebugUtilsMessengerEXT_T;
#if defined(MMOCORE_ENABLE_VULKAN)
typedef struct VkSurfaceKHR_T* VkSurfaceKHR;
#endif

namespace mmocore::engine::window {
class WindowBackend;
}

namespace mmocore::engine::rendering {

/**
 * @brief Vulkan-powered renderer backend. Requires Vulkan runtime support.
 */
class VulkanRenderer final : public RendererBackend {
public:
    VulkanRenderer();
    ~VulkanRenderer() override;

    void set_window(window::WindowBackend* window) override;

    void initialize() override;
    void render_frame(std::chrono::nanoseconds delta_time) override;
    void resize(std::uint32_t width, std::uint32_t height) override;
    void shutdown() override;

private:
    void create_instance();
    void destroy_instance();

#if defined(MMOCORE_ENABLE_VULKAN)
    window::WindowBackend* window_backend_{nullptr};
    VkInstance_T* instance_{nullptr};
    VkDebugUtilsMessengerEXT_T* debug_messenger_{nullptr};
    VkSurfaceKHR surface_{nullptr};
#endif
    bool initialized_{false};
};

}  // namespace mmocore::engine::rendering
