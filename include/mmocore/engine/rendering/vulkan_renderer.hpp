#pragma once

#include "mmocore/engine/rendering/renderer_backend.hpp"

#include <chrono>
#include <cstdint>
#include <optional>
#include <vector>
#include <array>

#if defined(MMOCORE_ENABLE_VULKAN)
#include <vulkan/vulkan.h>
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
#if defined(MMOCORE_ENABLE_VULKAN)
    struct QueueFamilyIndices {
        std::optional<std::uint32_t> graphics_family{};
        std::optional<std::uint32_t> present_family{};

        [[nodiscard]] bool is_complete() const noexcept {
            return graphics_family.has_value() && present_family.has_value();
        }
    };

    struct SwapchainSupportDetails {
        VkSurfaceCapabilitiesKHR capabilities{};
        std::vector<VkSurfaceFormatKHR> formats{};
        std::vector<VkPresentModeKHR> present_modes{};
    };

    static constexpr std::uint32_t kMaxFramesInFlight = 2;
    static constexpr const char* kValidationLayerName = "VK_LAYER_KHRONOS_validation";

    void create_instance();
    void setup_debug_messenger();
    void create_surface();
    void pick_physical_device();
    void create_logical_device();
    void create_swapchain();
    void create_image_views();
    void create_render_pass();
    void create_framebuffers();
    void create_command_pool();
    void create_command_buffers();
    void create_sync_objects();

    void cleanup_swapchain();
    void recreate_swapchain();
    void destroy_debug_messenger();
    void destroy_instance();

    [[nodiscard]] bool check_validation_layer_support() const;
    [[nodiscard]] bool check_device_extension_support(VkPhysicalDevice device) const;
    [[nodiscard]] std::vector<const char*> required_extensions() const;
    [[nodiscard]] QueueFamilyIndices find_queue_families(VkPhysicalDevice device) const;
    [[nodiscard]] SwapchainSupportDetails query_swapchain_support(VkPhysicalDevice device) const;
    [[nodiscard]] bool is_device_suitable(VkPhysicalDevice device) const;
    [[nodiscard]] VkSurfaceFormatKHR choose_swap_surface_format(const std::vector<VkSurfaceFormatKHR>& formats) const;
    [[nodiscard]] VkPresentModeKHR choose_swap_present_mode(const std::vector<VkPresentModeKHR>& present_modes) const;
    [[nodiscard]] VkExtent2D choose_swap_extent(const VkSurfaceCapabilitiesKHR& capabilities) const;
    void record_command_buffer(VkCommandBuffer buffer, std::uint32_t image_index);

    window::WindowBackend* window_backend_{nullptr};
    VkInstance instance_{VK_NULL_HANDLE};
    VkDebugUtilsMessengerEXT debug_messenger_{VK_NULL_HANDLE};
    VkSurfaceKHR surface_{VK_NULL_HANDLE};
    VkPhysicalDevice physical_device_{VK_NULL_HANDLE};
    VkDevice device_{VK_NULL_HANDLE};
    QueueFamilyIndices queue_indices_{};
    VkQueue graphics_queue_{VK_NULL_HANDLE};
    VkQueue present_queue_{VK_NULL_HANDLE};
    VkSwapchainKHR swapchain_{VK_NULL_HANDLE};
    VkFormat swapchain_image_format_{VK_FORMAT_UNDEFINED};
    VkExtent2D swapchain_extent_{};
    std::vector<VkImage> swapchain_images_{};
    std::vector<VkImageView> swapchain_image_views_{};
    VkRenderPass render_pass_{VK_NULL_HANDLE};
    std::vector<VkFramebuffer> framebuffers_{};
    VkCommandPool command_pool_{VK_NULL_HANDLE};
    std::vector<VkCommandBuffer> command_buffers_{};
    std::array<VkSemaphore, kMaxFramesInFlight> image_available_semaphores_{};
    std::array<VkSemaphore, kMaxFramesInFlight> render_finished_semaphores_{};
    std::array<VkFence, kMaxFramesInFlight> in_flight_fences_{};
    std::vector<VkFence> images_in_flight_{};
    std::uint32_t current_frame_{0};
    bool framebuffer_resized_{false};
#endif
    bool initialized_{false};
    bool validation_layers_enabled_{false};
};

}  // namespace mmocore::engine::rendering