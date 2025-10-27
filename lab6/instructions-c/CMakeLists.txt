add_library(instructions_c SHARED
    src/instructions_c.cpp
)

target_include_directories(instructions_c
    PUBLIC include
    PUBLIC ${CMAKE_SOURCE_DIR}/instructions/include
)

target_link_libraries(instructions_c instructions)

set_target_properties(instructions_c PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)