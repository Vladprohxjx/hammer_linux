# SDL3 platform shell

This directory contains the first isolated Linux platform bootstrap for the Hammer
port. It deliberately builds separately from the legacy editor sources, which still
depend on MFC, Win32 windowing, and VGUI.

## Dependencies

- CMake 3.20+
- A C++17 compiler
- SDL 3.2+ development package with its CMake package config

On Debian/Ubuntu, install the SDL3 development package provided by your distribution
or build SDL3 from its official source.

## Build

From the repository root:

```sh
cmake -S platform/sdl3 -B build-sdl3 -DCMAKE_BUILD_TYPE=Release
cmake --build build-sdl3 --parallel
./build-sdl3/hammer_sdl3_shell
```

The current executable only creates a resizable SDL3 window, processes quit events,
and clears the window. It is a platform-layer starting point, not yet a functioning
Hammer editor. The next integration work is to route SDL input into editor commands,
connect the Source SDK/material-system lifecycle, and replace the MFC/VGUI window and
control layer incrementally.
