add_library(instructions STATIC
    src/instruction.cpp
    src/start.cpp
    src/finish.cpp
    src/turn.cpp
    src/ringroad.cpp
    src/forward.cpp
)

set_target_properties(instructions PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

target_include_directories(instructions PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)