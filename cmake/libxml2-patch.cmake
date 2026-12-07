cmake_minimum_required(VERSION 3.18)

# Script zum Patchen von libxml2 CMakeLists.txt
# Deaktiviert Python bindings und manpages

file(READ "${SOURCE_DIR}/CMakeLists.txt" content)

# Deaktiviere Python bindings
string(REPLACE "add_subdirectory(python)" "# add_subdirectory(python) - disabled for CMake build" content "${content}")
string(REPLACE "if(ENABLE_PYTHON)" "if(FALSE AND ENABLE_PYTHON)" content "${content}")

# Deaktiviere manpages
string(REPLACE "if(INSTALL_MANPAGES)" "if(FALSE AND INSTALL_MANPAGES)" content "${content}")

file(WRITE "${SOURCE_DIR}/CMakeLists.txt" "${content}")

message(STATUS "✓ libxml2 CMakeLists.txt patched: Python bindings and manpages disabled")
