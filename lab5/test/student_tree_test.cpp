#include "lab5/student_tree.hpp"

#include <cstddef>
#include <initializer_list>
#include <utility>

#include <gtest/gtest.h>

#include "lab5/option.hpp"
#include "lab5/selection.hpp"
#include "lab5/student.hpp"

namespace lab5 {
    namespace {
        StudentTree MakeTree(std::initializer_list<int> grades) {
            StudentTree tree;
            for (const int grade : grades) {
                EXPECT_TRUE(tree.Insert(Student{"Студент", 806, grade}));
            }
            return tree;
        }

        void ExpectGrades(const Selection& selection, std::initializer_list<int> expected) {
            ASSERT_EQ(selection.size(), expected.size());
            std::size_t index{0};
            for (const int grade : expected) {
                const auto record = selection[index].lock();
                ASSERT_TRUE(record);
                EXPECT_EQ(record->grade(), grade);
                ++index;
            }
        }

        void ExpectEmptyWeak(const Selection::Entry& record) {
            const Selection::Entry empty;
            EXPECT_FALSE(record.owner_before(empty));
            EXPECT_FALSE(empty.owner_before(record));
            EXPECT_FALSE(record.lock());
        }
    }  // namespace

    TEST(StudentTreeTest_Fail, RejectsDuplicateGrade) {
        StudentTree tree;
        EXPECT_TRUE(tree.Insert(Student{"Волков", 806, 70}));
        EXPECT_EQ(tree.size(), 1u);
        EXPECT_FALSE(tree.Insert(Student{"Гусев", 807, 70}));
        EXPECT_EQ(tree.size(), 1u);
    }

    TEST(StudentTreeTest, FindReturnsStoredStudent) {
        StudentTree tree;
        ASSERT_TRUE(tree.Insert(Student{"Волков", 806, 70}));
        const auto found = tree.Find(Student{70}).lock();
        ASSERT_TRUE(found);
        EXPECT_EQ(found->name(), "Волков");
        EXPECT_EQ(found->group(), 806);
    }

    TEST(StudentTreeTest_Fail, MissingAndErasedKeysReturnEmptyWeakPointers) {
        StudentTree tree = MakeTree({70});
        ExpectEmptyWeak(tree.Find(Student{75}));

        const auto old = tree.Find(Student{70});
        ASSERT_TRUE(tree.Erase(Student{70}));
        const auto missing = tree.Find(Student{70});
        ExpectEmptyWeak(missing);
        EXPECT_TRUE(old.expired());
        EXPECT_TRUE(old.owner_before(missing) or missing.owner_before(old));
    }

    TEST(StudentTreeTest, HeightCountsLevels) {
        EXPECT_EQ(StudentTree{}.height(), 0u);
        EXPECT_EQ(MakeTree({80}).height(), 1u);
        EXPECT_EQ(MakeTree({80, 70, 95, 75}).height(), 3u);
    }

    TEST(StudentTreeTest, TraversesInBothOrders) {
        const StudentTree tree = MakeTree({80, 70, 95, 75});
        ExpectGrades(tree.Select(AllOption{}), {70, 75, 80, 95});
        ExpectGrades(tree.TraverseReverse(), {95, 80, 75, 70});
    }

    TEST(StudentTreeTest, ErasesLeaf) {
        StudentTree tree = MakeTree({80, 70, 90, 75});
        ASSERT_TRUE(tree.Erase(Student{75}));
        EXPECT_EQ(tree.size(), 3u);
        ExpectGrades(tree.Select(AllOption{}), {70, 80, 90});
    }

    TEST(StudentTreeTest, ErasesNodesWithOneChild) {
        StudentTree tree = MakeTree({80, 70, 75});
        const auto removed = tree.Find(Student{70});
        const auto child = tree.Find(Student{75});
        ASSERT_FALSE(removed.expired());
        ASSERT_FALSE(child.expired());
        ASSERT_TRUE(tree.Erase(Student{70}));
        EXPECT_EQ(tree.size(), 2u);
        EXPECT_TRUE(removed.expired());
        EXPECT_EQ(tree.Find(Student{75}).lock(), child.lock());
        ExpectGrades(tree.Select(AllOption{}), {75, 80});

        ASSERT_TRUE(tree.Erase(Student{80}));
        EXPECT_EQ(tree.size(), 1u);
        EXPECT_EQ(tree.height(), 1u);
        EXPECT_EQ(tree.Find(Student{75}).lock(), child.lock());
        ExpectGrades(tree.Select(AllOption{}), {75});
    }

