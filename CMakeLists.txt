cmake_minimum_required(VERSION 3.14)

project(HelloWorld VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

include(FetchContent)


set(gtest_force_shared_crt ON CACHE BOOL "Use shared CRT for googletest" FORCE)

find_package(GTest QUIET)

if (NOT TARGET GTest::gtest)
  message(STATUS "GoogleTest not found - fetching googletest v1.14.0")
  FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
  )
  FetchContent_MakeAvailable(googletest)
endif()

# Бібліотека з логікою
add_library(math_operations STATIC
  math_operations.cpp
)

target_include_directories(math_operations
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)

# Виконувальний файл "Hello World"
add_executable(test_app main.cpp)
target_link_libraries(test_app PRIVATE math_operations)

# Тести
enable_testing()

add_executable(unit_tests
  tests/unit_tests.cpp
)

target_link_libraries(unit_tests
  PRIVATE
    math_operations
    GTest::gtest
    Threads::Threads
)

target_include_directories(unit_tests
  PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}
)

add_test(NAME unit_tests COMMAND unit_tests)

add_custom_target(run_tests
  COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target unit_tests --config $<CONFIG>
  COMMAND ${CMAKE_CTEST_COMMAND} -C $<CONFIG> --output-on-failure
  DEPENDS unit_tests
  WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)

name: CI

on:
  push:
    branches:
      - '*develop*'
      - '*master*'
  pull_request:
    branches:
      - '*develop*'
      - '*master*'

jobs:
  cross_build:
    name: cross_build
    runs-on: ${{ matrix.os }}
    strategy:
      matrix:
        os: [ubuntu-latest, windows-latest, macos-latest]

    steps:
      - name: Checkout
        uses: actions/checkout@v4

      - name: Install CMake (Linux)
        if: matrix.os == 'ubuntu-latest'
        run: |
          sudo apt-get update
          sudo apt-get install -y cmake

      - name: Install CMake (macOS)
        if: matrix.os == 'macos-latest'
        run: |
          brew update
          brew install cmake

      - name: Install CMake (Windows)
        if: matrix.os == 'windows-latest'
        run: choco install cmake --installargs '"ADD_CMAKE_TO_PATH=System"' -y
        shell: cmd

      - name: Make ci.sh executable (Linux/macOS)
        if: matrix.os != 'windows-latest'
        run: chmod +x ./ci.sh
        shell: bash

      - name: Run CI script (Linux/macOS)
        if: matrix.os != 'windows-latest'
        run: ./ci.sh
        shell: bash

      - name: Run CI script (Windows)
        if: matrix.os == 'windows-latest'
        run: .\ci.bat
        shell: cmd

      - name: Print success
        run: echo "✅ Build succeeded"

      - name: Upload build artifact
        uses: actions/upload-artifact@v4
        with:
          name: build-output-${{ matrix.os }}
          path: build