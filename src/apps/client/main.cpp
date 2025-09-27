#include "mmocore/game/client/game_client_application.hpp"
#include "mmocore/engine/core/logger.hpp"

#include <exception>

int main() {
    using mmocore::engine::core::LogLevel;
    using mmocore::engine::core::Logger;

    Logger::set_level(LogLevel::Debug);

    mmocore::game::client::GameClientApplication application;

    try {
        return application.run();
    } catch (const std::exception& ex) {
        Logger::critical(std::string{"Fatal client error: "} + ex.what());
        return 1;
    } catch (...) {
        Logger::critical("Fatal client error: unknown exception type.");
        return 1;
    }
}
