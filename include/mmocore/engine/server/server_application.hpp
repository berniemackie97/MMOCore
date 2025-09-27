#pragma once

#include "mmocore/engine/core/application.hpp"
#include "mmocore/engine/server/network/network_manager.hpp"

#include <memory>

namespace mmocore::engine::server {

/**
 * @brief Engine-provided base class for dedicated server applications.
 */
class ServerApplication : public core::Application, public network::NetworkEventListener {
public:
    explicit ServerApplication(core::ApplicationConfig config,
                               std::unique_ptr<network::NetworkManager> network_manager = nullptr,
                               core::ClockSourcePtr clock = nullptr,
                               SleepFunction sleep = {});
    ~ServerApplication() override = default;

    [[nodiscard]] network::NetworkManager& network_manager() noexcept { return *network_manager_; }
    [[nodiscard]] const network::NetworkManager& network_manager() const noexcept { return *network_manager_; }

protected:
    void on_initialize() final;
    void on_tick(std::chrono::nanoseconds delta_time) final;
    void on_shutdown() final;

    virtual void configure_network(network::NetworkManager& manager);
    virtual void on_startup();
    virtual void on_server_tick(std::chrono::nanoseconds delta_time) = 0;
    virtual void on_teardown();

    void on_peer_connected(network::PeerId peer) override;
    void on_peer_disconnected(network::PeerId peer) override;
    void on_message_received(network::PeerId peer, const network::NetworkMessage& message) override;

    virtual void handle_peer_connected(network::PeerId peer);
    virtual void handle_peer_disconnected(network::PeerId peer);
    virtual void handle_message_received(network::PeerId peer, const network::NetworkMessage& message);

private:
    std::unique_ptr<network::NetworkManager> network_manager_;
};

}  // namespace mmocore::engine::server
