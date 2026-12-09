#include <iostream>
#include <limits>
#include <string_view>

#include "lab6/console.hpp"
#include "lab6/library.hpp"

constexpr std::string_view kMenu =
    "\n1 — книги\n2 — читатели\n3 — выдачи\n4 — найти выдачи\n"
    "5 — посчитать выдачи по условию\n6 — показать средний срок выдачи\n"
    "7 — показать топ читателей\n8 — удалить выдачи по условию\n0 — выйти\n";

int main() {
    using lab6::Command;

    lab6::Store store;
    lab6::Commands commands{store};
    const lab6::Queries queries{store};
    lab6::Console console{commands, queries};

    std::cout << "Лабораторная № 6. Библиотека. Вариант 4.\n";
    while (!std::cin.eof() && !std::cin.bad()) {
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка ввода. Команда отменена.\n";
            continue;
        }

        int number{};
        std::cout << kMenu << "Команда: ";
        if (!(std::cin >> number)) {
            continue;
        }

        const auto command = static_cast<Command>(number);
        switch (command) {
            case Command::kExit:
                return 0;
            case Command::kBooks:
            case Command::kReaders:
            case Command::kLoans:
                console.Records(command);
                break;
            case Command::kFind:
            case Command::kCount:
            case Command::kRemove:
                console.FilterLoans(command);
                break;
            case Command::kAverage:
                if (const auto average = queries.AverageHours()) {
                    std::cout << "Средний срок " << *average << " ч\n";
                } else {
                    std::cout << "Нет выдач.\n";
                }
                break;
            case Command::kTop: {
                int limit{};
                std::cout << "N > ";
                if (std::cin >> limit && limit > 0) {
                    const auto top = queries.TopReaders(limit);
                    if (top.empty()) {
                        std::cout << "Нет выдач.\n";
                    }
                    for (const auto& row : top) {
                        std::cout << queries.FindReader(row.reader_id)->name << " | выдач " << row.count << '\n';
                    }
                }
                break;
            }
            default:
                std::cout << "Неизвестная команда.\n";
                break;
        }
    }
}
