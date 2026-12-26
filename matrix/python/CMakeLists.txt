cmake_minimum_required (VERSION 3.18)

project(matrix)
find_library(stopeight-clibs-matrix_FOUND stopeight-clibs-matrix REQUIRED)
find_path(stopeight-clibs_FOUND stopeight-clibs REQUIRED)

find_package(Python COMPONENTS Development Interpreter REQUIRED)
find_package(pybind11 CONFIG REQUIRED)

pybind11_add_module(${PROJECT_NAME} SHARED NO_EXTRAS IFPyMatrix.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE stopeight-clibs-matrix)
target_include_directories(${PROJECT_NAME}
    PRIVATE
    "../"
)
