cmake_minimum_required(VERSION 3.21)

project(ToDoList VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(${PROJECT_NAME}
    src/main.cpp
)


# include(FetchContent)
#
# FetchContent_Declare(
#       header
#       GIT_REPOSITORY https://github.com
#       GIT_TAG x.y.z
# )
#
#FetchContent_MakeAvailable()
#
#target_link_libraries(${PROJECT_NAME} PRIVATE header::header)