cmake_minimum_required(VERSION 3.20)
project(OrderBook LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(
    -Wall -Wextra -Wpedantic
    -g -O2
    -fsanitize=address,undefined
)
add_link_options(-fsanitize=address,undefined)

# Library
add_library(order_book
    src/order_book.cpp
)
target_include_directories(order_book PUBLIC include)


# ----------------------------
# GoogleTest setup
# ----------------------------
include(FetchContent)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.14.0
)

# For older CMake / Windows compatibility
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(order_book_test
    tests/order_book_test.cpp
)

target_link_libraries(order_book_test
    PRIVATE
        order_book
        GTest::gtest_main
)

target_include_directories(order_book_test
    PRIVATE
        include
)


include(GoogleTest)
gtest_discover_tests(order_book_test)