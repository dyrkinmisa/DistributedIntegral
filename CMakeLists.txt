cmake_minimum_required(VERSION 3.16)

project(DistributedIntegral LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(common
    common/Integrator.cpp
)

target_include_directories(common PUBLIC common)

add_executable(server
    server/Server.cpp
)

target_link_libraries(server common)

add_executable(client
    client/Client.cpp
)

target_link_libraries(client common)