#include "lab3/matrix.hpp"

#include <sstream>
#include <utility>

#include <gtest/gtest.h>

namespace lab3 {
    TEST(Matrix2x2SetTest, EmptySet) {
        Matrix2x2Set set;
        Matrix2x2 matrix{1, 2, 3, 4};

        EXPECT_TRUE(set.empty());
        EXPECT_EQ(set.size(), 0);
        EXPECT_FALSE(set.contains(matrix));
        EXPECT_FALSE(set(matrix));
    }

    TEST(Matrix2x2SetTest, AddAndMembership) {
        Matrix2x2Set set;
        Matrix2x2 matrix1{1, 2, 3, 4};
        Matrix2x2 matrix2{5, 6, 7, 8};

        EXPECT_TRUE(set.add(matrix1));
        EXPECT_EQ(set.size(), 1);
        EXPECT_FALSE(set.empty());
        EXPECT_TRUE(set.contains(matrix1));
        EXPECT_TRUE(set(matrix1));

        EXPECT_FALSE(set.contains(matrix2));
        EXPECT_FALSE(set(matrix2));
    }

    TEST(Matrix2x2SetTest_Fail, DublicateAdd) {
        Matrix2x2Set set;
        Matrix2x2 matrix{1, 2, 3, 4};

        EXPECT_TRUE(set.add(matrix));
        EXPECT_FALSE(set.add(matrix));
        EXPECT_EQ(set.size(), 1);
    }

    TEST(Matrix2x2SetTest, RemoveElementReplaceWithLast) {
        Matrix2x2Set set;
        Matrix2x2 matrix1{1, 2, 3, 4};
        Matrix2x2 matrix2{5, 6, 7, 8};
        Matrix2x2 matrix3{9, 10, 11, 12};

        set += matrix1;
        set += matrix2;
        set += matrix3;

        EXPECT_TRUE(set.remove(matrix1));
        EXPECT_EQ(set.size(), 2);
        EXPECT_FALSE(set.contains(matrix1));

        std::ostringstream out;
        out << set;
        EXPECT_EQ(out.str(), "{[[9, 10], [11, 12]], [[5, 6], [7, 8]]}");

        set -= matrix3;
        set -= matrix2;
        EXPECT_TRUE(set.empty());
    }

    TEST(Matrix2x2SetTest_Fail, RemoveMissingElement) {
        Matrix2x2Set set;
        Matrix2x2 matrix{1, 2, 3, 4};
        Matrix2x2 missing{1, 3, 2, 4};
        set += matrix;

        EXPECT_FALSE(set.remove(missing));
        EXPECT_EQ(set.size(), 1);
        EXPECT_TRUE(set(matrix));
    }

    TEST(Matrix2x2SetTest, Copies) {
        Matrix2x2Set orig;
        Matrix2x2 matrix1{1, 2, 3, 4};
        Matrix2x2 matrix2{5, 6, 7, 8};
        orig += matrix1;

        Matrix2x2Set copy{orig};

        Matrix2x2Set assigned;
        assigned += matrix2;
        assigned = orig;

        EXPECT_EQ(copy, orig);
        EXPECT_EQ(assigned, orig);

        copy -= matrix1;
        assigned += matrix2;

        EXPECT_TRUE(copy.empty());
        EXPECT_EQ(assigned.size(), 2u);
        EXPECT_EQ(orig.size(), 1u);
        EXPECT_TRUE(orig(matrix1));
        EXPECT_FALSE(orig(matrix2));
    }

    TEST(Matrix2x2SetTest, MoveLeavesSourcesEmpty) {
        Matrix2x2Set source;
        Matrix2x2 matrix1{1, 2, 3, 4};
        Matrix2x2 matrix2{5, 6, 7, 8};
        source += matrix1;

        Matrix2x2Set copy{std::move(source)};

        EXPECT_TRUE(copy(matrix1));
        EXPECT_TRUE(source.empty());
        EXPECT_EQ(source.capacity(), 0);

        Matrix2x2Set assigned;
        assigned += matrix2;
        assigned = std::move(copy);

        EXPECT_TRUE(assigned(matrix1));
        EXPECT_FALSE(assigned(matrix2));
        EXPECT_TRUE(copy.empty());
        EXPECT_EQ(copy.capacity(), 0);

        source += matrix2;
        copy += matrix2;

        EXPECT_TRUE(source(matrix2));
        EXPECT_TRUE(copy(matrix2));
        EXPECT_FALSE(assigned(matrix2));
    }

    TEST(Matrix2x2SetTest, SetOperations) {
        Matrix2x2 first{1, 2, 3, 4};
        Matrix2x2 second{5, 6, 7, 8};
        Matrix2x2 third{9, 0, 0, 9};

        Matrix2x2Set first_set;
        first_set += first;
        first_set += second;

        Matrix2x2Set second_set;
        second_set += second;
        second_set += third;

        Matrix2x2Set expected_union;
        expected_union += first;
        expected_union += second;
        expected_union += third;

        Matrix2x2Set expected_intersection;
        expected_intersection += second;

        Matrix2x2Set expected_difference;
        expected_difference += first;

        Matrix2x2Set original_first{first_set};
        Matrix2x2Set original_second{second_set};

        EXPECT_EQ(first_set | second_set, expected_union);
        EXPECT_EQ(first_set & second_set, expected_intersection);
        EXPECT_EQ(first_set - second_set, expected_difference);

        EXPECT_EQ(first_set, original_first);
        EXPECT_EQ(second_set, original_second);
    }

    TEST(Matrix2x2SetTest, EqualityIgnoresOrder) {
        Matrix2x2 first{1, 2, 3, 4};
        Matrix2x2 second{5, 6, 7, 8};

        Matrix2x2Set first_set;
        first_set += first;
        first_set += second;

        Matrix2x2Set second_set;
        second_set += second;
        second_set += first;

        EXPECT_TRUE(first_set == second_set);
        EXPECT_FALSE(first_set != second_set);

        second_set -= first;

        EXPECT_FALSE(first_set == second_set);
        EXPECT_TRUE(first_set != second_set);
    }

    TEST(Matrix2x2SetTest, StreamOutput) {
        Matrix2x2Set empty;
        std::ostringstream empty_output;

        empty_output << empty;

        EXPECT_EQ(empty_output.str(), "{}");

        Matrix2x2Set set;
        set += Matrix2x2{1, 2, 3, 4};
        set += Matrix2x2{5, 6, 7, 8};

        std::ostringstream output;
        output << set;

        EXPECT_EQ(output.str(), "{[[1, 2], [3, 4]], [[5, 6], [7, 8]]}");
    }

    TEST(Matrix2x2SetTest, ThousandElements) {
        Matrix2x2Set set;
        constexpr int iterations = 1000;

        for (int i = 0; i < iterations; ++i) {
            ASSERT_TRUE(set.add(Matrix2x2{i, 0, 0, 0}));
        }

        EXPECT_EQ(set.size(), iterations);

        for (int i = 0; i < iterations; ++i) {
            EXPECT_TRUE(set.contains(Matrix2x2{i, 0, 0, 0}));
        }
    }

    TEST(Matrix2x2SetTest, CapacityGrowsByFour) {
        Matrix2x2Set set;

        for (int i = 0; i < 9; ++i) {
            set += Matrix2x2{i, 0, 0, 0};
            EXPECT_EQ(set.capacity(), (i / 4 + 1) * 4);
        }
    }
}  // namespace lab3
