cmake_minimum_required(VERSION 3.14)
project(list_serializer CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(list_serializer main.cpp)
target_compile_options(list_serializer PRIVATE -Wall -Wextra -O2)
