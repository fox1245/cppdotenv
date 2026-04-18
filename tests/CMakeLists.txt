include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(cppdotenv_tests
    test_parse.cpp
    test_expand.cpp
    test_files.cpp
    test_string.cpp
    test_quote_style.cpp
)

target_link_libraries(cppdotenv_tests
    PRIVATE
        cppdotenv::cppdotenv
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(cppdotenv_tests)
