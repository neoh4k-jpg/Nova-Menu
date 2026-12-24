cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(NovaMenu VERSION 1.0.0)

add_library(${PROJECT_NAME} SHARED
    src/Button.cpp
    src/Login.cpp
    src/Menu.cpp
    src/Noclip.cpp
    src/Player.cpp
    src/Global.cpp
    src/Labels.cpp
)

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Falta la variable GEODE_SDK")
endif()

add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)
setup_geode_mod(${PROJECT_NAME})
