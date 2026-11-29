# Native AOT Graphics

The experimental native path uses the OW compiler's direct `extern fn` ABI
from ow-lang PR #66 (pin d27146caba4dc313bea7ba741e54900aeef87154).
It links GLFW and OpenGL 3.3 core without Java, JNI or LWJGL at runtime.

Install Clang, pkg-config, GLFW and GL development packages. Build the pinned
compiler with Maven, then run from the Graphics repository root:

```sh
bash native-aot/build.sh ../ow-lang/target/OwIDE.jar examples/native_gl/main.ow target/native-gl
./target/native-gl
```

The public OW bindings are in `src/native/Graphics.ow`.
One window owns the shared shader, vertex buffer and vertex array. Close the
window to release resources; reopening recreates the resources. Begin each
frame before drawing and present after drawing. 3D cubes use perspective
projection and depth testing, and screen rectangles use top-left logical
pixels. Draw 2D overlays last. Mouse position is in logical window pixels;
pixel readback is in physical framebuffer pixels.

The C host is Linux-first; Windows/macOS GL loaders and packaging are not
verified. Only a fixed camera, opaque cubes, solid rectangles, mouse input
and window/frame lifecycle are available. General mesh/texture ownership,
arbitrary shaders, material/scene/animation APIs, and parity with the
Java-hosted graphics library are later stages.
