cmake_minimum_required(VERSION 4.3)
project(Miangamic VERSION 0.0.1 LANGUAGES CXX)

if (NOT MSVC OR NOT WIN32)
    message(FATAL_ERROR "This project is only for using MSVC on windows.")
endif()

include_directories(${CMAKE_SOURCE_DIR}/aviutl2_sdk_mirror/include)
add_library(${PROJECT_NAME} SHARED 
    src/inireader.cpp
    src/i18n.cpp
    src/covenc.cpp
    src/lgr.cpp
    src/main.cpp
    src/errmsg.cpp)
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_20)
target_compile_options(${PROJECT_NAME} PRIVATE /utf-8)
