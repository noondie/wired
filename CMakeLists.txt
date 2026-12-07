cmake_minimum_required(VERSION 3.18)

project(Wired 
    VERSION 0.6.1
    LANGUAGES CXX C
    DESCRIPTION "Audio creation software"
)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

message(STATUS "Wired CMake Build Configuration")
message(STATUS "================================")

# Options
option(ENABLE_PLUGINS "Enable Wired plugins" ON)
option(ENABLE_CODECS "Enable Wired codecs" OFF)
option(ENABLE_PORTMIDI_BUILTIN "Enable portmidi built-in" ON)
option(ENABLE_DEBUG "Enable debug symbols" OFF)
option(ENABLE_OPTIMIZE "Enable compilation optimizations" ON)

# Set build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Debug flags
if(ENABLE_DEBUG)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -Wall")
else()
    if(ENABLE_OPTIMIZE)
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Os")
    endif()
endif()

# Installation prefix
if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX "/usr/local" CACHE PATH "Installation prefix" FORCE)
endif()

find_package(Threads REQUIRED)

# libsndfile
find_library(SNDFILE_LIBRARY sndfile PATHS /opt/homebrew/lib /usr/local/lib)
find_path(SNDFILE_INCLUDE_DIR sndfile.h PATHS /opt/homebrew/include /usr/local/include)
if(SNDFILE_LIBRARY AND SNDFILE_INCLUDE_DIR)
    message(STATUS "✓ libsndfile found")
    set(SNDFILE_LIBRARIES ${SNDFILE_LIBRARY})
    include_directories(${SNDFILE_INCLUDE_DIR})
else()
    message(FATAL_ERROR "libsndfile required. Install: brew install libsndfile")
endif()

# libsamplerate
find_library(SAMPLERATE_LIBRARY samplerate PATHS /opt/homebrew/lib /usr/local/lib)
find_path(SAMPLERATE_INCLUDE_DIR samplerate.h PATHS /opt/homebrew/include /usr/local/include)
if(SAMPLERATE_LIBRARY AND SAMPLERATE_INCLUDE_DIR)
    message(STATUS "✓ libsamplerate found")
    set(SAMPLERATE_LIBRARIES ${SAMPLERATE_LIBRARY})
    include_directories(${SAMPLERATE_INCLUDE_DIR})
else()
    message(FATAL_ERROR "libsamplerate required")
endif()

# portaudio
find_library(PORTAUDIO_LIBRARY portaudio PATHS /opt/homebrew/lib /usr/local/lib)
find_path(PORTAUDIO_INCLUDE_DIR portaudio.h PATHS /opt/homebrew/include /usr/local/include)
if(PORTAUDIO_LIBRARY AND PORTAUDIO_INCLUDE_DIR)
    message(STATUS "✓ portaudio found")
    set(PORTAUDIO_LIBRARIES ${PORTAUDIO_LIBRARY})
    include_directories(${PORTAUDIO_INCLUDE_DIR})
else()
    message(FATAL_ERROR "portaudio required")
endif()

# libxml2 (optional)
find_library(XML2_LIBRARY xml2 PATHS /opt/homebrew/lib /usr/local/lib)
find_path(XML2_INCLUDE_DIR libxml/parser.h PATHS /opt/homebrew/include /usr/local/include)
if(XML2_LIBRARY AND XML2_INCLUDE_DIR)
    message(STATUS "✓ libxml2 found")
    set(XML2_LIBRARIES ${XML2_LIBRARY})
    include_directories(${XML2_INCLUDE_DIR})
else()
    message(STATUS "⚠ libxml2 not found")
    set(XML2_LIBRARIES "")
endif()

