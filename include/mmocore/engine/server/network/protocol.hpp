#pragma once

#include "mmocore/engine/server/network/message.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace mmocore::engine::server::network::protocol {

constexpr std::size_t kHeaderSize = sizeof(std::uint16_t) + sizeof(std::uint32_t);

struct FrameHeader {
    MessageType type{MessageType::Custom};
    std::uint32_t payload_size{0};
};

std::vector<std::byte> encode(const NetworkMessage& message);
FrameHeader decode_header(const std::array<std::byte, kHeaderSize>& header);
void encode_header(const FrameHeader& header, std::array<std::byte, kHeaderSize>& out);
NetworkMessage decode_payload(MessageType type, std::span<const std::byte> payload);

}  // namespace mmocore::engine::server::network::protocol