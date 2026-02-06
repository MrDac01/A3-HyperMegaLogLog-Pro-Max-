cmake_minimum_required(VERSION 3.20)
project(a3)

set(CMAKE_CXX_STANDARD 20)

add_executable(a3
        RandomStreamGen.cpp
        RandomStreamGen.h
        HashFuncGen.cpp
        HashFuncGen.h
        MurMurHash2.h
        HyperLogLog.h
        HyperLogLog.cpp
        main.cpp)
