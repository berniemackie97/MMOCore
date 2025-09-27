#include "mmocore/game/server/game_server_application.hpp"

#include "mmocore/engine/core/logger.hpp"
#include "mmocore/engine/server/network/message.hpp"

#include <chrono>
#include <cstdint>
#include <sstream>
#include <string>

namespace mmocore::game::server {

using engine::core::Logger;
using engine::server::network::MessageType;
using engine::server::network::NetworkMessage;
using engine::server::network::PeerId;

GameServerApplication::GameServerApplication()
    : engine::server::ServerApplication(engine::core::ApplicationConfig{
          "MMOCore Server",
          20.0,
          std::chrono::milliseconds{500},
          true}) {}

void GameServerApplication::configure_network(engine::server::network::NetworkManager& manager) {
    (void)manager;
    // Custom transport configuration will be added here (TLS, listen endpoints, ...).
}

void GameServerApplication::on_startup() {
    Logger::info("Server subsystems online. Listening for incoming connections.");
}

void GameServerApplication::on_server_tick(std::chrono::nanoseconds delta_time) {
    heartbeat_accumulator_ += delta_time;

    if (heartbeat_accumulator_ >= std::chrono::seconds{5}) {
        std::ostringstream oss;
        oss << "Server heartbeat. Uptime ticks: " << tick_count();
        Logger::info(oss.str());
        heartbeat_accumulator_ = std::chrono::nanoseconds::zero();

        const auto heartbeat = NetworkMessage::from_string(MessageType::Heartbeat, "server-heartbeat");
        network_manager().broadcast(heartbeat);
    }

    // TODO: Process gameplay simulation and persistence.
}

void GameServerApplication::on_teardown() {
    Logger::info("Server subsystems shutting down gracefully.");
}

void GameServerApplication::handle_peer_connected(PeerId peer) {
    Logger::info("Game peer " + std::to_string(peer) + " connected.");
}

void GameServerApplication::handle_peer_disconnected(PeerId peer) {
    Logger::info("Game peer " + std::to_string(peer) + " disconnected.");
}

void GameServerApplication::handle_message_received(PeerId peer, const NetworkMessage& message) {
    Logger::debug("Game server received message from peer " + std::to_string(peer) +
                  " of type " + std::to_string(static_cast<std::uint16_t>(message.type)) + '.');
}

}  // namespace mmocore::game::server
