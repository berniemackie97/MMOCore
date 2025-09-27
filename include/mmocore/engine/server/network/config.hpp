#pragma once

#include <cstdint>
#include <string>

namespace mmocore::engine::server::network {

struct NetworkConfig {
    std::uint16_t listen_port{7777};
    std::string bind_address{"0.0.0.0"};
    bool use_async_transport{false};
};

}  // namespace mmocore::engine::server::network
