cmake_minimum_required(VERSION 3.21)
project(ColibriServer LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SOURCES
  src/ConnectionListener.cpp
  src/ClientRegistry.cpp
  src/Server.cpp
  src/MainWindow.cpp
  src/main.cpp
  src/Client.cpp
  src/ClientListener.cpp
  src/ServerUiModel.cpp
  src/TelemetryListener.cpp
  src/ThresholdConfig.cpp
  src/ThresholdConfigDialog.cpp
  src/ThresholdChecker.cpp
)

set (UI
  src/include/mainwindow.ui
)

set(HEADERS
  src/include/ConnectionListener.h
  src/include/ClientRegistry.h
  src/include/Server.h
  src/include/MainWindow.h
  src/include/Client.h
  src/include/ClientListener.h
  src/include/ServerUiModel.h
  src/include/TelemetryListener.h
  src/include/ThresholdConfig.h
  src/include/ThresholdConfigDialog.h
  src/include/ThresholdChecker.h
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

add_executable(colibri-server ${SOURCES} ${HEADERS} ${UI}
  src/include/thresholdconfigdialog.ui)
target_include_directories(colibri-server PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/include)

set_property(TARGET colibri-server PROPERTY
  AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/src/include")

target_link_libraries(colibri-server PRIVATE
  colibri-shared
  Qt6::Core
  Qt6::Gui
  Qt6::Widgets
  Qt6::Network)

if (WIN32)
  find_program(WINDEPLOYQT_EXECUTABLE NAMES windeployqt6 windeployqt HINTS "${Qt6_DIR}/../../../bin")
  if (WINDEPLOYQT_EXECUTABLE)
    # MinGW: release exe + plugins often mis-tagged; try --release then --debug, never fail the link.
    add_custom_command(TARGET colibri-server POST_BUILD
      COMMAND cmd /c "\"${WINDEPLOYQT_EXECUTABLE}\" --release --compiler-runtime \"$<TARGET_FILE:colibri-server>\" || \"${WINDEPLOYQT_EXECUTABLE}\" --debug --compiler-runtime \"$<TARGET_FILE:colibri-server>\" || exit /b 0"
      COMMENT "Running windeployqt for colibri-server"
      VERBATIM)
  endif()
endif()