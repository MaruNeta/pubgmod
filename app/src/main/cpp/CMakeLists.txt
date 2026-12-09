cmake_minimum_required(VERSION 3.22.1)
project(pubgmod)
add_library(pubg SHARED pubg_esp.cpp)
target_link_libraries(pubg log android)
