#include "mmocore/game/network/protocol.hpp"

#include <bit>
#include <cstring>
#include <limits>
#include <stdexcept>

namespace mmocore::game::network {

namespace {

namespace detail {

template <bool IsLittle>
struct ByteOrderConverter {
    template <typename T>
    static T convert(T value) {
        return value;
    }
};

template <>
struct ByteOrderConverter<true> {
    template <typename T>
    static T convert(T value) {
        return std::byteswap(value);
    }
};

}  // namespace detail

template <typename T>
T host_to_network(T value) {
    return detail::ByteOrderConverter<std::endian::native == std::endian::little>::convert(value);
}

template <typename T>
T network_to_host(T value) {
    return detail::ByteOrderConverter<std::endian::native == std::endian::little>::convert(value);
}

void append_bytes(std::vector<std::byte>& buffer, const void* data, std::size_t size) {
    const auto* bytes = static_cast<const std::byte*>(data);
    buffer.insert(buffer.end(), bytes, bytes + size);
}

template <typename T>
void write_scalar(std::vector<std::byte>& buffer, T value) {
    const T serialized = host_to_network(value);
    append_bytes(buffer, &serialized, sizeof(T));
}

void write_float(std::vector<std::byte>& buffer, float value) {
    std::uint32_t raw = 0;
    std::memcpy(&raw, &value, sizeof(float));
    write_scalar(buffer, raw);
}

void write_string(std::vector<std::byte>& buffer, const std::string& value) {
    if (value.size() > std::numeric_limits<std::uint16_t>::max()) {
        throw std::length_error("String too long for protocol payload.");
    }
    write_scalar<std::uint16_t>(buffer, static_cast<std::uint16_t>(value.size()));
    append_bytes(buffer, value.data(), value.size());
}

template <typename T>
T read_scalar(const std::vector<std::byte>& buffer, std::size_t& offset) {
    if (offset + sizeof(T) > buffer.size()) {
        throw std::runtime_error("Protocol payload underflow.");
    }
    T serialized{};
    std::memcpy(&serialized, buffer.data() + offset, sizeof(T));
    offset += sizeof(T);
    return network_to_host(serialized);
}

float read_float(const std::vector<std::byte>& buffer, std::size_t& offset) {
    const std::uint32_t raw = read_scalar<std::uint32_t>(buffer, offset);
    float value = 0.0F;
    std::memcpy(&value, &raw, sizeof(float));
    return value;
}

std::string read_string(const std::vector<std::byte>& buffer, std::size_t& offset) {
    const std::uint16_t length = read_scalar<std::uint16_t>(buffer, offset);
    if (offset + length > buffer.size()) {
        throw std::runtime_error("Protocol string length exceeds payload size.");
    }
    std::string value(length, '\0');
    std::memcpy(value.data(), buffer.data() + offset, length);
    offset += length;
    return value;
}

void ensure_type(MessageType expected, MessageType actual) {
    if (expected != actual) {
        throw std::runtime_error("NetworkMessage type mismatch during protocol decode.");
    }
}

}  // namespace

NetworkMessage HandshakeRequest::encode(const HandshakeRequest& request) {
    if (request.client_name.empty()) {
        throw std::invalid_argument("HandshakeRequest requires a non-empty client name.");
    }

    std::vector<std::byte> payload;
    payload.reserve(sizeof(std::uint32_t) + sizeof(std::uint64_t) + request.client_name.size() + sizeof(std::uint16_t));

    write_scalar<std::uint32_t>(payload, request.build_number);
    write_scalar<std::uint64_t>(payload, request.nonce);
    write_string(payload, request.client_name);

    NetworkMessage message;
    message.type = MessageType::Handshake;
    message.payload = std::move(payload);
    return message;
}

HandshakeRequest HandshakeRequest::decode(const NetworkMessage& message) {
    ensure_type(MessageType::Handshake, message.type);

    HandshakeRequest request{};
    std::size_t offset = 0;
    request.build_number = read_scalar<std::uint32_t>(message.payload, offset);
    request.nonce = read_scalar<std::uint64_t>(message.payload, offset);
    request.client_name = read_string(message.payload, offset);
    return request;
}

NetworkMessage HandshakeResponse::encode(const HandshakeResponse& response) {
    std::vector<std::byte> payload;
    payload.reserve(1 + sizeof(std::uint16_t) + response.motd.size());

    const std::uint8_t accepted_flag = response.accepted ? 1U : 0U;
    append_bytes(payload, &accepted_flag, sizeof(accepted_flag));
    write_string(payload, response.motd);

    NetworkMessage message;
    message.type = MessageType::Handshake;
    message.payload = std::move(payload);
    return message;
}

HandshakeResponse HandshakeResponse::decode(const NetworkMessage& message) {
    ensure_type(MessageType::Handshake, message.type);

    HandshakeResponse response{};
    std::size_t offset = 0;

    if (message.payload.size() < 1) {
        throw std::runtime_error("HandshakeResponse payload too small.");
    }

    response.accepted = message.payload[offset] != std::byte{0};
    offset += 1;
    response.motd = read_string(message.payload, offset);
    return response;
}

NetworkMessage Heartbeat::encode(const Heartbeat& heartbeat) {
    std::vector<std::byte> payload;
    payload.reserve(sizeof(std::uint64_t));
    write_scalar<std::uint64_t>(payload, heartbeat.server_time_ns);

    NetworkMessage message;
    message.type = MessageType::Heartbeat;
    message.payload = std::move(payload);
    return message;
}

Heartbeat Heartbeat::decode(const NetworkMessage& message) {
    ensure_type(MessageType::Heartbeat, message.type);
    Heartbeat heartbeat{};
    std::size_t offset = 0;
    heartbeat.server_time_ns = read_scalar<std::uint64_t>(message.payload, offset);
    return heartbeat;
}

NetworkMessage ChatBroadcast::encode(const ChatBroadcast& chat) {
    if (chat.sender.empty()) {
        throw std::invalid_argument("ChatBroadcast requires a sender identifier.");
    }

    std::vector<std::byte> payload;
    payload.reserve(chat.sender.size() + chat.message.size() + sizeof(std::uint16_t) * 2);

    write_string(payload, chat.sender);
    write_string(payload, chat.message);

    NetworkMessage message;
    message.type = MessageType::Chat;
    message.payload = std::move(payload);
    return message;
}

ChatBroadcast ChatBroadcast::decode(const NetworkMessage& message) {
    ensure_type(MessageType::Chat, message.type);

    ChatBroadcast chat{};
    std::size_t offset = 0;
    chat.sender = read_string(message.payload, offset);
    chat.message = read_string(message.payload, offset);
    return chat;
}

NetworkMessage MovementCommand::encode(const MovementCommand& command) {
    std::vector<std::byte> payload;
    payload.reserve(sizeof(std::uint32_t) * 3);

    write_float(payload, command.direction_x);
    write_float(payload, command.direction_y);
    write_float(payload, command.speed);

    NetworkMessage message;
    message.type = MessageType::Movement;
    message.payload = std::move(payload);
    return message;
}

MovementCommand MovementCommand::decode(const NetworkMessage& message) {
    ensure_type(MessageType::Movement, message.type);

    MovementCommand command{};
    std::size_t offset = 0;
    command.direction_x = read_float(message.payload, offset);
    command.direction_y = read_float(message.payload, offset);
    command.speed = read_float(message.payload, offset);
    return command;
}

NetworkMessage WorldStateSummary::encode(const WorldStateSummary& summary) {
    std::vector<std::byte> payload;
    payload.reserve(sizeof(std::uint64_t) + sizeof(std::uint32_t) + summary.payload.size());

    write_scalar<std::uint64_t>(payload, summary.tick);
    write_scalar<std::uint32_t>(payload, static_cast<std::uint32_t>(summary.payload.size()));
    if (!summary.payload.empty()) {
        append_bytes(payload, summary.payload.data(), summary.payload.size());
    }

    NetworkMessage message;
    message.type = MessageType::WorldState;
    message.payload = std::move(payload);
    return message;
}

WorldStateSummary WorldStateSummary::decode(const NetworkMessage& message) {
    ensure_type(MessageType::WorldState, message.type);

    WorldStateSummary summary{};
    std::size_t offset = 0;
    summary.tick = read_scalar<std::uint64_t>(message.payload, offset);
    const std::uint32_t size = read_scalar<std::uint32_t>(message.payload, offset);

    if (offset + size > message.payload.size()) {
        throw std::runtime_error("WorldState payload length mismatch.");
    }

    summary.payload.resize(size);
    if (size > 0) {
        std::memcpy(summary.payload.data(), message.payload.data() + offset, size);
    }
    return summary;
}

}  // namespace mmocore::game::network
