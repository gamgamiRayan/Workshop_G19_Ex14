cmake_minimum_required(VERSION 3.15)
project(WorkshopUploader VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(src) # make sure json.hpp is found

add_executable(workshop_uploader
    src/main.cpp
)

if (MSVC)
    target_compile_options(workshop_uploader PRIVATE /W4 /permissive-)
else()
    target_compile_options(workshop_uploader PRIVATE -Wall -Wextra -pedantic)
endif()
