cmake_minimum_required(VERSION 4.5)

if(NOT CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux")
    message(FATAL_ERROR "only Linux hosts are supported for building (found '${CMAKE_HOST_SYSTEM_NAME}')")
endif()

project(tabletop C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(PLATFORM SDL CACHE STRING "raylib desktop backend" FORCE)
elseif(WIN32)
    set(PLATFORM Desktop CACHE STRING "raylib desktop backend" FORCE)
endif()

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
elseif(WIN32)
    target_link_libraries(tabletop PRIVATE winmm ws2_32)
    target_link_options(tabletop PRIVATE -s -static)
endif()
