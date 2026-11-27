cmake_minimum_required(VERSION 3.21)
project(MyQmlLibCppConsumer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.8.3 REQUIRED COMPONENTS Core)
find_package(MyQmlLib 1.0 CONFIG REQUIRED)

add_executable(MyQmlLibCppConsumer main.cpp)
target_link_libraries(MyQmlLibCppConsumer
    PRIVATE
        MyQmlLib::MyQmlLib
        Qt6::Core
)
