# src/libs/WiredAkai/CMakeLists.txt

file(GLOB WIRED_AKAI_SOURCES "src/*.cpp")
file(GLOB WIRED_AKAI_HEADERS "include/*.h")

add_library(WiredAkai STATIC
    ${WIRED_AKAI_SOURCES}
    ${WIRED_AKAI_HEADERS}
)

target_include_directories(WiredAkai PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

set_target_properties(WiredAkai PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)
