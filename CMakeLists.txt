cmake_minimum_required(VERSION 3.20)

project(cpu-sim
    VERSION 0.1.0
    DESCRIPTION "CPU scheduling simulator"
    LANGUAGES CXX
)

add_executable(cpu-sim
    src/main.cpp
    src/priority_queue.cpp
    src/input_source.cpp
    src/simulator.cpp
    src/run.cpp
)

target_include_directories(cpu-sim
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_compile_features(cpu-sim PRIVATE cxx_std_20)

set_target_properties(cpu-sim PROPERTIES
    CXX_EXTENSIONS OFF
)

if(MSVC)
    target_compile_options(cpu-sim PRIVATE /W4)
else()
    target_compile_options(cpu-sim PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()