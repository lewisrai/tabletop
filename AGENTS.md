# AGENTS.md

Small C23/raylib game. Build is the only verification step — there are no tests, lint targets, or CI.

## Build

- Linux: `./build-linux.sh` → `build-linux/tabletop`
- Windows cross-build (from Linux): `./build-windows.sh` → `build-windows/tabletop.exe`
- Both scripts run `cmake --preset <name>` then build. Presets write into `build-linux/` / `build-windows/`.
- Requires CMake ≥ 4.5, clang for Linux (`cmake/linux.cmake`), and the mingw-w64 toolchain for Windows (`cmake/windows.cmake`). CMakeLists rejects non-Linux build hosts even for the Windows cross-build.
- Both platforms use raylib's SDL backend (`PLATFORM=SDL`). SDL3 is built from `vendor/SDL` as a static library (`SDL_SHARED=OFF`, `SDL_STATIC=ON`, `SDL_AUDIO=OFF` — raylib audio is miniaudio).
- The Linux binary links SDL3/raylib statically but still depends on glibc and loads Wayland/X11 at runtime (`SDL_VIDEO_DRIVER=wayland|x11`). The Windows exe is self-contained: no `SDL3.dll`, only Windows system DLLs.
- `.clangd` points at `build-linux` for `compile_commands.json`, so configure with the Linux preset before expecting IDE/LSP features.

## Third-party code

- `vendor/raylib`, `vendor/enet`, and `vendor/SDL` are git submodules; run `git submodule update --init --recursive` after cloning, and do not modify them.
- `vendor/SDL` is pinned to a release tag; raylib requires SDL3 ≥ 3.2.
- ENet is used header-only. `ENET_IMPLEMENTATION` may be defined in exactly one translation unit (`src/network.c`); never define it in another `.c` file or symbols will duplicate.
- `vendor/enet/CMakeLists.txt` is not used; the app only adds `vendor/enet/include`.

## Layout and conventions

- `src/main.c`: application loop and `State` machine; `src/network.c`: global static network state behind `include/network.h`.
- A new `State` needs a case in **both** switches in `main.c` (input handling and drawing).
- New `.c` files must be added explicitly to the `add_executable(tabletop ...)` source list in `CMakeLists.txt`.
- Formatting: clang-format with `.clang-format` (LLVM, 4-space indent, left-aligned pointers, 100 cols). Build flags include `-Wall -Wextra`.
