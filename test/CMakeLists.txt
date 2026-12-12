set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/c502cb4da473fc2596097cd49317690171900688.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(
    Miangamic_test
    test.cpp
)
target_link_libraries(
    Miangamic_test
    GTest::gtest_main
    Miangamic_ini
)

include(GoogleTest)
gtest_discover_tests(Miangamic_test)
