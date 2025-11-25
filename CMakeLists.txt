cmake_minimum_required(VERSION 4.0)
project(untitled C)

set(CMAKE_C_STANDARD 11)

add_executable(untitled main.c
        client.c
        server.c
        communication_code.h
        object.h
        linked_list.h)
