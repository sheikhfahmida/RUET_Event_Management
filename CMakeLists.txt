cmake_minimum_required(VERSION 3.16)

project(RUET_Event_Management)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SQLite3 REQUIRED)

add_executable(event_management
    src/main.cpp
    src/database/Database.cpp
    src/patterns/Logger.cpp
)

target_include_directories(event_management PRIVATE include)

target_link_libraries(event_management
    SQLite::SQLite3
)
