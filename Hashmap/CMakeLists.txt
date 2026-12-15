cmake_minimum_required(VERSION 4.3)
project(Hashmap C)

set(CMAKE_C_STANDARD 11)

add_executable(Hashmap main.c
        Hashmap.c
        Hashmap.h)
