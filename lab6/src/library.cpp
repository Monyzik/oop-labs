#include <utility>

#include "lab6/library.hpp"

#include <algorithm>

namespace lab6 {
    Loan::Loan(int book_id, int reader_id) : book_id(book_id), reader_id(reader_id) {
    }

    Loan::~Loan() = default;

    int HomeLoan::duration_hours() const {
        return 14 * 24;
    }

    std::string_view HomeLoan::type() const {
        return "На дом";
    }

    ByAuthor::ByAuthor(std::string author) : author(std::move(author)) {
    }

    bool ByAuthor::Matches(const Book& book) const {
        return book.author == author;
    }


    int ReadingRoomLoan::duration_hours() const {
        return 4;
    }

    std::string_view ReadingRoomLoan::type() const {
        return "В читальный зал";
    }

    BookCriterion::~BookCriterion() = default;

    ByYear::ByYear(int year) : year(year) {
    }

    bool ByYear::Matches(const Book& book) const {
        return book.year == year;
    }

    bool Store::Matches(const Loan& loan, const BookCriterion& criterion) const {
        return criterion.Matches(books.at(loan.book_id));
    }

    Commands::Commands(Store& store) : store_(store) {
    }

    bool Commands::SaveBook(int id, Book book, Mode mode) {
        if (store_.books.contains(id) != (mode == Mode::kEdit)) {
            return false;
        }

        store_.books.insert_or_assign(id, std::move(book));
        return true;
    }

    bool Commands::SaveReader(int id, Reader reader, Mode mode) {
        if (store_.readers.contains(id) != (mode == Mode::kEdit)) {
            return false;
        }
        store_.readers.insert_or_assign(id, std::move(reader));
        return true;
    }

    bool Commands::SaveLoan(int id, LoanPtr loan, Mode mode) {
        if (!loan or !store_.books.contains(loan->book_id) or !store_.readers.contains(loan->reader_id)) {
            return false;
        }

        if (store_.loans.contains(id) != (mode == Mode::kEdit)) {
            return false;
        }

        store_.loans.insert_or_assign(id, std::move(loan));
        return true;
    }

    bool Commands::RemoveBook(int id) {
        for (auto& entry : store_.loans) {
            if (entry.second->book_id == id) {
                return false;
            }
        }
        return store_.books.erase(id) == 1;
    }

    bool Commands::RemoveReader(int id) {
        for (auto& entry : store_.loans) {
            if (entry.second->reader_id == id) {
                return false;
            }
        }
        return store_.readers.erase(id) == 1;
    }

    bool Commands::RemoveLoan(int id) {
        return store_.loans.erase(id) == 1;
    }

    std::size_t Commands::RemoveMatching(const BookCriterion& criterion) {
        return std::erase_if(store_.loans, [&](const LoanTable::value_type& entry) {
            return store_.Matches(*entry.second, criterion);
        });
    }

    Queries::Queries(const Store& store) : store_(store) {
    }

    const Book* Queries::FindBook(int id) const {
        const auto it = store_.books.find(id);
        return it != store_.books.end() ? &it->second : nullptr;
    }

    const Reader* Queries::FindReader(int id) const {
        const auto it = store_.readers.find(id);
        return it != store_.readers.end() ? &it->second : nullptr;
    }

    const Loan* Queries::FindLoan(int id) const {
        const auto it = store_.loans.find(id);
        return it != store_.loans.end() ? it->second.get() : nullptr;
    }

    std::vector<int> Queries::Select(const BookCriterion& criterion) const {
        std::vector<int> ids;
        for (const auto& [id, loan] : store_.loans) {
            if (store_.Matches(*loan, criterion)) {
                ids.push_back(id);
            }
        }
        return ids;
    }

    std::optional<double> Queries::AverageHours() const {
        if (store_.loans.empty()) {
            return std::nullopt;
        }
        double average = 0;
        for (const auto& loan : store_.loans) {
            average += loan.second->duration_hours();
        }
        return average / store_.loans.size();
    }

    std::vector<ReaderCount> Queries::TopReaders(std::size_t limit) const {
        std::map<int, int> counts;
        for (auto& entry : store_.loans) {
            counts[entry.second->reader_id]++;
        }

        std::vector<ReaderCount> top;
        for (auto& [id, count] : counts) {
            top.emplace_back(id, count);
        }
        std::sort(top.begin(), top.end(), [](ReaderCount a, ReaderCount b) {
            if (a.count == b.count) {
                return a.reader_id < b.reader_id;
            }
            return a.count > b.count;
        });

        if (top.size() > limit) {
            top.resize(limit);
        }
        return top;
    }
}
