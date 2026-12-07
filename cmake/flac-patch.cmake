cmake_minimum_required(VERSION 3.18)

# Script zum Patchen von FLAC CMakeLists.txt
# Wird nach dem FetchContent Download aufgerufen

file(READ "${SOURCE_DIR}/CMakeLists.txt" content)
string(REPLACE "if(INSTALL_MANPAGES)" "if(FALSE AND INSTALL_MANPAGES)" content "${content}")
file(WRITE "${SOURCE_DIR}/CMakeLists.txt" "${content}")

message(STATUS "✓ FLAC CMakeLists.txt patched: INSTALL_MANPAGES disabled")
