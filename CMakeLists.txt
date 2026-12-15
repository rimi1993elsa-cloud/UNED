cmake_minimum_required(VERSION 3.16)
project(UNED_ZeroFoundation VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(uned_core INTERFACE)
target_include_directories(uned_core INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(test_zero_foundation tests/test_zero_foundation.cpp)
target_link_libraries(test_zero_foundation PRIVATE uned_core)

if(MSVC)
    target_compile_options(test_zero_foundation PRIVATE /W4 /O2)
else()
    target_compile_options(test_zero_foundation PRIVATE -Wall -Wextra -Wpedantic -O3)
endif()

enable_testing()
add_test(NAME ZeroFoundationInvariants COMMAND test_zero_foundation)
