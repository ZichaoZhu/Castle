set(CMAKE_CXX_STANDARD 14)

cmake_minimum_required(VERSION 3.10)

project(Castlegame)

add_executable(Castlegame main.cpp Castle.cpp Room.cpp Role.cpp Player.cpp)