#pragma once
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace lab6 {
    struct Book {
        std::string title;
        std::string author;
        int year;
    };

    struct Reader {
        std::string name;
    };

    class Loan {
    public:
        Loan(int book_id, int reader_id);
        virtual ~Loan();

        virtual int duration_hours() const = 0;
        virtual std::string_view type() const = 0;

        const int book_id;
        const int reader_id;
    };

    class HomeLoan final : public Loan {
    public:
        using Loan::Loan;

        int duration_hours() const override;
        std::string_view type() const override;
    };

    class ReadingRoomLoan final : public Loan {
    public:
        using Loan::Loan;

        int duration_hours() const override;
        std::string_view type() const override;
    };

    class BookCriterion {
    public:
        virtual ~BookCriterion();
        virtual bool Matches(const Book& book) const = 0;
    };

    class ByYear final : public BookCriterion {
    public:
        explicit ByYear(int year);
        bool Matches(const Book& book) const override;

    private:
        int year;
    };

    class ByAuthor final : public BookCriterion {
    public:
        explicit ByAuthor(std::string author);
        bool Matches(const Book& book) const override;

    private:
        std::string author;
    };

    using LoanPtr = std::unique_ptr<Loan>;
    using LoanTable = std::map<int, LoanPtr>;

    struct Store {
        std::map<int, Book> books;
        std::map<int, Reader> readers;
        LoanTable loans;

        bool Matches(const Loan& loan, const BookCriterion& criterion) const;
    };

    enum class Mode {
        kAdd,
        kEdit
    };

    class Commands {
    public:
        explicit Commands(Store& store);

        bool SaveBook(int id, Book book, Mode mode);
        bool SaveReader(int id, Reader reader, Mode mode);
        bool SaveLoan(int id, LoanPtr loan, Mode mode);

        bool RemoveBook(int id);
        bool RemoveReader(int id);
        bool RemoveLoan(int id);
        std::size_t RemoveMatching(const BookCriterion& criterion);

    private:
        Store& store_;
    };

    struct ReaderCount {
        int reader_id;
        int count;
    };

    class Queries {
    public:
        explicit Queries(const Store& store);

        const Book* FindBook(int id) const;
        const Reader* FindReader(int id) const;
        const Loan* FindLoan(int id) const;

        std::vector<int> Select(const BookCriterion& criterion) const;
        std::optional<double> AverageHours() const;
        std::vector<ReaderCount> TopReaders(std::size_t limit) const;

    private:
        const Store& store_;
    };
}
