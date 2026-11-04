add_library(lab3_lib src/matrix.cpp)
target_include_directories(lab3_lib PUBLIC include)

add_executable(lab3 src/main.cpp)
target_link_libraries(lab3 PRIVATE lab3_lib)

add_executable(lab3_testing test/matrix_test.cpp)
target_link_libraries(lab3_testing PRIVATE lab3_lib GTest::gtest_main)
enable_testing()
add_test(NAME Lab03Tests COMMAND lab3_testing)