cmake_minimum_required(VERSION 3.28)
project(triangle LANGUAGES CXX)

set(SFML_STATIC_LIBRARIES ON)                      # you built .a files
find_package(SFML 3 REQUIRED COMPONENTS Graphics)  # find the installed SFML

add_executable(triangle main.cpp geometry.cpp)                  # make a program from main.cpp
target_compile_features(triangle PRIVATE cxx_std_17)
target_link_libraries(triangle PRIVATE SFML::Graphics)  # link SFML into it