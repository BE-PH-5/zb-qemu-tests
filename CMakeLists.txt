cmake_minimum_required(VERSION 3.22)               # ESP-IDF v6 needs CMake 3.22 or newer
include($ENV{IDF_PATH}/tools/cmake/project.cmake)  # pull in ESP-IDF's build system
project(zb_tests)                                  # project name = name of the .elf/.bin files