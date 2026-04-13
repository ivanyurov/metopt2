cmake_minimum_required(VERSION 3.30)
project(lp_main)

set(CMAKE_CXX_STANDARD 20)
include(FetchContent)
FetchContent_Declare(
        Eigen3
        URL https://gitlab.com/libeigen/eigen/-/archive/5.0.1/eigen-5.0.1.tar
)

# Disable tests and docs in eigen
set(BUILD_TESTING OFF CACHE INTERNAL "")
set(EIGEN_BUILD_TESTING OFF CACHE INTERNAL "")
set(EIGEN_BUILD_DOC OFF CACHE INTERNAL "")
set(EIGEN_BUILD_PKGCONFIG OFF CACHE INTERNAL "")

add_executable(lp_main main.cpp)

add_subdirectory(src)
target_link_libraries(lp_main lp)
target_include_directories(lp_main PRIVATE src/)

add_subdirectory(tests)
