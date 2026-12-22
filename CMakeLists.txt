cmake_minimum_required(VERSION 4.3)
project(grafos)

set(CMAKE_CXX_STANDARD 20)

add_executable(grafos main.cpp
        grafo.cpp
        grafo.h
)
