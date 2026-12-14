cmake_minimum_required(VERSION 4.2)
project(YUMSH_classes)

set(CMAKE_CXX_STANDARD 17)

include_directories(.)

add_executable(YUMSH_classes
        Message.cpp
        Message.h
        USer.cpp
        USer.h
        Email.cpp
        Email.h
        Letter.cpp
        Letter.h
)