cmake_minimum_required(VERSION 3.16)
project(ffta2_play CXX C)

set(CMAKE_CXX_STANDARD 20)
set(MELONDS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../extern/melonDS" CACHE PATH "melonDS source")

set(BUILD_QT_SDL OFF CACHE BOOL "" FORCE)
set(ENABLE_OGLRENDERER OFF CACHE BOOL "" FORCE)
set(ENABLE_GDBSTUB OFF CACHE BOOL "" FORCE)
set(ENABLE_JIT OFF CACHE BOOL "" FORCE)
add_subdirectory(${MELONDS_DIR} melonds EXCLUDE_FROM_ALL)

find_package(ZLIB REQUIRED)
add_executable(ffta2-play main.cpp platform.cpp)
target_link_libraries(ffta2-play PRIVATE core ZLIB::ZLIB)
