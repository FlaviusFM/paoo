cmake_minimum_required(VERSION 3.2)
project(FileManager)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(inc)

set(SOURCES
    src/Document.cpp
    src/FileHandleRAII.cpp
    src/main.cpp
    inc/Document.hpp
    inc/FileHandleRAII.hpp
)

add_executable(${PROJECT_NAME} ${SOURCES})