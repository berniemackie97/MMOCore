#include "mmocore/engine/rendering/vulkan_renderer.hpp"

#include "mmocore/engine/core/logger.hpp"
#include "mmocore/engine/window/window_backend.hpp"

#include <stdexcept>
#include <vector>

#if defined(MMOCORE_ENABLE_VULKAN)
#include <vulkan/vulkan.h>
#endif

namespace mmocore::engine::rendering {

using core::Logger;

VulkanRenderer::VulkanRenderer() = default;

VulkanRenderer::~VulkanRenderer() {
    shutdown();
}

void VulkanRenderer::set_window(window::WindowBackend* window) {
#if defined(MMOCORE_ENABLE_VULKAN)
    window_backend_ = window;
#else
    (void)window;
#endif
}

void VulkanRenderer::initialize() {
#if defined(MMOCORE_ENABLE_VULKAN)
    if (initialized_) {
        return;
    }

    if (window_backend_ == nullptr || !window_backend_->supports_vulkan()) {
        throw std::runtime_error("VulkanRenderer requires a window backend with Vulkan support.");
    }

    create_instance();
    surface_ = window_backend_->create_vulkan_surface(instance_);

    initialized_ = true;
    Logger::info("VulkanRenderer initialized successfully.");
#else
    throw std::runtime_error("Vulkan support is not enabled in this build.");
#endif
}

void VulkanRenderer::render_frame(std::chrono::nanoseconds delta_time) {
    (void)delta_time;
#if defined(MMOCORE_ENABLE_VULKAN)
    if (!initialized_) {
        Logger::warn("VulkanRenderer render_frame called before initialization.");
    }
#endif
}

void VulkanRenderer::resize(std::uint32_t, std::uint32_t) {
    // Swapchain recreation will be implemented later.
}

void VulkanRenderer::shutdown() {
#if defined(MMOCORE_ENABLE_VULKAN)
    if (!initialized_) {
        return;
    }

    if (surface_ != nullptr) {
        vkDestroySurfaceKHR(instance_, surface_, nullptr);
        surface_ = nullptr;
    }

    destroy_instance();
    initialized_ = false;
#endif
}

void VulkanRenderer::create_instance() {
#if defined(MMOCORE_ENABLE_VULKAN)
    VkApplicationInfo app_info{};
    app_info.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    app_info.pApplicationName = "MMOCore";
    app_info.applicationVersion = VK_MAKE_VERSION(0, 1, 0);
    app_info.pEngineName = "MMOCore";
    app_info.engineVersion = VK_MAKE_VERSION(0, 1, 0);
    app_info.apiVersion = VK_API_VERSION_1_2;

    std::vector<const char*> extensions = window_backend_->vulkan_instance_extensions();

    VkInstanceCreateInfo create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    create_info.pApplicationInfo = &app_info;
    create_info.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
    create_info.ppEnabledExtensionNames = extensions.data();

    const VkResult result = vkCreateInstance(&create_info, nullptr, &instance_);
    if (result != VK_SUCCESS || instance_ == nullptr) {
        throw std::runtime_error("Failed to create Vulkan instance.");
    }
#endif
}

void VulkanRenderer::destroy_instance() {
#if defined(MMOCORE_ENABLE_VULKAN)
    if (instance_ != nullptr) {
        vkDestroyInstance(instance_, nullptr);
        instance_ = nullptr;
    }
#endif
}

}  // namespace mmocore::engine::rendering
