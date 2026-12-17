# FourSeasons

A realistic 3D island with a day/night cycle and four seasons, written from scratch in C++ and OpenGL.

Time of day and time of year drive the whole world: sunlight and moonlight, sky color, water, grass, foliage, snow and weather all change smoothly as time passes.

## Tech stack

- **C++20**
- **OpenGL 3.3 Core**
- **SDL3**: window, input, OpenGL context
- **glad**: OpenGL function loader
- **glm**: math
- **Dear ImGui**: debug UI
- **stb_image**: image loading
- **CMake**

All dependencies are included in `vendor/`.

## Building

Requirements: CMake 3.20+ and Visual Studio 2022.

```powershell
.\run.ps1
```

This configures the project, builds the Debug configuration and runs the game.

Or manually:

```powershell
cmake -S . -B build
cmake --build build --config Debug
.\build\Debug\FourSeasons.exe
```

## Project structure

```
src/
  main.cpp      entry point
  Core/         application and main loop
  Platform/     window and OpenGL context (SDL3)
  Graphics/     shaders, meshes, textures, camera
vendor/         third-party libraries
```

## Progress

- [x] Window, OpenGL context, main loop
- [x] Shaders and first triangle
- [x] Textures
- [x] 3D and camera
- [x] Debug UI (ImGui)
- [x] Lighting
- [x] Island terrain
- [ ] Day/night cycle
- [ ] Water
- [ ] Shadows and HDR
- [ ] Vegetation
- [ ] Four seasons
- [ ] Weather
