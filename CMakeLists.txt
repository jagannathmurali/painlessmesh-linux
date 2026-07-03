cmake_minimum_required(VERSION 3.16)
project(painlessmesh-linux)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

find_package(Boost CONFIG QUIET COMPONENTS system)

enable_testing()

include(cmake/Linux.cmake)
