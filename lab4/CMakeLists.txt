add_library(lab4_lib
        include/lab4/point.hpp
        src/figure.cpp
        src/triangle.cpp
        include/lab4/triangle.hpp
        src/square.cpp
        include/lab4/square.hpp
        src/pentagon.cpp
        include/lab4/pentagon.hpp
        src/figure_collection.cpp
        include/lab4/figure_collection.hpp)
target_include_directories(lab4_lib PUBLIC include/lab4)

add_executable(lab4 src/main.cpp)
target_link_libraries(lab4 PRIVATE lab4_lib)

add_executable(lab4_testing test/figures_test.cpp)
target_link_libraries(lab4_testing PRIVATE lab4_lib GTest::gtest_main)
enable_testing()
add_test(NAME Lab04Tests COMMAND lab4_testing)