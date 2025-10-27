cmake_minimum_required(VERSION 3.10)
project(NavigationProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Подключаем поддиректории
add_subdirectory(instructions)
add_subdirectory(instructions-c)

# Установка библиотек
install(TARGETS instructions instructions_c
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

install(DIRECTORY instructions/include/ DESTINATION include)
install(DIRECTORY instructions-c/include/ DESTINATION include)