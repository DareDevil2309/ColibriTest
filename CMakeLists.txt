cmake_minimum_required(VERSION 3.21)
project(ColibriTest LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_definitions(_SILENCE_STDEXT_ARR_ITERS_DEPRECATION_WARNING)
    add_compile_options(
        "/FI${CMAKE_SOURCE_DIR}/cmake/msvc_qt652_compat.h"
    )
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network)
add_subdirectory(shared)
add_subdirectory(server)
add_subdirectory(client)
