cmake_minimum_required(VERSION 3.10)

set(PROJECT_NAME tetris)
project(${PROJECT_NAME})

add_executable(
    ${PROJECT_NAME} src/main.cpp
    src/tetris.h
    src/tetris.cpp
    src/utils.h
    src/utils.cpp
)
