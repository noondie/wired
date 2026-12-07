# src/CMakeLists.txt - Main source directory CMakeLists
# Monolithic build: alle Source-Dateien zusammen kompilieren

# BugTrace
add_library(bugtrace OBJECT BugTrace.cpp)

# Sammle Quellcode-Dateien aus allen Verzeichnissen
file(GLOB_RECURSE WIRED_SOURCES
    "audio/*.cpp"
    "codec/*.cpp"
    "conf/*.cpp"
    "debug.h"
    "editmidi/*.cpp"
    "engine/*.cpp"
    "fileloader/*.cpp"
    "gui/*.cpp"
    "include/*.h"
    "libs/WiredWidgets/src/*.cpp"
    "libs/WiredAkai/src/*.cpp"
    "midi/*.cpp"
    "mixer/*.cpp"
    "redist/*.cpp"
    "samplerate/*.cpp"
    "save/*.cpp"
    "sequencer/*.cpp"
    "undo/*.cpp"
    "xml/*.cpp"
)

# Entferne Codec-Implementierungen (ursprünglich als separate .dylib/.so Dateien)
# Behalte nur WiredCodec.cpp (die Infrastruktur zum dynamischen Laden)
list(FILTER WIRED_SOURCES EXCLUDE REGEX "codec/wiredcodec/")
message(STATUS "⚠ Individual codecs disabled (originally separate .dylib files, need modular build)")

# Plugin-Infrastruktur hinzufügen (benötigt von der Hauptanwendung)
# aber einzelne Plugins werden NICHT kompiliert (ursprünglich als separate .dylib/.so Dateien)
list(APPEND WIRED_SOURCES
    "plugins/PluginLoader.cpp"
    "plugins/HostCallback.cpp"
    "redist/Plugin.cpp"
)

message(STATUS "⚠ Individual plugins disabled (originally separate .dylib files, need modular build)")

# Entferne HelpCtrl/HelpPanel (benötigt wxHTML, nicht auf macOS verfügbar)
if(APPLE)
    list(FILTER WIRED_SOURCES EXCLUDE REGEX "HelpCtrl|HelpPanel")
    message(STATUS "⚠ HelpCtrl/HelpPanel disabled (wxHTML not available on macOS)")
endif()

# WiredVideo ist nur auf Systemen mit wxMedia verfügbar (Linux/Windows)
if(NOT APPLE)
    file(GLOB_RECURSE WIREDVIDEO_SOURCES "wiredvideo/*.cpp")
    list(APPEND WIRED_SOURCES ${WIREDVIDEO_SOURCES})
    message(STATUS "✓ WiredVideo enabled")
else()
    message(STATUS "⚠ WiredVideo disabled (wxMedia not available on macOS)")
endif()

# DSSI ist nur auf Linux verfügbar
if(UNIX AND NOT APPLE)
    file(GLOB_RECURSE DSSI_SOURCES "dssi/*.cpp")
    list(APPEND WIRED_SOURCES ${DSSI_SOURCES})
    message(STATUS "✓ DSSI (Linux DSSI plugin support) enabled")
else()
    message(STATUS "⚠ DSSI disabled (Linux only)")
endif()

# Haupt-Executable mit allen Quellen
add_executable(wired
    $<TARGET_OBJECTS:bugtrace>
    ${WIRED_SOURCES}
)

# Include-Verzeichnisse für alle Module
target_include_directories(wired PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/audio"
    "${CMAKE_CURRENT_SOURCE_DIR}/codec"
    "${CMAKE_CURRENT_SOURCE_DIR}/conf"
    "${CMAKE_CURRENT_SOURCE_DIR}/data"
    "${CMAKE_CURRENT_SOURCE_DIR}/editmidi"
    "${CMAKE_CURRENT_SOURCE_DIR}/engine"
    "${CMAKE_CURRENT_SOURCE_DIR}/fileloader"
    "${CMAKE_CURRENT_SOURCE_DIR}/gui"
    "${CMAKE_CURRENT_SOURCE_DIR}/midi"
    "${CMAKE_CURRENT_SOURCE_DIR}/midi/portmidi/pm_common"
    "${CMAKE_CURRENT_SOURCE_DIR}/midi/portmidi/porttime"
    "${CMAKE_CURRENT_SOURCE_DIR}/mixer"
    "${CMAKE_CURRENT_SOURCE_DIR}/plugins"
    "${CMAKE_CURRENT_SOURCE_DIR}/redist"
    "${CMAKE_CURRENT_SOURCE_DIR}/samplerate"
    "${CMAKE_CURRENT_SOURCE_DIR}/save"
    "${CMAKE_CURRENT_SOURCE_DIR}/sequencer"
    "${CMAKE_CURRENT_SOURCE_DIR}/undo"
    "${CMAKE_CURRENT_SOURCE_DIR}/wiredvideo"
    "${CMAKE_CURRENT_SOURCE_DIR}/xml"
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/WiredWidgets/src"
    "${CMAKE_CURRENT_SOURCE_DIR}/libs/WiredAkai/include"
)

# DSSI Include-Verzeichnis nur auf Linux
if(UNIX AND NOT APPLE)
    target_include_directories(wired PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/dssi")
endif()

# Link alle externen Libraries
target_link_libraries(wired PRIVATE
    Threads::Threads
    ${wxWidgets_LIBRARIES}
    ${XML2_LIBRARIES}
    ${PORTAUDIO_LIBRARIES}
    ${SNDFILE_LIBRARIES}
    ${SAMPLERATE_LIBRARIES}
)

if(SOUNDTOUCH_LIBRARIES)
    target_link_libraries(wired PRIVATE ${SOUNDTOUCH_LIBRARIES})
    message(STATUS "  Linked soundtouch: ${SOUNDTOUCH_LIBRARIES}")
else()
    message(STATUS "⚠ soundtouch not linked - LoopSampler plugin may not work")
endif()

if(ENABLE_PORTMIDI_BUILTIN)
    target_link_libraries(wired PRIVATE ${PORTMIDI_LIBRARIES})
endif()

if(ENABLE_PLUGINS)
    target_link_libraries(wired PRIVATE ${SOUNDTOUCH_LIBRARIES})
endif()

if(ENABLE_CODECS)
    target_link_libraries(wired PRIVATE ${FLAC++_LIBRARIES} ${VORBIS_LIBRARIES})
endif()

# Installation
install(TARGETS wired
    RUNTIME DESTINATION "${CMAKE_INSTALL_PREFIX}/bin"
)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/data")
    install(DIRECTORY data/
        DESTINATION "${DATA_DIR}/wired"
        OPTIONAL
    )
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/conf")
    install(DIRECTORY conf/
        DESTINATION "${SYSCONF_DIR}"
        OPTIONAL
    )
endif()
