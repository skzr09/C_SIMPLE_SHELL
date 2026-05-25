cmake_minimum_required(VERSION 3.10)
project(C_SIMPLE_SHELL C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Include directories
include_directories(include)

# Add executable target
add_executable(myshell main.c
    src/parser.c
    src/execute.c
)
