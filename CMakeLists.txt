cmake_minimum_required(VERSION 3.14)
project(gerador_relatorio_experimento CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Programa gerador de relatório
add_executable(gerador src/main.cpp)
target_include_directories(gerador PRIVATE src)

# GoogleTest
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

# Testes do gerador
add_executable(gerador_test tests/gerador_test.cpp)
target_include_directories(gerador_test PRIVATE src)
target_link_libraries(gerador_test PRIVATE GTest::gtest_main)

enable_testing()
add_test(NAME GeradorTest COMMAND gerador_test)
