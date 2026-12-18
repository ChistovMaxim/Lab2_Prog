cmake_minimum_required(VERSION 3.16)
project(lab2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab2
    src/main.cpp
    src/Menu.cpp
    src/Examples.cpp
    src/Validation.cpp
    src/SVGElement.cpp
    src/Shapes.cpp
    src/Group.cpp
    src/Gradient.cpp
    src/SVGDocument.cpp
    src/SVGDocumentBuilder.cpp
    src/Chessboard.cpp
)

target_include_directories(lab2 PRIVATE include)

if(MSVC)
    target_compile_options(lab2 PRIVATE /W4 /utf-8)
else()
    target_compile_options(lab2 PRIVATE -Wall -Wextra -pedantic)
endif()

