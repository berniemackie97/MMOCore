#include "mmocore/engine/server/network/network_manager.hpp"

#if defined(MMOCORE_ENABLE_ASIO)
#include "mmocore/engine/server/network/async_tcp_transport.hpp"
#endif

#include <stdexcept>

namespace mmocore::engine::server::network {

using core::Logger;

NetworkManager::NetworkManager(NetworkConfig config, TransportPtr transport)
    : config_(std::move(config)), transport_(std::move(transport)) {
    if (!transport_) {
#if defined(MMOCORE_ENABLE_ASIO)
        if (config_.use_async_transport) {
            transport_ = std::make_unique<AsyncTcpTransport>(config_);
        } else
#endif
        {
            transport_ = std::make_unique<LoopbackTransport>();
        }
    }
}

void NetworkManager::start() {
    if (running_) {
        throw std::logic_error("NetworkManager already running.");
    }

    Logger::info("NetworkManager starting on port " + std::to_string(config_.listen_port) + ".");
    transport_->start();
    running_ = true;
}

void NetworkManager::update() {
    if (!running_) {
        throw std::logic_error("NetworkManager update called while not started.");
    }

    transport_->update();

    while (transport_->has_event()) {
        handle_event(transport_->pop_event());
    }
}

void NetworkManager::shutdown() {
    if (!running_) {
        return;
    }

    Logger::info("NetworkManager shutting down.");
    transport_->shutdown();
    peer_states_.clear();
    running_ = false;
}

void NetworkManager::broadcast(const NetworkMessage& message) {
    if (!running_) {
        throw std::logic_error("NetworkManager broadcast called while not running.");
    }

    for (const auto& [peer, connected] : peer_states_) {
        if (connected) {
            transport_->send(peer, message);
        }
    }
}

void NetworkManager::handle_event(const TransportEvent& event) {
    switch (event.type) {
        case TransportEvent::Type::ClientConnected: {
            peer_states_[event.peer] = true;
            Logger::info("Peer " + std::to_string(event.peer) + " connected.");
            if (listener_) {
                listener_->on_peer_connected(event.peer);
            }
            break;
        }
        case TransportEvent::Type::ClientDisconnected: {
            Logger::info("Peer " + std::to_string(event.peer) + " disconnected.");
            peer_states_.erase(event.peer);
            if (listener_) {
                listener_->on_peer_disconnected(event.peer);
            }
            break;
        }
        case TransportEvent::Type::MessageReceived: {
            if (listener_ && event.message) {
                listener_->on_message_received(event.peer, *event.message);
            }
            break;
        }
        default:
            Logger::warn("Unknown network event type received.");
            break;
    }
}

}  // namespace mmocore::engine::server::network
