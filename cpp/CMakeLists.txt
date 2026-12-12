cmake_minimum_required(VERSION 3.30)
project(cpp)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)

FetchContent_Declare(
        fmt
        GIT_REPOSITORY https://github.com/fmtlib/fmt.git
        GIT_TAG 11.1.4
)

FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.0
)

FetchContent_Declare(
        glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG 1.0.1
)

FetchContent_MakeAvailable(fmt SFML glm)

find_package(OpenGL REQUIRED)

add_executable(cpp main.cpp glad/src/glad.c
        ShaderProgram.cpp
        ShaderProgram.h
        Cube.cpp
        Cube.h
        Camera.cpp
        Camera.h
        enums/CameraMovement.h)

target_include_directories(cpp PRIVATE glad/include)

target_link_libraries(cpp PRIVATE fmt::fmt SFML::Window OpenGL::GL glm::glm)
