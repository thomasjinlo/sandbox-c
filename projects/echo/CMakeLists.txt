cmake_minimum_required(VERSION 3.16)
project(echo C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(server src/server.c)

target_compile_options(server PRIVATE -Wall -Wextra -Wpedantic)
