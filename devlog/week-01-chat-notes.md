# Week 01: session notes (math stage)

Notes from the tutoring session while building `vec3`, `vec4` and `mat4` in `01-math/`.
This is a reference for writing `week-01.md`, not the devlog itself.

## Where things stand

- [x] `vec3`: `length`, `dot`, `cross`, `normalize`, `+`, `-`, unary `-`, scalar `*` (both orders), `/`
- [x] `vec4`
- [x] `mat4` with identity constructor
- [x] `mat4 * vec4`
- [x] `mat4 * mat4`, with a test harness in `main.cpp`
- [ ] `translate`, `scale`, `rotateZ`, `rotateX`, `rotateY`
- [ ] Composition test (`T * R * S` against step-by-step)
- [ ] `transpose`, `inverse`
- [ ] The coordinate chain (model, world, view, clip, NDC, screen) on paper; `lookAt` / `perspective` later
- [ ] Devlog, README tick, `week-01` tag

## Decisions made

- **Convention:** column vectors (`M * v`), column-major storage. Element (row, col) is at `data[col * 4 + row]`. Translation lives in `data[12..14]`.
- **`vec3` is a struct, free functions for `dot`, `cross`, `normalize`.** `length()` is a `const` member.
- **Header-only math:** `vec3.h`, `vec4.h`, `mat4.h` with `#pragma once`; free functions are `inline`.
- **`vec4()` defaults to `w = 1`** (a point at the origin).
- **`normalize` of the zero vector returns the zero vector** (no NaN). Degenerate triangles are real data in a rasterizer.
- **`operator/` asserts the divisor is non-zero.** `float / vec3` is deliberately not defined.
- **`vec4` is a standalone struct, not derived from `vec3`.** Inherited `length`/`dot` would silently ignore `w`.

## Things that tripped me up (devlog material)

- **`new` vs a local variable.** A 12-byte struct doesn't need the heap. Where a value comes from (user input) has nothing to do with where it is stored. RAII is the thing to read about.
- **`const` placement.** `float length() const` makes the function read-only. `const float length()` only makes the returned value const.
- **Missing `#include <cmath>`.** It compiled on macOS only because `<iostream>` pulled it in indirectly; GCC on Linux may reject it. Include what you use.
- **`cross` sign on the j component.** The determinant expansion has a minus in front of the whole j bracket. A test with zero components hid the bug; (1,2,3) x (4,5,6) = (-3, 6, -3) and `dot(cross(a, b), a) == 0` caught it.
- **A normalized vector has length 1, not 0.** A zero-length vector has no direction.
- **A misplaced `return` in `normalize`** (inside the `else`) left the zero case with no return: undefined behavior.
- **Backwards `assert`.** `assert(x == 0)` aborts on valid input; assert the condition that must be true.
- **Identity stride.** `i % 4 == 0` puts ones in the first row of every column. The diagonal of a column-major 4x4 is indices 0, 5, 10, 15.
- **An extra `int` member in `mat4`** would break the 64-byte layout needed for GPU uploads.
- **Matrix multiply without `k`.** Each result element is a sum of four products; using `row`/`col` instead of `k` in the indices gave an elementwise product instead.

## Reference: column-major indexing

```
index = col * 4 + row

col0: m[0]  m[1]  m[2]  m[3]
col1: m[4]  m[5]  m[6]  m[7]
col2: m[8]  m[9]  m[10] m[11]
col3: m[12] m[13] m[14] m[15]
```

## Reference: building transform matrices

Each column is where a basis vector lands: column 0 is where i lands, column 1 is j, column 2 is k, column 3 is the origin.

- **Scale (sx, sy, sz):** diagonal is sx, sy, sz, 1.
- **Translate (tx, ty, tz):** identity, with column 3 = (tx, ty, tz, 1).
- **Rotation about an axis:** the axis column and row stay as in the identity; the 2x2 block of the other two axes holds cos and sin. Check signs with a quarter turn: 90 degrees about z sends (1,0,0) to (0,1,0).
- `std::cos` / `std::sin` take radians.

## Reference: hand-checked results used in the tests

- A = (1..16), B = (16..1) in column-major order.
  - A x B flat: `386 444 502 560 | 274 316 358 400 | 162 188 214 240 | 50 60 70 80`
  - B x A flat: `80 70 60 50 | 240 214 188 162 | 400 358 316 274 | 560 502 444 386`
- Scale by 2 (S) and translate x by 5 (T), applied to the point (1,0,0,1):
  - `(T * S) * p` = (7, 0, 0, 1): scale first, then translate
  - `(S * T) * p` = (12, 0, 0, 1): translate first, then scale
- A direction (w = 0) is not moved by a translation.

## Next

1. Builders: `translate`, `scale`, `rotateZ`, `rotateX`, `rotateY`, tested with the existing `check` helper.
2. Composition test.
3. `transpose`, then `inverse`.
4. Write `devlog/week-01.md`, tick the README, tag `week-01`.
