cmake_minimum_required(VERSION 4.5)

if(NOT CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux")
    message(FATAL_ERROR "only Linux hosts are supported for building (found '${CMAKE_HOST_SYSTEM_NAME}')")
endif()

project(tabletop C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(PLATFORM SDL CACHE STRING "" FORCE)

set(SDL_AUDIO OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_INSTALL OFF CACHE BOOL "" FORCE)
set(SDL_INSTALL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)

add_subdirectory(vendor/SDL)
add_subdirectory(vendor/raylib)

add_executable(tabletop
    src/main.c
    src/network.c
)

target_include_directories(tabletop PRIVATE include)
target_include_directories(tabletop SYSTEM PRIVATE vendor/enet/include)
target_compile_options(tabletop PRIVATE -Wall -Wconversion -Werror -Wextra -Wpedantic -Wsign-conversion)
target_link_libraries(tabletop PRIVATE raylib)

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_link_libraries(tabletop PRIVATE m)
    target_link_options(tabletop PRIVATE -s)
elseif(WIN32)
    target_link_libraries(tabletop PRIVATE winmm ws2_32)
    target_link_options(tabletop PRIVATE -s -static)
endif()
