# src/libs/CMakeLists.txt - External libraries

# WiredWidgets library
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/WiredWidgets")
    add_subdirectory(WiredWidgets)
endif()

# WiredAkai library
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/WiredAkai")
    add_subdirectory(WiredAkai)
endif()
