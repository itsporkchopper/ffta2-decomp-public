cmake_minimum_required(VERSION 3.18)
project(ffta2_play CXX C)

set(CMAKE_CXX_STANDARD 20)
set(MELONDS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../extern/melonDS" CACHE PATH "melonDS source")

set(BUILD_QT_SDL OFF CACHE BOOL "" FORCE)
set(ENABLE_OGLRENDERER OFF CACHE BOOL "" FORCE)
set(ENABLE_GDBSTUB OFF CACHE BOOL "" FORCE)
set(ENABLE_JIT OFF CACHE BOOL "" FORCE)
get_filename_component(MELONDS_DIR "${MELONDS_DIR}" REALPATH)
add_subdirectory(${MELONDS_DIR} melonds EXCLUDE_FROM_ALL)

# Observe the ARM9 interpreter without changing the melonDS checkout.
set(arm_source "${MELONDS_DIR}/src/ARM.cpp")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${arm_source}")
file(READ "${arm_source}" arm)
set(declarations "namespace melonDS\n{")
set(dispatch "    while (NDS.ARM9Timestamp < NDS.ARM9Target)\n    {")
foreach(anchor IN ITEMS declarations dispatch)
    string(FIND "${arm}" "${${anchor}}" position)
    if(position EQUAL -1)
        message(FATAL_ERROR "Cannot install ARM9 execution probes in this melonDS revision")
    endif()
endforeach()
string(REPLACE "${declarations}" [[
extern unsigned int Ffta2ProbeFirst, Ffta2ProbeLast;
void Ffta2ProbeArm9(const melonDS::ARM& cpu, unsigned int pc);

namespace melonDS
{]] arm "${arm}")
string(REPLACE "${dispatch}" [[
    while (NDS.ARM9Timestamp < NDS.ARM9Target)
    {
        const u32 pc = R[15] - ((CPSR & 0x20) ? 2 : 4);
        if (pc >= Ffta2ProbeFirst && pc < Ffta2ProbeLast)
            Ffta2ProbeArm9(*this, pc);
]] arm "${arm}")
set(arm_instrumented "${CMAKE_CURRENT_BINARY_DIR}/ARM_probes.cpp")
file(CONFIGURE OUTPUT "${arm_instrumented}" CONTENT "${arm}" @ONLY)
set_source_files_properties("${arm_source}" TARGET_DIRECTORY core PROPERTIES HEADER_FILE_ONLY TRUE)
set_source_files_properties("${arm_instrumented}" TARGET_DIRECTORY core PROPERTIES
    INCLUDE_DIRECTORIES "${MELONDS_DIR}/src")
target_sources(core PRIVATE "${arm_instrumented}")

find_package(ZLIB REQUIRED)
add_executable(ffta2-play main.cpp platform.cpp)
target_link_libraries(ffta2-play PRIVATE core ZLIB::ZLIB)
