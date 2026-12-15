cmake_minimum_required(VERSION 3.20)

project(Logger)

set(CMAKE_CXX_STANDARD 20)

if(WIN32)
    add_definitions(-DLOGGER_EXPORTS)
endif()

add_library(Logger SHARED Logger.cpp Logger.hpp)

set_target_properties(Logger PROPERTIES
    PREFIX ""
    OUTPUT_NAME "Logger"
)