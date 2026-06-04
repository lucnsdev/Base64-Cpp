cmake_minimum_required(VERSION 4.2)
project(Base64Example)

set(CMAKE_CXX_STANDARD 20)

add_executable(Base64Example main.cpp base64.cpp
)
