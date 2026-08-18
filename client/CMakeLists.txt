cmake_minimum_required(VERSION 3.21)
project(ColibriClient LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(HEADERS
  src/include/DeviceClient.h
  src/include/Telemetry/TelemetryGenerator.h
  src/include/Telemetry/TelemetrySender.h
  src/include/Telemetry/ITelemetry.h
  src/include/Telemetry/NetworkMetrics.h
  src/include/Telemetry/DeviceStatus.h
  src/include/Telemetry/Log.h
)

set(SOURCES
  src/main.cpp
  src/DeviceClient.cpp
  src/Telemetry/TelemetryGenerator.cpp
  src/Telemetry/TelemetrySender.cpp
  src/Telemetry/NetworkMetrics.cpp
  src/Telemetry/DeviceStatus.cpp
  src/Telemetry/Log.cpp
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
  find_program(WINDEPLOYQT_EXECUTABLE NAMES windeployqt6 windeployqt HINTS "${Qt6_DIR}/../../../bin")
  if (WINDEPLOYQT_EXECUTABLE)
    if (CMAKE_BUILD_TYPE STREQUAL "Debug")
      set(_COLIBRI_WINDEPLOY_MODE --debug)
    else()
      set(_COLIBRI_WINDEPLOY_MODE --release)
    endif()
    add_custom_command(TARGET colibri-client POST_BUILD
      COMMAND "${WINDEPLOYQT_EXECUTABLE}"
        ${_COLIBRI_WINDEPLOY_MODE}
        "$<TARGET_FILE:colibri-client>"
      COMMENT "Running windeployqt for colibri-client")
  endif()
endif()