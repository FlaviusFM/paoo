cmake_minimum_required(VERSION 3.2)
project(GeometryEngine)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(inc)

set(SOURCES
    src/Point2D.cpp
    src/Shape2D.cpp
    src/Rectangle.cpp
    src/Triangle.cpp
    src/SceneRenderer.cpp
    src/main.cpp
    inc/Point2D.hpp
    inc/IRenderable.hpp
    inc/Shape2D.hpp
    inc/Rectangle.hpp
    inc/Triangle.hpp
    inc/SceneRenderer.hpp
)

add_executable(${PROJECT_NAME} ${SOURCES})