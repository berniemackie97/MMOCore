#pragma once

#include "mmocore/engine/rendering/renderer_backend.hpp"

#include <string>

namespace mmocore::engine::rendering {

/**
 * @brief Fallback renderer backend used when no graphics API is available.
 */
class NullRenderer final : public RendererBackend {
public:
    explicit NullRenderer(std::string name = "NullRenderer");

    void initialize() override;
    void render_frame(std::chrono::nanoseconds delta_time) override;
    void resize(std::uint32_t width, std::uint32_t height) override;
    void shutdown() override;

private:
    std::string name_;
    bool initialized_{false};
};

}  // namespace mmocore::engine::rendering
