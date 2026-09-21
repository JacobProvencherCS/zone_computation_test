
set(
        APPLICATION_TESTS
        dummy_test.cpp
)
add_executable(tests ${APPLICATION_TESTS})
target_link_libraries(
        tests
        application_lib
        gtest
        gtest_main
        stdc++fs
)







