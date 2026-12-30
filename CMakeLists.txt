cmake_minimum_required(VERSION 3.20)

project(cpu-sim
    VERSION 0.1.0
    DESCRIPTION "CPU scheduling simulator"
    LANGUAGES CXX
)

set(CMAKE_AUTOMOC ON)
find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_library(cpusim
    src/PriorityQueue.cpp
    src/input_source.cpp
    src/simulator.cpp
    src/task.cpp
)

add_executable(cpu-sim-gui
    gui/main.cpp
    gui/MainWindow.cpp
    gui/MainWindow.hpp
    gui/BackendAdapter.cpp
    gui/BackendAdapter.hpp
)

target_link_libraries(cpu-sim-gui PRIVATE Qt6::Widgets)
target_compile_features(cpu-sim-gui PRIVATE cxx_std_20)
add_dependencies(cpu-sim-gui cpu-sim)

target_include_directories(cpusim
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_compile_features(cpusim PUBLIC cxx_std_20)

set_target_properties(cpusim PROPERTIES
    CXX_EXTENSIONS OFF
)

add_executable(cpu-sim
    src/main.cpp
    src/run.cpp
)

target_link_libraries(cpu-sim PRIVATE cpusim)

set_target_properties(cpu-sim PROPERTIES
    CXX_EXTENSIONS OFF
)

if(MSVC)
    target_compile_options(cpusim PRIVATE /W4 /utf-8)
    target_compile_options(cpu-sim PRIVATE /W4 /utf-8)
else()
    target_compile_options(cpusim PRIVATE -Wall -Wextra -Wpedantic -finput-charset=UTF-8 -fexec-charset=UTF-8)
    target_compile_options(cpu-sim PRIVATE -Wall -Wextra -Wpedantic -finput-charset=UTF-8 -fexec-charset=UTF-8)
endif()

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()