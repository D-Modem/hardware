# SPDX-License-Identifier: AGPL-3.0-only
# Copyright (C) 2026 D-Modem Authors
#
# Host tests for the portable core. This is a different CMake project from
# the firmware: the tests use the compiler of this machine, not the Pico
# SDK. The sanitizers are on.
#
#   make -C firmware/test run       build and run all tests
#   make -C firmware/test test      the same (ctest)
#   make -C firmware/test test_core build one test
#
# The Makefile in this directory calls CMake (build directory: build).
cmake_minimum_required(VERSION 3.13)
project(pico_serial_host_tests C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CORE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../src/core)

add_compile_options(-O1 -g -Wall -Wextra -Werror -Wconversion -Wno-sign-conversion
                    -fsanitize=address,undefined)
add_link_options(-fsanitize=address,undefined)

find_library(MATH_LIBRARY m)

enable_testing()

# add_host_test(NAME SOURCES...): make the test program NAME from the
# sources, link it with the math library, and add it to ctest.
function(add_host_test name)
    add_executable(${name} ${ARGN})
    target_include_directories(${name} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    if (MATH_LIBRARY)
        target_link_libraries(${name} PRIVATE ${MATH_LIBRARY})
    endif ()
    add_test(NAME ${name} COMMAND ${name})
endfunction()

set(CORE ${CORE_DIR}/core.c ${CORE_DIR}/autobaud.c)

add_host_test(test_core test_core.c fake_hal.c wave.c ${CORE})
add_host_test(test_autobaud test_autobaud.c wave.c ${CORE_DIR}/autobaud.c)
add_host_test(test_link test_link.c fake_hal.c ${CORE_DIR}/link.c ${CORE})
add_host_test(test_line test_line.c
              ${CORE_DIR}/daa_frame.c ${CORE_DIR}/sstream.c ${CORE_DIR}/line_dev.c)
add_host_test(test_wb test_wb.c
              ${CORE_DIR}/sstream.c ${CORE_DIR}/wb_audio.c ${CORE_DIR}/wb_codec.c
              ${CORE_DIR}/wb_dev.c)
target_compile_definitions(test_wb PRIVATE SFIFO_SIZE=4096u)

# "run" builds all tests, then runs them, as "make run" did before CMake.
set(HOST_TESTS test_core test_autobaud test_link test_line test_wb)
add_custom_target(run
    COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
    DEPENDS ${HOST_TESTS}
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    USES_TERMINAL)
