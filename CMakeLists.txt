cmake_minimum_required(VERSION 3.16)
project(MyceliaAnticheat LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# ---------------------------------------------------------------------------
# libdl GLOBAL deaktivieren (auch für CMake-Module)
# ---------------------------------------------------------------------------
set(CMAKE_DL_LIBS "" CACHE STRING "Disable libdl on this platform" FORCE)

# ---------------------------------------------------------------------------
# OpenCL Vendor Setup
# ---------------------------------------------------------------------------
set(CL_VENDOR_ROOT "${CMAKE_SOURCE_DIR}/CL")
set(BUNDLED_OPENCL_INCLUDE_DIR "${CL_VENDOR_ROOT}")
set(BUNDLED_OPENCL_IMPORT_LIB "${CL_VENDOR_ROOT}/libOpenCL.dll.a")
set(BUNDLED_OPENCL_RUNTIME    "${CL_VENDOR_ROOT}/OpenCL.dll")

# Deine Khronos-Header liegen unter CL/CL/cl.h
if(NOT EXISTS "${BUNDLED_OPENCL_INCLUDE_DIR}/CL/cl.h")
    message(FATAL_ERROR "Bundled OpenCL headers not found in ${BUNDLED_OPENCL_INCLUDE_DIR}/CL")
endif()

if(NOT EXISTS "${BUNDLED_OPENCL_IMPORT_LIB}")
    message(FATAL_ERROR "Bundled OpenCL import library not found at ${BUNDLED_OPENCL_IMPORT_LIB}")
endif()

add_library(OpenCL::OpenCL SHARED IMPORTED)
set_target_properties(OpenCL::OpenCL PROPERTIES
    IMPORTED_IMPLIB               "${BUNDLED_OPENCL_IMPORT_LIB}"
    IMPORTED_LOCATION             "${BUNDLED_OPENCL_RUNTIME}"
    INTERFACE_INCLUDE_DIRECTORIES "${BUNDLED_OPENCL_INCLUDE_DIR}"
)

# ---------------------------------------------------------------------------
# Executable
# ---------------------------------------------------------------------------
add_executable(mycelia_anticheat
    src/main.cpp
    src/game/gpu_buffer.cpp
    src/game/game_world.cpp
    src/cheat/buffer_patcher.cpp
    src/mycelia/adapter.cpp
    src/mycelia/feature_builder.cpp
    src/mycelia/gpu_bridge.cpp
    src/mycelia/similarity.cpp
    src/telemetry/logger.cpp
    cc_OpenCL.c
    CipherCore_NoiseCtrl.c
)

target_include_directories(mycelia_anticheat
    PRIVATE
        include
        src
        "${CMAKE_SOURCE_DIR}"
)

target_compile_options(mycelia_anticheat
    PRIVATE
        -Wall -Wextra -pedantic
        -O3 -march=native -ffast-math -funroll-loops -fstrict-aliasing
)

target_compile_definitions(mycelia_anticheat
    PRIVATE
        CL_TARGET_OPENCL_VERSION=120
        CL_FAST_OPTS
)

# Normales Linken gegen unsere importierte OpenCL-Implib
target_link_libraries(mycelia_anticheat
    PRIVATE
        OpenCL::OpenCL
)

# ---------------------------------------------------------------------------
# Letzte Verteidigungslinie:
# Explizit NUR noch gegen OpenCL::OpenCL linken – alle impliziten libs (inkl. dl) abschneiden
# ---------------------------------------------------------------------------
set_target_properties(mycelia_anticheat PROPERTIES
    LINK_LIBRARIES "OpenCL::OpenCL"
)
