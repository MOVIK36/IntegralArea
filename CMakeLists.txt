cmake_minimum_required(VERSION 4.0)
project(IntegralArea C)

set(CMAKE_C_STANDARD 11)

add_executable(IntegralArea main.c
        calculations.c)
