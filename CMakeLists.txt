cmake_minimum_required(VERSION 3.20)

project(calc_lab5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(calc_core
    src/error.cpp
    src/token.cpp
    src/lexer.cpp
    src/calculator.cpp
)

target_include_directories(calc_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(calc src/main.cpp)
target_link_libraries(calc PRIVATE calc_core)
