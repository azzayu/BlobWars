cmake_minimum_required (VERSION 3.16.3)
project(projAlgo CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "-Wall -Iinclude -O2")
include_directories(${CMAKE_SOURCE_DIR}/include)
add_subdirectory(src)
add_executable(exe main.cxx)

target_link_libraries(exe PRIVATE lib)
