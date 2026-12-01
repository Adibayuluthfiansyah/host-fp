cmake_minimum_required(VERSION 3.20)

project(host-fp
  VERSION 0.0.1
  LANGUAGES C
)


set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(collector)

