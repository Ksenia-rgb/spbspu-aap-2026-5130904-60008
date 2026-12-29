cmake_minimum_required(VERSION 3.10)
project(dmitrij_vitvickij_p5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab
  main.cpp
  ../common/demo.cpp
  ../common/geometry.cpp
  ../common/rectangle.cpp
  ../common/square.cpp
  ../common/diamond.cpp
)

target_include_directories(lab PRIVATE ../common)
target_compile_options(lab PRIVATE -Wall -Wextra -Wpedantic)
