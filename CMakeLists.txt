cmake_minimum_required(VERSION 4.2)
project(YUMSH_classes)

set(CMAKE_CXX_STANDARD 23)

include_directories(.)

add_executable(YUMSH_classes
        Message.cpp
        Message.h
        User.cpp
        User.h
        Email.cpp
        Email.h
        Letter.cpp
        Letter.h
        MessageService.cpp
        MessageService.h
        tests.cpp
)