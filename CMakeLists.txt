cmake_minimum_required(VERSION 3.20)
project(VectorForge LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)
if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(vectorforge src/flat_index.cpp)
target_include_directories(vectorforge PUBLIC include)
target_compile_features(vectorforge PUBLIC cxx_std_20)

add_executable(vectorforge_cli apps/vectorforge_cli.cpp)
target_link_libraries(vectorforge_cli PRIVATE vectorforge)

include(CTest)
if(BUILD_TESTING)
    add_executable(vectorforge_tests tests/core.cpp)
    target_link_libraries(vectorforge_tests PRIVATE vectorforge)
    add_test(NAME core COMMAND vectorforge_tests)
    add_test(NAME demo COMMAND ${CMAKE_COMMAND}
        "-DCLI=$<TARGET_FILE:vectorforge_cli>"
        "-DEXPECTED=${CMAKE_CURRENT_SOURCE_DIR}/tests/demo.out"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/demo.cmake")
endif()
