cmake_minimum_required(VERSION 3.16)
project(UNED_Foundation VERSION 0.7.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(uned_core INTERFACE)
target_include_directories(uned_core INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

function(uned_configure_target target_name)
    target_link_libraries(${target_name} PRIVATE uned_core)
    if(MSVC)
        target_compile_options(${target_name} PRIVATE /W4 /O2)
    else()
        target_compile_options(${target_name} PRIVATE -Wall -Wextra -Wpedantic -O3)
    endif()
endfunction()

# Tests
add_executable(test_zero_foundation tests/test_zero_foundation.cpp)
uned_configure_target(test_zero_foundation)

add_executable(test_dynamics_resonance tests/test_dynamics_resonance.cpp)
uned_configure_target(test_dynamics_resonance)

add_executable(test_adaptation_emergence tests/test_adaptation_emergence.cpp)
uned_configure_target(test_adaptation_emergence)

add_executable(test_decentralized_equilibrium tests/test_decentralized_equilibrium.cpp)
uned_configure_target(test_decentralized_equilibrium)

add_executable(test_spacetime_causality tests/test_spacetime_causality.cpp)
uned_configure_target(test_spacetime_causality)

add_executable(test_matter_quantization tests/test_matter_quantization.cpp)
uned_configure_target(test_matter_quantization)

add_executable(test_observer_cognition tests/test_observer_cognition.cpp)
uned_configure_target(test_observer_cognition)

# Examples
add_executable(wave_resonance_demo examples/wave_resonance_demo.cpp)
uned_configure_target(wave_resonance_demo)

add_executable(adaptation_emergence_demo examples/adaptation_emergence_demo.cpp)
uned_configure_target(adaptation_emergence_demo)

add_executable(decentralized_mesh_demo examples/decentralized_mesh_demo.cpp)
uned_configure_target(decentralized_mesh_demo)

add_executable(spacetime_causality_demo examples/spacetime_causality_demo.cpp)
uned_configure_target(spacetime_causality_demo)

add_executable(matter_soliton_demo examples/matter_soliton_demo.cpp)
uned_configure_target(matter_soliton_demo)

add_executable(observer_cognition_demo examples/observer_cognition_demo.cpp)
uned_configure_target(observer_cognition_demo)

enable_testing()
add_test(NAME 00_ZeroFoundationInvariants COMMAND test_zero_foundation)
add_test(NAME 01_DynamicsAndResonance COMMAND test_dynamics_resonance)
add_test(NAME 02_AdaptationAndEmergence COMMAND test_adaptation_emergence)
add_test(NAME 03_DecentralizedEquilibrium COMMAND test_decentralized_equilibrium)
add_test(NAME 04_SpacetimeAndCausality COMMAND test_spacetime_causality)
add_test(NAME 05_MatterAndQuantization COMMAND test_matter_quantization)
add_test(NAME 06_ObserverAndCognition COMMAND test_observer_cognition)
