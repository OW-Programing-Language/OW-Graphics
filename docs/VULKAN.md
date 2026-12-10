# Experimental Vulkan foundation

The Vulkan bootstrap in `org.owgraphics.vulkan.VulkanDevice` is separate from the existing OpenGL and headless providers. It creates a real Vulkan instance, selects a physical device with a graphics queue, creates a logical device and retrieves that queue. It owns instance/device cleanup, checks Vulkan result codes and enforces thread ownership.

This is a **device bootstrap, not a rendering backend yet**. OW's existing renderer selection and OpenGL runtime operations are unchanged.

## Smoke test (Linux/Windows)

Install a working Vulkan loader and an ICD (a GPU driver or Mesa lavapipe). Install the sibling compiler artifact as described in DEVELOPMENT.md, then run:

```sh
mvn -f native-bridge/pom.xml -DskipTests=false -Dtest=VulkanDeviceTest -Dow.vulkan.smoke=true test
```

The test opens and closes a real Vulkan logical device twice, checks the graphics queue family and rejects access after closure. Normal Maven tests skip the hardware-dependent test unless explicitly enabled. The ordinary VkResult test does not require a Vulkan device. A missing loader or ICD is a test failure in opt-in mode, not a silent fallback.

This initial implementation targets Vulkan 1.0 core device initialization on Linux and Windows; macOS portability extensions and MoltenVK are not implemented. LWJGL's Vulkan binding uses the platform Vulkan loader rather than shipping a GPU driver.

## Follow-on milestones

1. GLFW no-API window, required instance extensions, surface and graphics/present queue selection.
2. Swapchain, image views, command buffers, synchronization and resize/out-of-date handling.
3. Render a real clear and triangle using SPIR-V, with framebuffer verification.
4. Implement typed OW renderer, shader, mesh and texture contracts. Specify clip-space depth/Y conventions and uniform/descriptor layouts; never pass OpenGL IDs to Vulkan.
5. Exercise OW Engine and OW UI against both backends, preserving the existing headless tests.
6. Native LLVM/C ABI Vulkan integration, validation layers and cross-platform driver tests.

The full backend must not be advertised as supported until it can render and pass the relevant tests.
