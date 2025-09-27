#include "mmocore/engine/server/network/protocol.hpp"

#include <bit>
#include <cstring>

namespace mmocore::engine::server::network::protocol {

namespace {

namespace detail {

template <bool IsLittle>
struct ByteOrderConverter {
    template <typename T>
    static T to_network(T value) {
        return value;
    }
};

template <>
struct ByteOrderConverter<true> {
    template <typename T>
    static T to_network(T value) {
        return std::byteswap(value);
    }
};

}  // namespace detail

template <typename T>
T host_to_network(T value) {
    return detail::ByteOrderConverter<std::endian::native == std::endian::little>::to_network(value);
}

template <typename T>
T network_to_host(T value) {
    return detail::ByteOrderConverter<std::endian::native == std::endian::little>::to_network(value);
}

}  // namespace

std::vector<std::byte> encode(const NetworkMessage& message) {
    FrameHeader header{message.type, static_cast<std::uint32_t>(message.payload.size())};

    std::vector<std::byte> buffer(kHeaderSize + message.payload.size());
    std::array<std::byte, kHeaderSize> header_bytes{};
    encode_header(header, header_bytes);
    std::memcpy(buffer.data(), header_bytes.data(), kHeaderSize);

    if (!message.payload.empty()) {
        std::memcpy(buffer.data() + kHeaderSize, message.payload.data(), message.payload.size());
    }

    return buffer;
}

FrameHeader decode_header(const std::array<std::byte, kHeaderSize>& header) {
    std::uint16_t raw_type = 0;
    std::uint32_t raw_size = 0;

    std::memcpy(&raw_type, header.data(), sizeof(raw_type));
    std::memcpy(&raw_size, header.data() + sizeof(raw_type), sizeof(raw_size));

    raw_type = network_to_host(raw_type);
    raw_size = network_to_host(raw_size);

    FrameHeader decoded{};
    decoded.type = static_cast<MessageType>(raw_type);
    decoded.payload_size = raw_size;
    return decoded;
}

void encode_header(const FrameHeader& header, std::array<std::byte, kHeaderSize>& out) {
    const std::uint16_t raw_type = host_to_network(static_cast<std::uint16_t>(header.type));
    const std::uint32_t raw_size = host_to_network(header.payload_size);

    std::memcpy(out.data(), &raw_type, sizeof(raw_type));
    std::memcpy(out.data() + sizeof(raw_type), &raw_size, sizeof(raw_size));
}

NetworkMessage decode_payload(MessageType type, std::span<const std::byte> payload) {
    NetworkMessage message;
    message.type = type;
    message.payload.assign(payload.begin(), payload.end());
    return message;
}

}  // namespace mmocore::engine::server::network::protocol