    TEST(StudentTreeTest, ErasesNodeWithTwoChildrenAndKeepsSuccessorRecord) {
        StudentTree tree = MakeTree({80, 70, 95, 85, 88});
        const auto removed = tree.Find(Student{80});
        const auto successor = tree.Find(Student{85});
        ASSERT_TRUE(tree.Erase(Student{80}));
        EXPECT_EQ(tree.size(), 4u);
        EXPECT_TRUE(removed.expired());
        ASSERT_FALSE(successor.expired());
        EXPECT_EQ(tree.Find(Student{85}).lock(), successor.lock());
        ExpectGrades(tree.Select(AllOption{}), {70, 85, 88, 95});
    }

    TEST(StudentTreeTest_Fail, EraseMissingKeyKeepsTree) {
        StudentTree tree = MakeTree({80, 70, 90});
        EXPECT_FALSE(tree.Erase(Student{75}));
        EXPECT_EQ(tree.size(), 3u);
        ExpectGrades(tree.Select(AllOption{}), {70, 80, 90});
    }

    TEST(StudentTreeTest, SelectAcceptsDifferentOptionsAndKeepsTree) {
        const StudentTree tree = MakeTree({85, 70, 90, 69, 80, 75, 95});
        const auto size = tree.size();
        const auto height = tree.height();

        ExpectGrades(tree.Select(AllOption{}), {69, 70, 75, 80, 85, 90, 95});
        ExpectGrades(tree.Select(GradeOption{70, 90}), {70, 75, 80, 85});
        EXPECT_TRUE(tree.Select(GradeOption{71, 75}).empty());
        EXPECT_TRUE(StudentTree{}.Select(AllOption{}).empty());

        EXPECT_EQ(tree.size(), size);
        EXPECT_EQ(tree.height(), height);
        ExpectGrades(tree.Select(AllOption{}), {69, 70, 75, 80, 85, 90, 95});
    }

    TEST(StudentTreeTest, MovesTreeAndResetsSource) {
        StudentTree source = MakeTree({80, 70});
        StudentTree moved{std::move(source)};
        EXPECT_EQ(source.size(), 0u);
        EXPECT_EQ(source.height(), 0u);
        ExpectGrades(moved.Select(AllOption{}), {70, 80});

        source = std::move(moved);
        EXPECT_EQ(moved.size(), 0u);
        EXPECT_EQ(moved.height(), 0u);
        ExpectGrades(source.Select(AllOption{}), {70, 80});
    }

    TEST(StudentTreeTest, ReleasesStudentOnEraseAndDestruction) {
        ASSERT_EQ(Student::live_count(), 0u);
        {
            StudentTree tree = MakeTree({80, 70, 95});
            const auto live = Student::live_count();
            ASSERT_EQ(live, 3u);
            ASSERT_TRUE(tree.Erase(Student{80}));
            EXPECT_EQ(Student::live_count(), live - 1);
        }
        EXPECT_EQ(Student::live_count(), 0u);
    }

    TEST(SelectionTest, CopiesHaveIndependentArraysWithWeakEntries) {
        StudentTree tree = MakeTree({70, 60, 80});
        Selection original = tree.Select(AllOption{});
        Selection copy{original};
        Selection assigned;
        assigned = original;
        original.Add(tree.Find(Student{60}));
        copy.Add(tree.Find(Student{80}));
        assigned.Add(tree.Find(Student{70}));
        ExpectGrades(original, {60, 70, 80, 60});
        ExpectGrades(copy, {60, 70, 80, 80});
        ExpectGrades(assigned, {60, 70, 80, 70});

        const auto size = original.size();
        ASSERT_TRUE(tree.Erase(Student{70}));
        EXPECT_EQ(original.size(), size);
        EXPECT_EQ(copy.size(), size);
        EXPECT_EQ(assigned.size(), size);
        EXPECT_FALSE(original[1].lock());
        EXPECT_TRUE(copy[1].expired());
        EXPECT_TRUE(assigned[1].expired());
        EXPECT_TRUE(original[0].lock());
    }

    TEST(SelectionTest, MovesEntriesAndResetsSource) {
        const StudentTree tree = MakeTree({80, 70});
        Selection source = tree.Select(AllOption{});
        Selection moved{std::move(source)};
        EXPECT_TRUE(source.empty());
        EXPECT_EQ(source.capacity(), 0u);
        ExpectGrades(moved, {70, 80});

        source = std::move(moved);
        EXPECT_TRUE(moved.empty());
        EXPECT_EQ(moved.capacity(), 0u);
        ExpectGrades(source, {70, 80});
    }

}  // namespace lab5
