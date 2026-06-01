cmake_minimum_required(VERSION 3.10)

project(MonProjet)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(mon_programme src/main.cpp)

target_link_libraries(mon_programme Qt6::Widgets)

