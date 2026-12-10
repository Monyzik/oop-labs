#include "lab6/library.hpp"

#include <memory>
#include <vector>

#include <gtest/gtest.h>

namespace lab6 {
    Store MakeSample() {
        Store store;
        store.books.emplace(1, Book{"Северный ветер", "Петрова", 2020});
        store.books.emplace(2, Book{"Дорога к морю", "Иванов", 2022});
        store.readers.emplace(1, Reader{"Анна"});
        store.readers.emplace(2, Reader{"Иван"});
        store.loans.emplace(101, std::make_unique<HomeLoan>(1, 1));
        store.loans.emplace(102, std::make_unique<ReadingRoomLoan>(2, 2));
        return store;
    }

    TEST(LibraryTest, HomeLoanLasts14Days) {
        const HomeLoan loan{1, 1};
        EXPECT_EQ(loan.duration_hours(), 336);
    }

    TEST(LibraryTest, ReadingRoomLoanLasts4Hours) {
        const ReadingRoomLoan loan{1, 1};
        EXPECT_EQ(loan.duration_hours(), 4);
    }

    TEST(LibraryTest_Fail, RejectsDuplicateBook) {
        Store store;
        Commands commands{store};
        EXPECT_TRUE(commands.SaveBook(1, {"Ветер", "Петрова", 2020}, Mode::kAdd));
        EXPECT_FALSE(commands.SaveBook(1, {"Дорога", "Иванов", 2022}, Mode::kAdd));
    }

    TEST(LibraryTest, FindsBookById) {
        const Store store = MakeSample();
        const Queries queries{store};
        const Book* book = queries.FindBook(1);
        ASSERT_NE(book, nullptr);
        EXPECT_EQ(book->title, "Северный ветер");
        EXPECT_EQ(queries.FindBook(999), nullptr);
    }

    TEST(LibraryTest, EditsReader) {
        Store store = MakeSample();
        EXPECT_TRUE(Commands{store}.SaveReader(1, {"Анна Смирнова"}, Mode::kEdit));
        EXPECT_EQ(store.readers.at(1).name, "Анна Смирнова");
    }

    TEST(LibraryTest, RemovesLoan) {
        Store store = MakeSample();
        EXPECT_TRUE(Commands{store}.RemoveLoan(101));
        EXPECT_EQ(Queries{store}.FindLoan(101), nullptr);
    }

    TEST(LibraryTest_Fail, RejectsInvalidLoanReferences) {
        Store store = MakeSample();
        Commands commands{store};
        EXPECT_FALSE(commands.SaveLoan(103, std::make_unique<HomeLoan>(99, 1), Mode::kAdd));
        EXPECT_FALSE(commands.SaveLoan(103, std::make_unique<HomeLoan>(1, 99), Mode::kAdd));
    }

    TEST(LibraryTest_Fail, KeepsBookAndReaderUsedByLoan) {
        Store store = MakeSample();
        Commands commands{store};
        EXPECT_FALSE(commands.RemoveBook(1));
        EXPECT_FALSE(commands.RemoveReader(1));
    }

    TEST(LibraryTest, SelectsByYear) {
        const Store store = MakeSample();
        EXPECT_EQ(Queries{store}.Select(ByYear{2020}), std::vector<int>{101});
    }

    TEST(LibraryTest, SelectsByAuthor) {
        const Store store = MakeSample();
        EXPECT_EQ(Queries{store}.Select(ByAuthor{"Иванов"}), std::vector<int>{102});
    }

    TEST(LibraryTest, ComputesAverageHours) {
        const Store store = MakeSample();
        EXPECT_EQ(Queries{store}.AverageHours(), 170.0);
        const Store empty;
        EXPECT_FALSE(Queries{empty}.AverageHours().has_value());
    }

    TEST(LibraryTest, LimitsTopReaders) {
        const Store store = MakeSample();
        const auto top = Queries{store}.TopReaders(1);
        ASSERT_EQ(top.size(), 1u);
        EXPECT_EQ(top.front().reader_id, 1);
        EXPECT_EQ(top.front().count, 1);
    }

    TEST(LibraryTest, ErasesOnlyMatchingLoans) {
        Store store = MakeSample();
        EXPECT_EQ(Commands{store}.RemoveMatching(ByYear{2020}), 1u);
        EXPECT_EQ(Queries{store}.Select(ByYear{2022}), std::vector<int>{102});
    }
}  // namespace lab6
