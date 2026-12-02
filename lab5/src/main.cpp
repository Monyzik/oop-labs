#include <cstddef>
#include <iostream>
#include <string>
#include <utility>

#include "lab5/option.hpp"
#include "lab5/selection.hpp"
#include "lab5/student.hpp"
#include "lab5/student_tree.hpp"

namespace {
    void PrintSelection(const lab5::Selection& selection) {
        std::cout << "Позиций: " << selection.size() << '\n';

        for (std::size_t i = 0; i < selection.size(); ++i) {
            if (const auto student = selection[i].lock()) {
                std::cout << student->name() << ' ' << student->group() << ' ' << student->grade() << '\n';
            } else {
                std::cout << "[запись удалена]\n";
            }
        }
    }
}  // namespace

int main() {
    lab5::StudentTree tree;
    lab5::Selection selection;

    while (true) {
        std::cout
            << "\n1 — добавить студента\n"
               "2 — показать всех студентов\n"
               "3 — сделать выборку по баллам [l, r)\n"
               "4 — удалить студента по баллу\n"
               "0 — выйти\n"
               "Команда: ";

        int command{};
        if (!(std::cin >> command) or command == 0) {
            break;
        }

        switch (command) {
            case 1: {
                std::string name;
                int group{};
                int grade{};

                std::cout << "Введи фамилию, группу и балл через пробел: ";
                if (!(std::cin >> name >> group >> grade)) {
                    std::cerr << "Ожидались фамилия, номер группы и целый балл.\n";
                    return 1;
                }

                if (tree.Insert({std::move(name), group, grade})) {
                    std::cout << "Студент добавлен.\n";
                } else {
                    std::cout << "Студент с таким баллом уже есть.\n";
                }
                break;
            }
            case 2:
                PrintSelection(tree.Select(lab5::AllOption{}));
                break;
            case 3: {
                int low{};
                int high{};

                std::cout << "Введи левую и правую границы через пробел: ";
                if (!(std::cin >> low >> high)) {
                    std::cerr << "Ожидались две целые границы.\n";
                    return 1;
                }

                selection = tree.Select(lab5::GradeOption{low, high});
                PrintSelection(selection);
                break;
            }
            case 4: {
                int grade{};

                std::cout << "Балл для удаления: ";
                if (!(std::cin >> grade)) {
                    std::cerr << "Ожидался целый балл.\n";
                    return 1;
                }

                if (tree.Erase(lab5::Student{grade})) {
                    std::cout << "Студент удалён. Последняя выборка:\n";
                    PrintSelection(selection);
                } else {
                    std::cout << "Студент с таким баллом не найден.\n";
                }
                break;
            }
            default:
                std::cout << "Неизвестная команда.\n";
                break;
        }
    }
}
