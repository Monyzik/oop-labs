#include "lab6/console.hpp"

#include <cstddef>
#include <iostream>
#include <istream>
#include <iterator>
#include <memory>
#include <string>
#include <utility>

#include "lab6/library.hpp"

namespace lab6 {
    namespace {
        using CriterionPtr = std::unique_ptr<BookCriterion>;

        struct LoanOption {
            const char* label;
            LoanPtr (*create)(int book_id, int reader_id);
        };

        struct CriterionOption {
            const char* label;
            CriterionPtr (*read)();
        };

        int ReadOptionNumber(std::size_t count) {
            int choice{};
            std::cout << "> ";
            if (!(std::cin >> choice) || choice < 1 || static_cast<std::size_t>(choice) > count) {
                return 0;
            }
            return choice;
        }

        LoanPtr CreateHomeLoan(int book_id, int reader_id) {
            return std::make_unique<HomeLoan>(book_id, reader_id);
        }

        LoanPtr CreateReadingRoomLoan(int book_id, int reader_id) {
            return std::make_unique<ReadingRoomLoan>(book_id, reader_id);
        }

        CriterionPtr ReadYearCriterion() {
            int year{};
            std::cout << "Год > ";
            if (!(std::cin >> year) || year <= 0) {
                return {};
            }
            return std::make_unique<ByYear>(year);
        }

        CriterionPtr ReadAuthorCriterion() {
            std::string author;
            std::cout << "Автор > ";
            if (!std::getline(std::cin >> std::ws, author)) {
                return {};
            }
            return std::make_unique<ByAuthor>(std::move(author));
        }

        constexpr LoanOption kLoanOptions[]{
            {"На дом", CreateHomeLoan},
            {"В читальный зал", CreateReadingRoomLoan},
        };

        constexpr CriterionOption kCriterionOptions[]{
            {"По году издания", ReadYearCriterion},
            {"По автору", ReadAuthorCriterion},
        };

        LoanPtr ReadLoan() {
            int book_id{};
            int reader_id{};
            std::cout << "ID книги и читателя > ";
            if (!(std::cin >> book_id >> reader_id) || book_id <= 0 || reader_id <= 0) {
                return {};
            }

            for (std::size_t i = 0; i < std::size(kLoanOptions); ++i) {
                std::cout << i + 1 << " — " << kLoanOptions[i].label << '\n';
            }
            const int choice = ReadOptionNumber(std::size(kLoanOptions));
            return choice == 0 ? nullptr : kLoanOptions[choice - 1].create(book_id, reader_id);
        }
    }  // namespace

    Console::Console(Commands& commands, const Queries& queries) : commands_{commands}, queries_{queries} {}

    void Console::Records(Command table) {
        int action{};
        int id{};
        std::cout << "1 — добавить, 2 — найти, 3 — изменить, 4 — удалить, 0 — назад\nДействие > ";
        if (!(std::cin >> action) || action < 1 || action > 4) {
            return;
        }

        std::cout << "ID > ";
        if (!(std::cin >> id) || id <= 0) {
            std::cout << "Проверьте ID.\n";
            return;
        }

        const bool books = table == Command::kBooks;
        const bool readers = table == Command::kReaders;
        if (action == 2) {
            if (const auto* book = books ? queries_.FindBook(id) : nullptr) {
                std::cout << book->title << " | " << book->author << " | " << book->year << '\n';
            } else if (const auto* reader = readers ? queries_.FindReader(id) : nullptr) {
                std::cout << reader->name << '\n';
            } else if (const auto* loan = table == Command::kLoans ? queries_.FindLoan(id) : nullptr) {
                PrintLoan(id, *loan);
            } else {
                std::cout << "Запись не найдена.\n";
            }
            return;
        }

        const auto mode = action == 1 ? Mode::kAdd : Mode::kEdit;
        bool done{};
        if (action == 4) {
            if (books) {
                done = commands_.RemoveBook(id);
            } else if (readers) {
                done = commands_.RemoveReader(id);
            } else {
                done = commands_.RemoveLoan(id);
            }
        } else if (books) {
            Book book{};
            std::cout << "Название, автор и год (каждое поле с новой строки) > ";
            std::getline(std::cin >> std::ws, book.title);
            std::getline(std::cin, book.author);
            if (std::cin >> book.year && book.year > 0) {
                done = commands_.SaveBook(id, std::move(book), mode);
            }
        } else if (readers) {
            Reader reader;
            std::cout << "Имя > ";
            if (std::getline(std::cin >> std::ws, reader.name)) {
                done = commands_.SaveReader(id, std::move(reader), mode);
            }
        } else {
            done = commands_.SaveLoan(id, ReadLoan(), mode);
        }
        std::cout << (done ? "Готово.\n" : "Проверьте данные и связи с выдачами.\n");
    }

    void Console::FilterLoans(Command action) {
        for (std::size_t i = 0; i < std::size(kCriterionOptions); ++i) {
            std::cout << i + 1 << " — " << kCriterionOptions[i].label << '\n';
        }
        const int choice = ReadOptionNumber(std::size(kCriterionOptions));
        const auto criterion = choice == 0 ? nullptr : kCriterionOptions[choice - 1].read();
        if (criterion) {
            ApplyCriterion(action, *criterion);
        } else {
            std::cout << "Проверьте критерий.\n";
        }
    }

    void Console::ApplyCriterion(Command action, const BookCriterion& criterion) {
        if (action == Command::kRemove) {
            std::cout << "Удалено " << commands_.RemoveMatching(criterion) << '\n';
            return;
        }

        const auto ids = queries_.Select(criterion);
        if (action == Command::kCount || ids.empty()) {
            std::cout << "Найдено " << ids.size() << '\n';
        } else {
            for (int id : ids) {
                PrintLoan(id, *queries_.FindLoan(id));
            }
        }
    }

    void Console::PrintLoan(int id, const Loan& loan) const {
        std::cout
            << id << " | " << queries_.FindBook(loan.book_id)->title << " | "
            << queries_.FindReader(loan.reader_id)->name << " | " << loan.type() << " | " << loan.duration_hours()
            << " ч\n";
    }

}  // namespace lab6
