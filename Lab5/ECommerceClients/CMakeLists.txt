cmake_minimum_required(VERSION 3.2)
project(ECommerceClients)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(inc)

set(SOURCES
    src/Customer.cpp
    src/VIPCustomer.cpp
    src/main.cpp
    inc/ShoppingCart.hpp
    inc/Customer.hpp
    inc/VIPCustomer.hpp
)

add_executable(${PROJECT_NAME} ${SOURCES})