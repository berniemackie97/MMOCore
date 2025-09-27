# Networking Transport & Gameplay Protocol

The networking stack now ships with both an asynchronous TCP transport and a first-pass gameplay protocol to make future server/client integration easier.

## Transport Options
- `LoopbackTransport` remains the default for deterministic tests and offline simulations.
- `AsyncTcpTransport` (enabled when Asio is available) hosts a TCP listener on an IO thread, assigns incremental peer identifiers, performs length-prefixed framing and surfaces transport events back to the main thread without blocking.
- `NetworkConfig::use_async_transport` flips `NetworkManager` to spin up the asynchronous transport automatically; direct dependency injection is still supported for custom transports.
- Synchronisation is handled via lock-protected queues so the engine loop can safely poll events at its own pace.

## Protocol Helpers
- `engine::server::network::protocol` now owns the wire format: a 2-byte message type followed by a 4-byte payload length (big-endian) and raw payload bytes.
- `game::network::protocol` provides strongly typed helpers for the initial gameplay messages:
  - `HandshakeRequest` / `HandshakeResponse`
  - `Heartbeat`
  - `ChatBroadcast`
  - `MovementCommand`
  - `WorldStateSummary`
- All helpers validate message types, guard against malformed payloads and use portable encoding routines so client/server implementations stay in sync.

## Next Steps
- Add authentication/authorization stages on top of the handshake exchange.
- Introduce reliability/ordering guarantees per message category (lightweight reliable UDP or QUIC research).
- Implement binary compression and delta encoding for large world-state payloads.
- Extend the protocol helpers with error codes and rich metadata once gameplay systems demand it.

Keep this document in sync with future protocol revisions so gameplay engineers and tooling authors can rely on a single source of truth.
