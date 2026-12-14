# 375-GraphicsEngine

A real-time 3D graphics engine written from scratch in **C++20** and **modern OpenGL (3.3 core)**.
I built it one assignment at a time for CSCI 375 (Computer Graphics) at Millersville University in Fall 2026.

It starts as a program that draws a few colored triangles. By the end it has its own vector and matrix math library, a free-moving camera with three kinds of projection, models loaded from OBJ files, Phong lighting with several kinds of light, textured materials, and an animated hierarchical character.

![Language](https://img.shields.io/badge/C%2B%2B-20-blue) ![OpenGL](https://img.shields.io/badge/OpenGL-3.3%20core-green)

## Final project: a walking Minecraft avatar

The last assignment ([`code/A10Project`](code/A10Project)) adds **hierarchical models** to the engine. My own Minecraft character, built in Blockbench from my skin, walks in a circle on a grass floor. Its arms and legs swing from the shoulders and hips, and its head looks around. Only the body's transform moves the character around the circle. The head, arms, and legs follow because they are its children in a joint tree:

```
local = T(pivot) · R(angle, axis) · T(−pivot)
world = parentWorld · local
```

[`code/A10Project/README.md`](code/A10Project/README.md) has the full write-up: the joint structure, a worked example of the pivot math, the animation loop, and the problems I ran into.

## Features

- **Math library from scratch**: `Vector3`, `Vector4`, `Matrix3`, `Matrix4`, and `Transform` (an affine transform made of a 3×3 matrix and a translation). The engine uses these instead of GLM. `Vector3` and `Matrix3` have Catch2 unit tests.
- **Camera**: moves along its own axes, turns by mouse drag, and resets to its start pose. It supports symmetric perspective, asymmetric perspective (an off-axis frustum), and orthographic projections, and the mouse wheel zooms.
- **Smooth input**: `KeyBuffer` and `MouseBuffer` record which keys and buttons are held, so movement happens every frame instead of on key repeat.
- **Meshes and scenes**: a `Mesh` base class with `ColorsMesh`, `NormalsMesh`, and `TexturedMesh` subclasses. A `Scene` holds meshes and lights, and the user can pick one mesh at a time and move, turn, or scale it.
- **Model loading**: OBJ models are loaded with Assimp, and their materials (`Ka`, `Kd`, `Ks`, `Ns`, and texture maps) come from the MTL file.
- **Lighting**: Gouraud (per vertex) and Phong (per fragment) shaders, with up to 8 directional, point, or spot lights, all computed in eye space.
- **Textures**: image loading with `stb_image`. The avatar's skin uses nearest-neighbor filtering so the pixel art stays sharp.
- **Hierarchical animation**: a joint tree in which each part rotates about its own pivot and inherits its parent's world transform.

## Repository layout

Each assignment folder is a complete, buildable snapshot of the engine at that point. Later folders build on earlier ones.

| Folder | Assignment | What was added |
|---|---|---|
| [`warmup/A01Primitives`](warmup/A01Primitives) | A01 Primitives | First OpenGL program: shaders, VAOs and VBOs, drawing triangles |
| [`code/A03Camera`](code/A03Camera) | A02–A03 Mesh & Camera | `Mesh` and `Scene` classes, a custom scene, and a movable camera |
| [`code/A04Vector`](code/A04Vector) | A04 Vector | `Vector3` with unit tests; the camera switches from GLM to `Vector3`; `KeyBuffer` |
| [`code/A05Matrix`](code/A05Matrix) | A05 Matrix | `Matrix3` with unit tests |
| [`code/A06Transform`](code/A06Transform) | A06 Transform | `Transform`; meshes move, turn, and scale in their own frame; mouse look |
| [`code/A07Projections`](code/A07Projections) | A07 Projections | `Vector4` and `Matrix4`; symmetric, asymmetric, and orthographic projections |
| [`code/A08Models`](code/A08Models) | A08 Models | `Geometry`, `ColorsMesh`, `NormalsMesh`, and loading OBJ files with Assimp |
| [`code/A09Lighting`](code/A09Lighting) | A09 Lighting | `LightSource` classes, `Material`, and Gouraud and Phong shaders |
| [`code/A10Project`](code/A10Project) | A10 Project | Textures, materials from MTL files, and the hierarchical walking avatar |

Each submission is also tagged in git (`a01primitives` through `a10project`).

## Building and running

### Dependencies

- A C++20 compiler (g++ or clang++)
- OpenGL 3.3 or later
- [GLFW](https://www.glfw.org/), [GLEW](https://glew.sourceforge.net/), and [GLM](https://github.com/g-truc/glm) (the early assignments use GLM)
- [Assimp](https://github.com/assimp/assimp) (A08 and later)
- [Catch2 v3](https://github.com/catchorg/Catch2), only for the unit tests

On Debian or Ubuntu:

```bash
sudo apt install build-essential libglfw3-dev libglew-dev libglm-dev libassimp-dev catch2
```

On macOS with Homebrew:

```bash
brew install glfw glew glm assimp catch2
```

### Build and run

Run the program from inside its assignment folder, because shaders and models are loaded by relative path:

```bash
cd code/A10Project
make
./Main.out
```

To run the unit tests (`TestVector3` from A04 on, `TestMatrix3` from A05 on):

```bash
make TestVector3.out TestMatrix3.out && ./TestVector3.out && ./TestMatrix3.out
```

`make clean` removes the build output.

## Controls (final version)

| Input | Action |
|---|---|
| **W / S** | Move the camera forward / back |
| **A / D** | Move the camera left / right |
| **F / C** | Move the camera up / down |
| **Left drag** | Turn the camera |
| **Scroll wheel** | Zoom (field of view) |
| **R** | Reset the camera |
| **P / [ / O** | Symmetric perspective / asymmetric perspective / orthographic projection |
| **− / =** | Select the previous / next mesh |
| **J / L, I / K, N / M** | Yaw, pitch, and roll the selected mesh |
| **1 / 2, 3 / 4, 5 / 6** | Move the selected mesh right/left, up/down, back/forward |
| **7 / 8** | Grow / shrink the selected mesh |
| **Esc** | Quit |

## Documentation

Every assignment folder has a `Doxyfile`. Run `doxygen` in a folder to generate HTML API docs from the source comments.

## Credits

- The starter code, the Makefile, and the course framework (`OpenGLContext`, `ShaderProgram`, and parts of the shaders) came from **Dr. Chad Hogg** and **Dr. Gary M. Zoppetti** at Millersville University. The engine features listed above are my own work on top of that framework.
- [`stb_image.h`](https://github.com/nothings/stb) by Sean Barrett, for loading images.
- The avatar was modeled in [Blockbench](https://www.blockbench.net/) from my own skin. The crate model and textures came with the assignment.

**Author:** Calvin Becker
