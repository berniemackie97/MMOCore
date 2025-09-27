#pragma once

#include <chrono>
#include <cstdint>

namespace mmocore::engine::window {
class WindowBackend;
}

namespace mmocore::engine::rendering {

/**
 * @brief Abstract rendering backend. Concrete implementations (e.g., Vulkan) are supplied at runtime.
 */
class RendererBackend {
public:
    virtual ~RendererBackend() = default;

    virtual void set_window(window::WindowBackend* window) { (void)window; }

    virtual void initialize() = 0;
    virtual void render_frame(std::chrono::nanoseconds delta_time) = 0;
    virtual void resize(std::uint32_t width, std::uint32_t height) = 0;
    virtual void shutdown() = 0;
};

}  // namespace mmocore::engine::rendering