# soundtouch (optional, for LoopSampler plugin)
find_library(SOUNDTOUCH_LIBRARY SoundTouch PATHS /opt/homebrew/lib /usr/local/lib)
find_path(SOUNDTOUCH_INCLUDE_DIR soundtouch/SoundTouch.h PATHS /opt/homebrew/include /usr/local/include)
if(SOUNDTOUCH_LIBRARY AND SOUNDTOUCH_INCLUDE_DIR)
    message(STATUS "✓ soundtouch found")
    set(SOUNDTOUCH_LIBRARIES ${SOUNDTOUCH_LIBRARY})
    include_directories(${SOUNDTOUCH_INCLUDE_DIR})
else()
    message(STATUS "⚠ soundtouch not found (LoopSampler plugin will be disabled)")
    set(SOUNDTOUCH_LIBRARIES "")
    set(SOUNDTOUCH_INCLUDE_DIR "")
endif()

# portmidi (for MIDI support)
if(ENABLE_PORTMIDI_BUILTIN)
    find_library(PORTMIDI_LIBRARY portmidi PATHS /opt/homebrew/lib /usr/local/lib)
    find_path(PORTMIDI_INCLUDE_DIR portmidi.h PATHS /opt/homebrew/include /usr/local/include)
    if(PORTMIDI_LIBRARY AND PORTMIDI_INCLUDE_DIR)
        message(STATUS "✓ portmidi found")
        set(PORTMIDI_LIBRARIES ${PORTMIDI_LIBRARY})
        include_directories(${PORTMIDI_INCLUDE_DIR})
    else()
        message(FATAL_ERROR "portmidi required. Install: brew install portmidi")
    endif()
endif()

# wxWidgets - Direct linking approach with necessary defines
set(wxWidgets_ROOT /Users/conrad/toncat/libs/wxwidgets/macos)
set(wxWidgets_LIB ${wxWidgets_ROOT}/lib)
set(wxWidgets_INCLUDE ${wxWidgets_ROOT}/include/wx-3.3)
set(wxWidgets_SETUP ${wxWidgets_ROOT}/lib/wx/include/osx_cocoa-unicode-3.3)

if(NOT EXISTS ${wxWidgets_LIB}/libwx_osx_cocoau_core-3.3.dylib)
    message(FATAL_ERROR "wxWidgets not found at ${wxWidgets_ROOT}")
endif()

message(STATUS "✓ wxWidgets found at ${wxWidgets_ROOT}")

# wxWidgets Compiler Defines (required by wxWidgets headers)
add_definitions(-D__WXOSX__)
add_definitions(-D__WXOSX_COCOA__)
add_definitions(-DwxUSE_UNICODE)
add_definitions(-DHAVE_X11)
add_definitions(-DWXUSINGDLL)

# Add wxWidgets includes (order matters!)
include_directories(${wxWidgets_SETUP})
include_directories(${wxWidgets_INCLUDE})

# Link wxWidgets libraries
link_directories(${wxWidgets_LIB})
set(wxWidgets_LIBRARIES
    wx_osx_cocoau_core-3.3
    wx_baseu-3.3
)

message(STATUS "  wxWidgets libraries: ${wxWidgets_LIBRARIES}")

# Configure config.h
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/src/include/config.h.in"
    "${CMAKE_CURRENT_BINARY_DIR}/src/include/config.h"
)
include_directories("${CMAKE_CURRENT_BINARY_DIR}/src/include")

# Optional features
if(ENABLE_PLUGINS)
    add_definitions(-DHAVE_PLUGINS=1)
    message(STATUS "✓ Plugins enabled")
endif()

if(ENABLE_CODECS)
    add_definitions(-DHAVE_CODECS=1)
    message(STATUS "✓ Codecs enabled")
endif()

if(ENABLE_PORTMIDI_BUILTIN)
    add_definitions(-DHAVE_PORTMIDI_BUILTIN=1)
    message(STATUS "✓ PortMIDI built-in enabled")
endif()

message(STATUS "")
message(STATUS "Build configuration complete!")
message(STATUS "")

# Add source directory
add_subdirectory(src)
