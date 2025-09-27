# Vulkan Renderer Status

The Vulkan backend now drives the full presentation loop instead of stopping at surface creation. The implementation follows the canonical bootstrap sequence so future rendering features can grow without rewriting the foundation.

## What Is Implemented
- Instance creation with validation layers (when available) and debug messenger wiring.
- SDL-backed surface creation and queue-family discovery that guarantees graphics + present support.
- Physical device selection with swapchain capability checks and anisotropy requirements.
- Logical device initialisation, swapchain creation, colour image views and a single-pass render pass.
- Per-swapchain framebuffers, command pool allocation and per-image primary command buffers that clear the back buffer.
- Frame pacing via the classic two-frame sync primitives (acquire + present semaphores, in-flight fences) with robust handling of suboptimal/out-of-date swapchains.
- Resize handling that waits for non-minimised windows, tears down the swapchain safely and rebuilds the dependent resources.

## Still To Do
- Pipeline layout, shader module and descriptor management for real scene rendering.
- Depth/stencil attachments, multisampling support and colour space selection overrides.
- GPU resource lifetime tracking (buffers, textures) and staging/transfer helpers.
- Render graph integration so higher-level systems can schedule passes declaratively.
- Extensive validation and capture-friendly debug markers for renderdoc/rgp workflows.

Keep this document updated as new functionality lands so contributors know the current capabilities and planned milestones.
