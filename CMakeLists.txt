cmake_minimum_required(VERSION 4.2)
project(YUMSH_classes)

set(CMAKE_CXX_STANDARD 17)

include_directories(.)

add_executable(YUMSH_classes
        PaymentSystem.cpp
        PaymentSystem.h
        CardPayment.cpp
        CardPayment.cpp
        CardPayment.h
        CashPayment.cpp
        CashPayment.h
        CryptoPayment.cpp
        CryptoPayment.h
        Order.cpp
        Order.h
        main.cpp
        tests.cpp
        doctest.cpp
        doctest.h
)