# gfx-ground-up

Learning graphics programming from the fundamentals, by writing everything myself:
math → software rasterizer → OpenGL → Vulkan → GPU compute → CUDA.

One repo, one folder per stage. Progress is logged weekly in [`devlog/`](devlog/) and tagged (`week-01`, `week-02`, ...).

## Progress

Vulkan is the main focus, so OpenGL is kept short: just enough to understand the pipeline.

- [x] **01 – Math** (`01-math/`, week 1): vectors, matrices, transforms. Done ([devlog](devlog/week-01.txt)). The camera matrices (`lookAt`, `perspective`) arrive with the rasterizer in week 2.
- [ ] **02 – Software rasterizer** (`02-rasterizer/`, week 2): lines, triangles, depth buffer, textures, shading. Milestone: a textured, lit head model drawn by my own code.
- [ ] **03 – OpenGL, just enough** (`03-opengl/`, weeks 3–4): window and context, buffers, shaders, textures, fly camera, Phong lighting, model loading, depth/culling/blending, one post-effect, RenderDoc. Milestone: a small lit, textured model viewer.
- [ ] **04 – Vulkan** (weeks 5–12): triangle, buffers/VMA/descriptors, textures/depth/glTF/MSAA/ImGui, synchronization, shadows, PBR, deferred shading + SSAO, engine structure. Milestone: a Vulkan renderer with glTF, PBR, shadows and deferred lighting.
- [ ] **05 – Vulkan compute** (weeks 13–16): parallel patterns, GPU particles, clustered lighting, profiling, demo video. Milestone: a renderer with measured performance.
- [ ] **06 – CUDA** (after week 16): on an NVIDIA GTX 1050 Ti (CUDA 12.x).

From week 8, alongside this repo, I'll also contribute to open-source Vulkan projects.

## Building

Requires CMake and a C++ compiler. Dependencies are fetched with `FetchContent` at pinned versions, so there is nothing to install by hand.

```
cmake -S . -B build
cmake --build build
./build/01-math/math_demo
```

`math_demo` runs the stage 01 test checks and prints `PASS` or `FAIL` for each.

## Platforms

Developed on macOS (Apple Clang) and Linux (Mesa/RADV). Everything stays portable between the two.

- macOS: OpenGL is capped at 4.1 (no compute shaders, debug output or DSA). Vulkan runs through MoltenVK.
- Linux: OpenGL 4.6 and native Vulkan.
- CUDA needs an NVIDIA GPU. The CUDA stage runs on a GTX 1050 Ti.

## Debugging

RenderDoc and the Vulkan validation layers (always on).
