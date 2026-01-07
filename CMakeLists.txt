cmake_minimum_required(VERSION 3.16)
project(rick_and_morty_explorer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

add_subdirectory(lib)
add_subdirectory(app)
# TODO IMPLEMENTAR OS TESTES PARA A LIB add_subdirectory(test)
