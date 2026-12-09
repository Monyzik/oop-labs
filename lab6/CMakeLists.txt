add_library(lab6_lib
        src/library.cpp
        include/lab6/library.hpp
        include/lab6/console.hpp)
target_include_directories(lab6_lib PUBLIC include)

add_executable(lab6 src/main.cpp
        src/console.cpp)
target_link_libraries(lab6 PRIVATE lab6_lib)

add_executable(lab6_testing test/library_test.cpp)
target_link_libraries(lab6_testing PRIVATE lab6_lib GTest::gtest_main)
gtest_discover_tests(lab6_testing TEST_PREFIX "Lab06.")