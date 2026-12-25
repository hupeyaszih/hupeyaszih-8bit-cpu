cmake_minimum_required(VERSION 3.16)

project(emulator LANGUAGES C)

set(CMAKE_C\_STANDARD 11)
set(CMAKE_C\_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(emulator
    src/main.c
    src/emulator.c
    src/cpu.c
    src/memory.c
    src/instructions.c
)

target_include_directories(emulator
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
