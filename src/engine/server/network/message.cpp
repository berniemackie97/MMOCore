#include "mmocore/engine/server/network/message.hpp"

#include <cstring>

namespace mmocore::engine::server::network {

NetworkMessage NetworkMessage::from_string(MessageType type, std::string_view text) {
    NetworkMessage message;
    message.type = type;
    message.payload.resize(text.size());
    std::memcpy(message.payload.data(), text.data(), text.size());
    return message;
}

std::string NetworkMessage::to_string() const {
    return std::string(reinterpret_cast<const char*>(payload.data()), payload.size());
}

}  // namespace mmocore::engine::server::network
