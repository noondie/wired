# src/libs/WiredWidgets/CMakeLists.txt

# Glob for source files
file(GLOB WIRED_WIDGETS_SOURCES "src/*.cpp")
file(GLOB WIRED_WIDGETS_HEADERS "src/*.h")

add_library(WiredWidgets STATIC
    ${WIRED_WIDGETS_SOURCES}
    ${WIRED_WIDGETS_HEADERS}
)

target_include_directories(WiredWidgets PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(WiredWidgets PUBLIC
    ${WX_LIBRARIES}
)

set_target_properties(WiredWidgets PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)
