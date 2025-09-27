#include "mmocore/game/network/protocol.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include <vector>

using namespace mmocore::game::network;
using namespace mmocore::engine::server::network;

TEST_CASE("Handshake request serialization is lossless", "[network][gameplay]") {
    HandshakeRequest request{
        .client_name = "MMOCoreClient",
        .build_number = 42,
        .nonce = 0x12345678ABCDEF00ULL
    };

    const auto encoded = HandshakeRequest::encode(request);
    REQUIRE(encoded.type == MessageType::Handshake);

    const auto decoded = HandshakeRequest::decode(encoded);
    REQUIRE(decoded.client_name == request.client_name);
    REQUIRE(decoded.build_number == request.build_number);
    REQUIRE(decoded.nonce == request.nonce);
}

TEST_CASE("Handshake response propagates acceptance state", "[network][gameplay]") {
    HandshakeResponse response{.accepted = true, .motd = "Welcome adventurer"};

    const auto encoded = HandshakeResponse::encode(response);
    const auto decoded = HandshakeResponse::decode(encoded);

    REQUIRE(decoded.accepted);
    REQUIRE(decoded.motd == response.motd);
}

TEST_CASE("Heartbeat round-trips server timestamp", "[network][gameplay]") {
    Heartbeat heartbeat{.server_time_ns = 3'600'000'000ULL};

    const auto encoded = Heartbeat::encode(heartbeat);
    const auto decoded = Heartbeat::decode(encoded);

    REQUIRE(decoded.server_time_ns == heartbeat.server_time_ns);
}

TEST_CASE("Chat broadcast preserves sender and message", "[network][gameplay]") {
    ChatBroadcast chat{.sender = "Guide", .message = "Stay awhile and listen"};

    const auto encoded = ChatBroadcast::encode(chat);
    const auto decoded = ChatBroadcast::decode(encoded);

    REQUIRE(decoded.sender == chat.sender);
    REQUIRE(decoded.message == chat.message);
}

TEST_CASE("Movement command encodes direction and speed", "[network][gameplay]") {
    MovementCommand command{.direction_x = -0.5F, .direction_y = 0.75F, .speed = 12.0F};

    const auto encoded = MovementCommand::encode(command);
    const auto decoded = MovementCommand::decode(encoded);

    REQUIRE(decoded.direction_x == Catch::Approx(command.direction_x));
    REQUIRE(decoded.direction_y == Catch::Approx(command.direction_y));
    REQUIRE(decoded.speed == Catch::Approx(command.speed));
}

TEST_CASE("World state summary carries snapshot bytes", "[network][gameplay]") {
    WorldStateSummary summary{.tick = 512, .payload = {std::byte{0x01}, std::byte{0x02}, std::byte{0x03}}};

    const auto encoded = WorldStateSummary::encode(summary);
    const auto decoded = WorldStateSummary::decode(encoded);

    REQUIRE(decoded.tick == summary.tick);
    REQUIRE(decoded.payload == summary.payload);
}


