# Custom Game Engine

A 3D game engine developed from scratch in C++,
using OpenGL for rendering, SDL2 for window
management and input, OpenAL for audio and
Bullet Physics for rigid body simulation.

![Stanford Dragon](https://joshmarkey.github.io/assets/projects/gameEngine/Dragon.webp)

## Features

- Entity-component architecture with templated
  component creation and retrieval
- Real-time rendering using OpenGL and custom GLSL shaders
- OBJ model loading and texture mapping
- Directional and point lighting
- Dynamic shadow mapping
- Configurable material properties
- Wireframe rendering and 4x MSAA
- Rigid body physics and colliders
- Resource caching and lifetime management
- Positional audio
- Keyboard, mouse and controller input
- GUI and bitmap font rendering

## Demonstration

The engine includes three demonstration scenes:

| Scene | Description |
|---|---|
| Physics | Simulation of 150 dynamic rigid bodies |
| Lighting | Dynamic lights, shadows and material properties |
| Rendering | An 871,414-triangle Stanford Dragon, with solid and wireframe rendering |

The demonstration also displays live FPS and
frame time measurements.

| Physics | Lighting |
| :---: | :---: |
| ![Physics](https://joshmarkey.github.io/assets/projects/gameEngine/Physics.webp) | ![Lighting](https://joshmarkey.github.io/assets/projects/gameEngine/Lighting.webp) |

| Solid Rendering | Wireframe Rendering |
| :---: | :---: |
| ![Solid](https://joshmarkey.github.io/assets/projects/gameEngine/Dragon.webp) | ![Wireframe](https://joshmarkey.github.io/assets/projects/gameEngine/WireFrame.webp) |

[Full demonstration and technical breakdown](https://joshmarkey.github.io/projects/game-engine.html)

## Controls

| Key | Action |
|---|---|
| 1 | Physics scene |
| 2 | Lighting scene |
| 3 | Rendering scene |
| F | Toggle wireframe |
| R | Reset scene |
| P | Play full demonstration |
| 4 | Play short demonstration |
| Esc | Exit |

## Building

The project uses CMake and includes the required
third-party libraries.

### Requirements

- Windows (64-bit)
- Visual Studio 2022 with C++ development tools
- CMake

Clone the repository and build in Release mode:

```powershell
git clone https://github.com/JoshMarkey/GameEngine.git
cd GameEngine
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --target demo
```

### Running

Make the required DLLs available and run the demo
from the build directory:

```powershell
$env:PATH = "$(Resolve-Path 'contrib/windows-cl-amd64/bin');$env:PATH"
cd build
.\Release\demo.exe
```

## Asset Credits

- Stanford Dragon — Stanford University Computer Graphics Laboratory
- DejaVu Sans Mono — DejaVu Fonts

Original asset attribution and licensing information
is included in the corresponding resource directories.