#include "mmocore/engine/window/sdl_window_backend.hpp"

#if defined(MMOCORE_ENABLE_SDL)

#include "mmocore/engine/core/logger.hpp"

#include <SDL.h>
#if defined(MMOCORE_ENABLE_VULKAN)
#include <SDL_vulkan.h>
#endif

#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace mmocore::engine::window {

namespace {
std::string build_sdl_error_message(std::string_view prefix) {
    const char* sdl_error = SDL_GetError();
    if (sdl_error == nullptr || *sdl_error == '\0') {
        return std::string(prefix);
    }
    return std::string(prefix) + ": " + sdl_error;
}
}  // namespace

using engine::core::Logger;

SdlWindowBackend::SdlWindowBackend() = default;
SdlWindowBackend::~SdlWindowBackend() { shutdown(); }

void SdlWindowBackend::ensure_sdl_initialized() {
    if ((SDL_WasInit(SDL_INIT_VIDEO) & SDL_INIT_VIDEO) == 0) {
        if (SDL_InitSubSystem(SDL_INIT_VIDEO) != 0) {
            throw std::runtime_error(build_sdl_error_message("Failed to initialise SDL video subsystem"));
        }
        owns_sdl_ = true;
    }
}

void SdlWindowBackend::initialize(const WindowConfig& config) {
    if (window_ != nullptr) {
        throw std::logic_error("SDL window already created for this backend instance.");
    }

    ensure_sdl_initialized();
    config_ = config;

    Uint32 flags = SDL_WINDOW_SHOWN;
    if (config.resizable) {
        flags |= SDL_WINDOW_RESIZABLE;
    }
#if defined(MMOCORE_ENABLE_VULKAN)
    flags |= SDL_WINDOW_VULKAN;
#endif

    window_ = SDL_CreateWindow(config.title.c_str(),
                               SDL_WINDOWPOS_CENTERED,
                               SDL_WINDOWPOS_CENTERED,
                               static_cast<int>(config.width),
                               static_cast<int>(config.height),
                               flags);

    if (window_ == nullptr) {
        shutdown_sdl();
        throw std::runtime_error(build_sdl_error_message("Failed to create SDL window"));
    }

    Logger::info("SDL window created: " + config.title);
}

void SdlWindowBackend::poll_events() {
    SDL_Event event{};
    while (SDL_PollEvent(&event) != 0) {
        if (event.type == SDL_WINDOWEVENT) {
            if (event.window.windowID == SDL_GetWindowID(window_)) {
                if (event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED ||
                    event.window.event == SDL_WINDOWEVENT_RESIZED) {
                    config_.width = static_cast<std::uint32_t>(event.window.data1);
                    config_.height = static_cast<std::uint32_t>(event.window.data2);
                }
            }
        }
    }
}

void SdlWindowBackend::shutdown() {
    if (window_ != nullptr) {
        Logger::info("Destroying SDL window: " + config_.title);
        SDL_DestroyWindow(window_);
        window_ = nullptr;
    }

    shutdown_sdl();
}

void SdlWindowBackend::shutdown_sdl() {
    if (owns_sdl_) {
        SDL_QuitSubSystem(SDL_INIT_VIDEO);
        owns_sdl_ = false;
    }
}

void* SdlWindowBackend::native_handle() noexcept {
    return window_;
}

std::uint32_t SdlWindowBackend::width() const noexcept {
    return config_.width;
}

std::uint32_t SdlWindowBackend::height() const noexcept {
    return config_.height;
}

#if defined(MMOCORE_ENABLE_VULKAN)
std::vector<const char*> SdlWindowBackend::vulkan_instance_extensions() const {
    if (window_ == nullptr) {
        throw std::logic_error("SDL window must be created before querying Vulkan extensions.");
    }

    uint32_t count = 0;
    if (SDL_Vulkan_GetInstanceExtensions(window_, &count, nullptr) != SDL_TRUE) {
        throw std::runtime_error(build_sdl_error_message("SDL_Vulkan_GetInstanceExtensions failed"));
    }

    std::vector<const char*> extensions(count);
    if (SDL_Vulkan_GetInstanceExtensions(window_, &count, extensions.data()) != SDL_TRUE) {
        throw std::runtime_error(build_sdl_error_message("SDL_Vulkan_GetInstanceExtensions failed"));
    }

    return extensions;
}

VkSurfaceKHR SdlWindowBackend::create_vulkan_surface(VkInstance instance) {
    if (window_ == nullptr) {
        throw std::logic_error("SDL window must be created before creating a Vulkan surface.");
    }

    VkSurfaceKHR surface = VK_NULL_HANDLE;
    if (SDL_Vulkan_CreateSurface(window_, instance, &surface) != SDL_TRUE || surface == VK_NULL_HANDLE) {
        throw std::runtime_error(build_sdl_error_message("SDL_Vulkan_CreateSurface failed"));
    }

    return surface;
}
#endif

}  // namespace mmocore::engine::window

#endif  // MMOCORE_ENABLE_SDL
