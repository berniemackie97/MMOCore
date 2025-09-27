#pragma once

#include "mmocore/engine/server/network/message.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace mmocore::game::network {

using mmocore::engine::server::network::MessageType;
using mmocore::engine::server::network::NetworkMessage;

constexpr std::uint32_t kProtocolVersion = 1;

struct HandshakeRequest {
    std::string client_name{};
    std::uint32_t build_number{kProtocolVersion};
    std::uint64_t nonce{0};

    static NetworkMessage encode(const HandshakeRequest& request);
    static HandshakeRequest decode(const NetworkMessage& message);
};

struct HandshakeResponse {
    bool accepted{false};
    std::string motd{};

    static NetworkMessage encode(const HandshakeResponse& response);
    static HandshakeResponse decode(const NetworkMessage& message);
};

struct Heartbeat {
    std::uint64_t server_time_ns{0};

    static NetworkMessage encode(const Heartbeat& heartbeat);
    static Heartbeat decode(const NetworkMessage& message);
};

struct ChatBroadcast {
    std::string sender{};
    std::string message{};

    static NetworkMessage encode(const ChatBroadcast& chat);
    static ChatBroadcast decode(const NetworkMessage& message);
};

struct MovementCommand {
    float direction_x{0.0F};
    float direction_y{0.0F};
    float speed{0.0F};

    static NetworkMessage encode(const MovementCommand& command);
    static MovementCommand decode(const NetworkMessage& message);
};

struct WorldStateSummary {
    std::uint64_t tick{0};
    std::vector<std::byte> payload{};

    static NetworkMessage encode(const WorldStateSummary& summary);
    static WorldStateSummary decode(const NetworkMessage& message);
};

}  // namespace mmocore::game::network
