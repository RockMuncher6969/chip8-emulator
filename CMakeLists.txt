cmake_minimum_required(VERSION 3.10)
project(chip8-emulator)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_FLAGS -Wall)

add_executable(${CMAKE_PROJECT_NAME} ${CMAKE_SOURCE_DIR}/src/main.c)
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/lib/SDL3/libSDL3.so)
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/include)