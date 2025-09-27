#include "mmocore/engine/server/network/network_manager.hpp"
#include "mmocore/engine/server/network/transport.hpp"

#include <catch2/catch_test_macros.hpp>

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace {

class RecordingListener final : public mmocore::engine::server::network::NetworkEventListener {
public:
    void on_peer_connected(mmocore::engine::server::network::PeerId peer) override {
        events.emplace_back("connect", peer);
    }

    void on_peer_disconnected(mmocore::engine::server::network::PeerId peer) override {
        events.emplace_back("disconnect", peer);
    }

    void on_message_received(mmocore::engine::server::network::PeerId peer,
                             const mmocore::engine::server::network::NetworkMessage& message) override {
        events.emplace_back("message:" + std::to_string(static_cast<std::uint16_t>(message.type)), peer);
    }

    std::vector<std::pair<std::string, mmocore::engine::server::network::PeerId>> events;
};

}  // namespace

TEST_CASE("NetworkManager tracks connected peers", "[server][network]") {
    using namespace mmocore::engine::server::network;

    auto transport = std::make_unique<LoopbackTransport>();
    auto* transport_ptr = transport.get();

    NetworkManager manager({}, std::move(transport));

    manager.start();
    transport_ptr->simulate_connect(1);
    manager.update();
    REQUIRE(manager.connection_count() == 1);

    auto heartbeat = NetworkMessage::from_string(MessageType::Heartbeat, "ping");
    manager.broadcast(heartbeat);
    REQUIRE(transport_ptr->has_event());
    const auto event = transport_ptr->pop_event();
    REQUIRE(event.type == TransportEvent::Type::MessageReceived);

    transport_ptr->simulate_disconnect(1);
    manager.update();
    REQUIRE(manager.connection_count() == 0);

    manager.shutdown();
}

TEST_CASE("NetworkManager dispatches events to listeners", "[server][network]") {
    using namespace mmocore::engine::server::network;

    auto transport = std::make_unique<LoopbackTransport>();
    auto* transport_ptr = transport.get();

    NetworkManager manager({}, std::move(transport));

    RecordingListener listener;
    manager.set_listener(&listener);

    manager.start();
    transport_ptr->simulate_connect(42);
    manager.update();

    auto msg = NetworkMessage::from_string(MessageType::Chat, "hello");
    transport_ptr->send(42, msg);
    manager.update();

    transport_ptr->simulate_disconnect(42);
    manager.update();

    REQUIRE(listener.events.size() == 3);
    REQUIRE(listener.events[0].first == "connect");
    REQUIRE(listener.events[0].second == 42);
    REQUIRE(listener.events[1].first == "message:" + std::to_string(static_cast<std::uint16_t>(MessageType::Chat)));
    REQUIRE(listener.events[2].first == "disconnect");

    manager.shutdown();
}
