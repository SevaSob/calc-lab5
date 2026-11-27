cmake_minimum_required(VERSION 3.20)

project(calc_lab5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(calc_core
    src/error.cpp
    src/token.cpp
    src/lexer.cpp
    src/ast.cpp
    src/parser.cpp
    src/calculator.cpp
    src/help.cpp
)

target_include_directories(calc_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

if(MSVC)
    target_compile_options(calc_core PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(calc_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(calc src/main.cpp)
target_link_libraries(calc PRIVATE calc_core)

if(MSVC)
    target_compile_options(calc PRIVATE /W4 /permissive- /utf-8)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(lexer_tests tests/test_lexer.cpp)
    target_link_libraries(lexer_tests PRIVATE calc_core)
    add_test(NAME lexer_tests COMMAND lexer_tests)

    add_executable(calc_tests tests/test_calculator.cpp)
    target_link_libraries(calc_tests PRIVATE calc_core)
    add_test(NAME calc_tests COMMAND calc_tests)
    add_test(NAME help_test COMMAND calc --help)
    set_tests_properties(help_test PROPERTIES PASS_REGULAR_EXPRESSION "Usage:")
endif()
