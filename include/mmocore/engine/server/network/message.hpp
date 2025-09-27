#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace mmocore::engine::server::network {

/** Identifier assigned to each connected peer. */
using PeerId = std::uint64_t;

/** High-level classification for engine protocol messages. */
enum class MessageType : std::uint16_t {
    Handshake = 0,
    Heartbeat,
    Chat,
    Movement,
    WorldState,
    Custom
};

/**
 * @brief Simple network message container used for initial protocol work.
 */
struct NetworkMessage {
    MessageType type{MessageType::Custom};
    std::vector<std::byte> payload{};

    static NetworkMessage from_string(MessageType type, std::string_view text);
    [[nodiscard]] std::string to_string() const;
};

}  // namespace mmocore::engine::server::network
