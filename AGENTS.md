# AGENTS.md

Small C23/raylib game. Build is the only verification step — there are no tests, lint targets, or CI.

## Build

- Linux: `./build-linux.sh` → `build-linux/tabletop`
- Windows cross-build (from Linux): `./build-windows.sh` → `build-windows/tabletop.exe`
- Both scripts run `cmake --preset <name>` then build. Presets write into `build-linux/` / `build-windows/`.
- Requires CMake ≥ 4.4 and clang (set in `cmake/linux.cmake`). CMakeLists rejects non-Linux build hosts even for the Windows cross-build.
- `.clangd` points at `build-linux` for `compile_commands.json`, so configure with the Linux preset before expecting IDE/LSP features.
- Run the game under Wayland: raylib's GLFW is configured Wayland-only (`GLFW_BUILD_X11 OFF`); there is no X11 fallback.

## Third-party code

- `vendor/raylib` and `vendor/enet` are checked into the tree; do not modify them.
- ENet is used header-only. `ENET_IMPLEMENTATION` may be defined in exactly one translation unit (`src/network.c`); never define it in another `.c` file or symbols will duplicate.
- `vendor/enet/CMakeLists.txt` is not used; the app only adds `vendor/enet/include`.

## Layout and conventions

- `src/main.c`: application loop and `State` machine; `src/network.c`: global static network state behind `include/network.h`.
- A new `State` needs a case in **both** switches in `main.c` (input handling and drawing).
- New `.c` files must be added explicitly to the `add_executable(tabletop ...)` source list in `CMakeLists.txt`.
- Formatting: clang-format with `.clang-format` (LLVM, 4-space indent, left-aligned pointers, 100 cols). Build flags include `-Wall -Wextra`.
