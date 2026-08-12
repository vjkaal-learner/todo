# 1. Set the minimum version of CMake required to build this project
cmake_minimum_required(VERSION 4.3.0)

# 2. Define the project name and explicitly set the language to C++
project(MyCProject LANGUAGES CXX)

# 3. Inform CMake to strictly use the modern C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 4. Define the executable target and map it to your source file
add_executable(my_program src/main.cpp)
add_subdirectory(src)
target_link_libraries(my_program PRIVATE task_library)
target_compile_features(my_program PUBLIC cxx_std_20)