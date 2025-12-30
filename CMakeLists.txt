cmake_minimum_required(VERSION 3.15)
project(HTTFuckingPServer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(
    src
)

add_executable(HTTFuckingPServer
    src/main.cpp
    src/HTTP.cpp
)

if (WIN32)
    target_link_libraries(HTTFuckingPServer ws2_32)
endif()
