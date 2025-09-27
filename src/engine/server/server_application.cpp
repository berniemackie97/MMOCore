#include "mmocore/engine/server/server_application.hpp"

#include "mmocore/engine/core/logger.hpp"

namespace mmocore::engine::server {

using core::Logger;

ServerApplication::ServerApplication(core::ApplicationConfig config,
                                     std::unique_ptr<network::NetworkManager> network_manager,
                                     core::ClockSourcePtr clock,
                                     SleepFunction sleep)
    : core::Application(std::move(config), std::move(clock), std::move(sleep)),
      network_manager_(std::move(network_manager)) {
    if (!network_manager_) {
        network_manager_ = std::make_unique<network::NetworkManager>();
    }
}

void ServerApplication::on_initialize() {
    configure_network(*network_manager_);
    network_manager_->set_listener(this);
    network_manager_->start();
    on_startup();
}

void ServerApplication::on_tick(std::chrono::nanoseconds delta_time) {
    network_manager_->update();
    on_server_tick(delta_time);
}

void ServerApplication::on_shutdown() {
    on_teardown();
    network_manager_->shutdown();
    core::Application::on_shutdown();
}

void ServerApplication::configure_network(network::NetworkManager&) {
    // Default implementation leaves the network manager untouched.
}

void ServerApplication::on_startup() {
    Logger::info("ServerApplication startup hook executed.");
}

void ServerApplication::on_teardown() {
    Logger::info("ServerApplication teardown hook executed.");
}

void ServerApplication::on_peer_connected(network::PeerId peer) {
    handle_peer_connected(peer);
}

void ServerApplication::on_peer_disconnected(network::PeerId peer) {
    handle_peer_disconnected(peer);
}

void ServerApplication::on_message_received(network::PeerId peer, const network::NetworkMessage& message) {
    handle_message_received(peer, message);
}

void ServerApplication::handle_peer_connected(network::PeerId peer) {
    Logger::info("Peer " + std::to_string(peer) + " connected (default handler).");
}

void ServerApplication::handle_peer_disconnected(network::PeerId peer) {
    Logger::info("Peer " + std::to_string(peer) + " disconnected (default handler).");
}

void ServerApplication::handle_message_received(network::PeerId peer, const network::NetworkMessage&) {
    Logger::debug("Message received from peer " + std::to_string(peer) + " (default handler).");
}

}  // namespace mmocore::engine::server
