# AGENTS.md

Small C23/raylib game. Build is the only verification — there are no tests, lint targets, or CI.

## Build

- Linux: `./build-linux.sh` → `build-linux/tabletop`
- Windows cross-build (from Linux): `./build-windows.sh` → `build-windows/tabletop.exe`
- The scripts are just `cmake --preset <name>` + `cmake --build --preset <name>`. Presets write into `build-linux/` / `build-windows/`, which are gitignored and safe to delete/reconfigure.
- Requires CMake ≥ 4.5, clang for Linux (`cmake/linux.cmake`), and mingw-w64 for Windows (`cmake/windows.cmake`). `CMakeLists.txt` rejects non-Linux build hosts even for the Windows cross-build.
- Both targets use raylib's SDL backend (`PLATFORM=SDL`) with SDL3 built statically from `vendor/SDL`. `SDL_AUDIO=OFF` because raylib audio uses miniaudio.
- The Linux binary links SDL3/raylib statically but loads Wayland/X11 at runtime. The Windows exe is self-contained: no `SDL3.dll`.
- `.clangd` points at `build-linux` for `compile_commands.json`, so configure with the Linux preset before expecting IDE/LSP features.

## Toolchain constraints

- App sources compile with `-Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Werror`. Implicit narrowing and sign conversions fail the build; add explicit casts (see `update_scale()` in `src/main.c`).
- raylib is built with a reduced feature set (see the `SUPPORT_*` block in `CMakeLists.txt`): RMODELS/3D models, image generation/export, gestures, and camera APIs are compiled out, so calls to them fail at link time. BMP/GIF/QOI/DDS/FNT loading, clipboard images, and TraceLog output are also disabled. Re-enable the specific `SUPPORT_*` flag rather than vendoring around it.
- `SDL_HAPTIC=OFF` does not disable gamepad rumble: raylib's SDL backend implements `SetGamepadVibration()` via `SDL_RumbleGamepad` in the joystick subsystem. Don't enable SDL_HAPTIC just for vibration.

## Third-party code

- `vendor/raylib` (6.2), `vendor/enet` (2.7.3), and `vendor/SDL` (3.4.22) are git submodules; run `git submodule update --init --recursive` after cloning. Do not modify them.
- ENet is used header-only. `ENET_IMPLEMENTATION` may be defined in exactly one translation unit (`src/network.c`); never define it in another `.c` file or symbols will duplicate.
- `vendor/enet/CMakeLists.txt` is not used; the app only adds `vendor/enet/include`.

## Layout and conventions

- `src/main.c`: application loop and `State` machine. A new `State` needs a case in **both** switches in `main.c` (input handling and drawing).
- `src/network.c` + `include/network.h`: ENet init/deinit behind a global static state; no gameplay networking yet.
- New `.c` files must be added explicitly to the `add_executable(tabletop ...)` source list in `CMakeLists.txt`.
- Formatting: `clang-format -i src/*.c include/*.h` with `.clang-format` (LLVM, 4-space indent, left-aligned pointers, 100 cols); existing code uses same-line opening braces.
