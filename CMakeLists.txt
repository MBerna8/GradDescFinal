cmake_minimum_required(VERSION 3.10)
project(GradDescFinal)

set(CMAKE_CXX_STANDARD 17)

add_executable(gradient_descent
    src/main.cpp
    src/function.cpp
    src/optimizer.cpp
    src/input.cpp
    src/viewer.cpp
)

find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 CONFIG REQUIRED)

target_link_libraries(viewer PRIVATE glfw OpenGL::GL)
target_include_directories(gradient_descent PRIVATE include extern/include)