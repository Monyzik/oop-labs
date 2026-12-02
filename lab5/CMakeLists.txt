add_library(lab5_lib
        src/student.cpp
        src/option.cpp
        src/selection.cpp
        src/student_tree.cpp
        include/lab5/student.hpp
        include/lab5/option.hpp
        include/lab5/selection.hpp
        include/lab5/student_tree.hpp)
target_include_directories(lab5_lib PUBLIC include)

add_executable(lab5 src/main.cpp)
target_link_libraries(lab5 PRIVATE lab5_lib)

add_executable(lab5_testing test/student_tree_test.cpp)
target_link_libraries(lab5_testing PRIVATE lab5_lib GTest::gtest_main)
gtest_discover_tests(lab5_testing TEST_PREFIX "Lab05.")
