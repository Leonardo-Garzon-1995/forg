cmake_minimum_required(VERSION 3.16)

project(forg)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(forg
    src/main.cpp
    src/organizer.cpp
)

install(TARGETS forg
    DESTINATION bin
)