cmake_minimum_required(VERSION 3.16)

project(assembler LANGUAGES C)

set(CMAKE_C\_STANDARD 11)
set(CMAKE_C\_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(assembler
    src/main.c
    src/instructions.c
    src/hstrview.c
    src/lexer.c
    src/hvector.c
    src/parser.c
    src/bin_writer.c
)

target_include_directories(assembler
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
