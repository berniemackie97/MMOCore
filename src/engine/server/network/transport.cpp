#include "mmocore/engine/server/network/transport.hpp"

#include <stdexcept>

namespace mmocore::engine::server::network {

LoopbackTransport::LoopbackTransport() = default;

void LoopbackTransport::start() {
    if (running_) {
        throw std::logic_error("LoopbackTransport already started.");
    }
    running_ = true;
}

void LoopbackTransport::update() {
    if (!running_) {
        throw std::logic_error("LoopbackTransport update called while stopped.");
    }
    // No-op: events are pushed directly by the simulation helpers.
}

void LoopbackTransport::shutdown() {
    running_ = false;
    std::queue<TransportEvent> empty;
    std::swap(events_, empty);
}

void LoopbackTransport::send(PeerId peer, const NetworkMessage& message) {
    if (!running_) {
        throw std::logic_error("Cannot send while transport is stopped.");
    }

    events_.push(TransportEvent{TransportEvent::Type::MessageReceived, peer, message});
}

bool LoopbackTransport::has_event() const {
    return !events_.empty();
}

TransportEvent LoopbackTransport::pop_event() {
    if (events_.empty()) {
        throw std::logic_error("No events to pop.");
    }

    TransportEvent event = events_.front();
    events_.pop();
    return event;
}

void LoopbackTransport::simulate_connect(PeerId peer) {
    if (!running_) {
        throw std::logic_error("Cannot simulate connection while transport is stopped.");
    }
    events_.push(TransportEvent{TransportEvent::Type::ClientConnected, peer, std::nullopt});
}

void LoopbackTransport::simulate_disconnect(PeerId peer) {
    if (!running_) {
        throw std::logic_error("Cannot simulate disconnection while transport is stopped.");
    }
    events_.push(TransportEvent{TransportEvent::Type::ClientDisconnected, peer, std::nullopt});
}

}  // namespace mmocore::engine::server::network
