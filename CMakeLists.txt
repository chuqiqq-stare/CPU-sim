cmake_minimum_required(VERSION 3.20)

project(cpu-sim
    VERSION 0.1.0
    DESCRIPTION "CPU scheduling simulator"
    LANGUAGES CXX
)

option(CPU_SIM_BUILD_GUI "Build the Qt Widgets frontend" ON)

if(CPU_SIM_BUILD_GUI)
    set(CMAKE_AUTOMOC ON)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
endif()


add_library(cpusim
    src/PriorityQueue.cpp
    src/input_source.cpp
    src/simulator.cpp
    src/task.cpp
)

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

if(CPU_SIM_BUILD_GUI)
    add_executable(cpu-sim-gui
        gui/main.cpp
        gui/MainWindow.cpp
        gui/MainWindow.hpp
        gui/BackendAdapter.cpp
        gui/BackendAdapter.hpp
    )

    target_link_libraries(cpu-sim-gui PRIVATE Qt6::Widgets)
    target_compile_features(cpu-sim-gui PRIVATE cxx_std_20)
    set_target_properties(cpu-sim-gui PROPERTIES
        CXX_EXTENSIONS OFF
        WIN32_EXECUTABLE ON
    )

    if(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        find_program(QT_WINDEPLOYQT_EXECUTABLE windeployqt
            HINTS "${CMAKE_PREFIX_PATH}/bin")
        if(QT_WINDEPLOYQT_EXECUTABLE)
            add_custom_command(TARGET cpu-sim-gui POST_BUILD
                COMMAND "${QT_WINDEPLOYQT_EXECUTABLE}"
                    --no-translations
                    --no-system-d3d-compiler
                    "$<TARGET_FILE:cpu-sim-gui>"
                COMMENT "Deploying Qt runtime and platform plugin beside cpu-sim-gui"
                VERBATIM
            )
        endif()

        get_filename_component(MINGW_BIN_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
        foreach(runtime_dll IN ITEMS
                libstdc++-6.dll
                libgcc_s_seh-1.dll
                libwinpthread-1.dll)
            if(EXISTS "${MINGW_BIN_DIR}/${runtime_dll}")
                add_custom_command(TARGET cpu-sim-gui POST_BUILD
                    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                        "${MINGW_BIN_DIR}/${runtime_dll}"
                        "$<TARGET_FILE_DIR:cpu-sim-gui>/${runtime_dll}"
                    VERBATIM
                )
            endif()
        endforeach()

        add_custom_command(TARGET cpu-sim POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "$<TARGET_FILE:cpu-sim>"
                "$<TARGET_FILE_DIR:cpu-sim-gui>/$<TARGET_FILE_NAME:cpu-sim>"
            VERBATIM
        )
    endif()
endif()

if(MSVC)
    target_compile_options(cpusim PRIVATE /W4 /utf-8)
    target_compile_options(cpu-sim PRIVATE /W4 /utf-8)
    if(CPU_SIM_BUILD_GUI)
        target_compile_options(cpu-sim-gui PRIVATE /W4 /utf-8)
    endif()
else()
    target_compile_options(cpusim PRIVATE -Wall -Wextra -Wpedantic -finput-charset=UTF-8 -fexec-charset=UTF-8)
    target_compile_options(cpu-sim PRIVATE -Wall -Wextra -Wpedantic -finput-charset=UTF-8 -fexec-charset=UTF-8)
    if(CPU_SIM_BUILD_GUI)
        target_compile_options(cpu-sim-gui PRIVATE -Wall -Wextra -Wpedantic -finput-charset=UTF-8 -fexec-charset=UTF-8)
    endif()
endif()

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)

    if(CPU_SIM_BUILD_GUI)
        add_test(
            NAME gui_backend_process_smoke
            COMMAND "${CMAKE_COMMAND}"
                "-DBACKEND_EXECUTABLE=$<TARGET_FILE:cpu-sim>"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/backend_process_smoke.cmake"
        )
        set_tests_properties(gui_backend_process_smoke PROPERTIES TIMEOUT 5)
    endif()
endif()