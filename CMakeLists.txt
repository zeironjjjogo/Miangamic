cmake_minimum_required(VERSION 4.3)
project(Miangamic VERSION 0.0.1 LANGUAGES CXX)

if (NOT MSVC OR NOT WIN32)
    message(FATAL_ERROR "This project is only for using MSVC on windows.")
endif()

add_compile_options(/utf-8)

include(CTest)

enable_testing()
add_subdirectory(${CMAKE_SOURCE_DIR}/src/lgr)
add_subdirectory(${CMAKE_SOURCE_DIR}/src/ini)
add_subdirectory(${CMAKE_SOURCE_DIR}/src/i18nlib)

if (BUILD_TESTING)
    add_subdirectory(${CMAKE_SOURCE_DIR}/test)
endif()

include_directories(${CMAKE_SOURCE_DIR}/miangamic-dlg)
link_directories(${CMAKE_SOURCE_DIR}/miangamic-dlg/x64/Debug)

include_directories(${CMAKE_SOURCE_DIR}/aviutl2_sdk_mirror/include)
add_library(
    ${PROJECT_NAME} SHARED
    src/main.cpp
    src/covenc.cpp
)
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_20)
target_compile_options(${PROJECT_NAME} PRIVATE /utf-8)
target_link_libraries(${PROJECT_NAME} Miangamic_lgr Miangamic_ini Miangamic_i18nlib miangamic_dialog)
