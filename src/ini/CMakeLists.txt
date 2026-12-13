cmake_minimum_required(VERSION 4.3)
project(Miangamic_i18nlib LANGUAGES C)
add_library(Miangamic_ini STATIC inireader.c inistructures.c iniwriter.c)
target_include_directories(Miangamic_ini PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
