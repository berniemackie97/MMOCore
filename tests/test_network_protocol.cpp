#include "mmocore/engine/server/network/protocol.hpp"

#include <catch2/catch_test_macros.hpp>

#include <array>
#include <span>

using namespace mmocore::engine::server::network;

TEST_CASE("Protocol encodes and decodes framed messages", "[network][protocol]") {
    auto message = NetworkMessage::from_string(MessageType::Chat, "hello world");

    const auto encoded = protocol::encode(message);
    REQUIRE(encoded.size() == protocol::kHeaderSize + message.payload.size());

    std::array<std::byte, protocol::kHeaderSize> header{};
    std::copy_n(encoded.begin(), protocol::kHeaderSize, header.begin());

    const auto decoded_header = protocol::decode_header(header);
    REQUIRE(decoded_header.type == MessageType::Chat);
    REQUIRE(decoded_header.payload_size == message.payload.size());

    const std::span<const std::byte> payload(encoded.data() + protocol::kHeaderSize, message.payload.size());
    const auto decoded_message = protocol::decode_payload(decoded_header.type, payload);

    REQUIRE(decoded_message.type == MessageType::Chat);
    REQUIRE(decoded_message.payload == message.payload);
}
