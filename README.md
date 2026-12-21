# gfx-ground-up

Learning graphics programming from the fundamentals, by writing everything myself:
math → software rasterizer → OpenGL → Vulkan → GPU compute → CUDA.

One repo, one folder per stage. Progress is logged weekly in [`devlog/`](devlog/) and tagged (`week-01`, `week-02`, ...).

## Progress

- [x] **01 – Math** (`01-math/`): vectors, matrices, transforms. Done in week 01 ([devlog](devlog/week-01.txt)); the camera matrices (`lookAt`, `perspective`) come with the rasterizer in week 02.
- [ ] **02 – Software rasterizer** (`02-rasterizer/`): lines, triangles, depth buffer, shading
- [ ] **03 – OpenGL** (`03-opengl/`)
- [ ] **04 – Vulkan**
- [ ] **05 – GPU compute** (Vulkan/OpenGL compute)
- [ ] **06 – CUDA**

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
- CUDA needs an NVIDIA GPU, so that stage will use a cloud or borrowed machine.

## Debugging

RenderDoc and the Vulkan validation layers (always on).
