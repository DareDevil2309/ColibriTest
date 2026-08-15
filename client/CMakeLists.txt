cmake_minimum_required(VERSION 3.21)
project(ColibriClient LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(HEADERS
  src/include/DeviceClient.h)

set(SOURCES
  src/main.cpp
  src/DeviceClient.cpp
)

if(MSVC)
    add_compile_definitions(_SILENCE_STDEXT_ARR_ITERS_DEPRECATION_WARNING)
    add_compile_options(
        "/FI${CMAKE_SOURCE_DIR}/cmake/msvc_qt652_compat.h"
    )
endif()

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

add_executable(colibri-client ${SOURCES} ${HEADERS})
target_include_directories(colibri-client PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/include)

target_link_libraries(colibri-client PRIVATE
  colibri-shared
  Qt6::Core
  Qt6::Network)

if (WIN32)
  find_program(WINDEPLOYQT_EXECUTABLE windeployqt6 HINTS ${Qt6_DIR}/../../../bin)
  add_custom_command(TARGET colibri-client POST_BUILD
    COMMAND "${WINDEPLOYQT_EXECUTABLE}"
      $<$<CONFIG:Debug>:--debug>
      $<$<CONFIG:Release>:--release>
      "$<TARGET_FILE:colibri-client>"
    COMMENT "Running windeployqt for colibri-client")
endif()