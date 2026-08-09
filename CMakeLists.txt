cmake_minimum_required(VERSION 4.3)
project(asmdex C)

set(CMAKE_C_STANDARD 23)

add_library(asmdex STATIC asmdex.c asmdex.h types.h dex_load.c leb128.c leb128.h)

enable_testing()
add_executable(test_dex tests/test_dex.c)
add_test(test_dex "dex loading test")
target_link_libraries(test_dex PRIVATE asmdex)

