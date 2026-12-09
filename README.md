# HomeWorld

A cozy single-player farming game on procedurally generated alien worlds, built on a custom C++20 and OpenGL 4.6 engine. See [GAME_DESIGN_DOCUMENT.md](GAME_DESIGN_DOCUMENT.md) for the design and [MILESTONES.md](MILESTONES.md) for the roadmap.

## Requirements

- CMake 3.25 or later and Ninja.
- A C++20 compiler: MSYS2 UCRT64 GCC or MSVC (Visual Studio 2022).
- A GPU and driver with OpenGL 4.6 core profile support.
- Git, because CMake downloads every dependency on the first configure.

To install the MSYS2 toolchain, run this in an MSYS2 UCRT64 shell:

```sh
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
```

Then add `C:\msys64\ucrt64\bin` to your Windows `PATH`.

## Build, test and run

Run these commands from PowerShell or the VS Code terminal:

```powershell
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
build\debug\HomeWorld.exe
```

Use the `release` preset for an optimized build. `HomeWorld.exe --frames 300` quits after 300 frames, which is useful as a launch smoke test.

> **Git Bash users.** Git Bash puts its own `/mingw64/bin` ahead of MSYS2 on `PATH`, and GCC then fails with no error message. Build from PowerShell, or run `export PATH=/c/msys64/ucrt64/bin:$PATH` first.

## Controls

| Input | Action |
| --- | --- |
| W A S D | Walk, relative to the camera |
| Left Shift | Sprint |
| Space | Hop |
| Right mouse drag | Orbit the camera |
| Mouse wheel | Zoom |
| F1 | Toggle the debug overlay |

The debug overlay shows FPS and draw calls. It can toggle the curved horizon, reload shaders from `assets/shaders/` without a restart, and play a test chime.

## Layout

| Path | Contents |
| --- | --- |
| `src/engine/core` | Window, fixed 60 Hz loop, input, `Scene` interface |
| `src/engine/gl` | OpenGL loader, shaders, meshes (cgltf), textures (stb_image) |
| `src/engine/render` | Orbit camera and the stylized forward renderer |
| `src/engine/physics` | Jolt Physics world and `CharacterVirtual` player |
| `src/engine/audio` | miniaudio playback |
| `src/game` | The valley scene (EnTT), debug overlay and `main` |
| `tests` | Headless CTest checks of the simulation |
| `assets` | Shaders and, later, models, textures and sounds |

## Dependencies

CMake fetches every dependency with `FetchContent`. All of them use permissive licenses: GLFW, GLM, Jolt Physics, EnTT, Dear ImGui, cgltf, stb, miniaudio and nlohmann/json.
