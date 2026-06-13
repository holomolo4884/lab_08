cmake_minimum_required(VERSION 3.16)
project(Task1_Voting)

set(CMAKE_CXX_STANDARD 17)

add_executable(voting_app 
    main.cpp
    hash_function.cpp
)

target_include_directories(voting_app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
