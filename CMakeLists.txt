cmake_minimum_required(VERSION 3.21)
project(NetPulse LANGUAGES CXX)

set (CMAKE_CXX_STANDARD 20)
set (CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(netpulse app/main.cpp)
target_link_libraries (netpulse PRIVATE iphlpapi ws2_32)

