cmake_minimum_required(VERSION 3.10)
project(resonance VERSION 0.1.0)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(PkgConfig)

# Try pkg-config first, but don't require it
pkg_check_modules(FFTW3 fftw3f)
pkg_check_modules(SAMPLERATE samplerate)

# Manual find for liquid-dsp
find_path(LIQUID_INCLUDE_DIRS 
    NAMES liquid.h
    PATHS /usr/local/include /usr/include /usr/local/include/liquid
    PATH_SUFFIXES liquid
)

find_library(LIQUID_LIBRARIES
    NAMES liquid libliquid
    PATHS /usr/local/lib /usr/lib
)

# Add compile options
add_compile_options(-Wall -Wextra -O3 -march=native)
add_compile_definitions(_GNU_SOURCE)
add_compile_definitions(RESONANCE_VERSION="${resonance_VERSION}")

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/src)
include_directories(${CMAKE_SOURCE_DIR}/include)

if(FFTW3_FOUND)
    include_directories(${FFTW3_INCLUDE_DIRS})
    add_compile_definitions(HAS_FFTW3)
endif()

if(SAMPLERATE_FOUND)
    include_directories(${SAMPLERATE_INCLUDE_DIRS})
    add_compile_definitions(HAS_SAMPLERATE)
endif()

if(LIQUID_INCLUDE_DIRS AND LIQUID_LIBRARIES)
    include_directories(${LIQUID_INCLUDE_DIRS})
    add_compile_definitions(HAS_LIQUID_DSP)
    message(STATUS "Found liquid-dsp: ${LIQUID_LIBRARIES}")
else()
    message(STATUS "liquid-dsp not found - building without it")
endif()

# Source files
set(SOURCES
    src/main.c
    src/commands/convert.c
    src/commands/demod_fm.c
    src/commands/demod_am.c
    src/commands/agc.c
    src/commands/filter.c
    src/commands/fft.c
    src/commands/doa_music.c
)

add_executable(resonance ${SOURCES})

# Link libraries
set(LINK_LIBS m pthread rt)

if(FFTW3_FOUND)
    list(APPEND LINK_LIBS ${FFTW3_LIBRARIES})
endif()

if(SAMPLERATE_FOUND)
    list(APPEND LINK_LIBS ${SAMPLERATE_LIBRARIES})
endif()

if(LIQUID_LIBRARIES)
    list(APPEND LINK_LIBS ${LIQUID_LIBRARIES})
endif()

target_link_libraries(resonance ${LINK_LIBS})

install(TARGETS resonance DESTINATION bin)

message(STATUS "=== Resonance Build Configuration ===")
message(STATUS "Version: ${resonance_VERSION}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "FFTW3: ${FFTW3_FOUND}")
message(STATUS "Samplerate: ${SAMPLERATE_FOUND}")
message(STATUS "liquid-dsp: ${LIQUID_FOUND}")
message(STATUS "=====================================")
