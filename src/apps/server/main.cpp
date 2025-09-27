#include "mmocore/game/server/game_server_application.hpp"
#include "mmocore/engine/core/logger.hpp"

#include <exception>

int main() {
    using mmocore::engine::core::LogLevel;
    using mmocore::engine::core::Logger;

    Logger::set_level(LogLevel::Info);

    mmocore::game::server::GameServerApplication application;

    try {
        return application.run();
    } catch (const std::exception& ex) {
        Logger::critical(std::string{"Fatal server error: "} + ex.what());
        return 1;
    } catch (...) {
        Logger::critical("Fatal server error: unknown exception type.");
        return 1;
    }
}
