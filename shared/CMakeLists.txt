cmake_minimum_required(VERSION 3.21)
add_library(colibri-shared STATIC Protocol.h Protocol.cpp)
target_include_directories(colibri-shared PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(colibri-shared PUBLIC Qt6::Core)
