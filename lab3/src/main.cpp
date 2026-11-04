#include <iostream>

#include "lab3/matrix.hpp"

int main() {
    lab3::Matrix2x2Set first_set;
    lab3::Matrix2x2Set second_set;

    while (true) {
        std::cout
            << "\n1. Добавить матрицу\n"
               "2. Удалить матрицу\n"
               "3. Проверить принадлежность\n"
               "4. Показать множества\n"
               "5. Объединение A | B\n"
               "6. Пересечение A & B\n"
               "7. Разность A - B\n"
               "0. Выход\n"
               "Выбор: ";

        int command{};

        if (!(std::cin >> command)) {
            return 1;
        }

        if (command == 0) {
            return 0;
        }

        switch (command) {
            case 1:
            case 2:
            case 3: {
                std::cout << "Множество: 1 — A, 2 — B: ";

                int set_number{};

                if (!(std::cin >> set_number)) {
                    return 1;
                }

                if (set_number != 1 && set_number != 2) {
                    std::cout << "Нет такого множества.\n";
                    break;
                }

                std::cout << "Введите a11 a12 a21 a22: ";

                int a11{};
                int a12{};
                int a21{};
                int a22{};

                if (!(std::cin >> a11 >> a12 >> a21 >> a22)) {
                    return 1;
                }

                const lab3::Matrix2x2 matrix{a11, a12, a21, a22};
                lab3::Matrix2x2Set& selected_set = set_number == 1 ? first_set : second_set;

                if (command == 1) {
                    std::cout << (selected_set.add(matrix) ? "Добавлено.\n" : "Такая матрица уже есть.\n");
                } else if (command == 2) {
                    std::cout << (selected_set.remove(matrix) ? "Удалено.\n" : "Матрица не найдена.\n");
                } else {
                    std::cout << (selected_set(matrix) ? "Матрица есть.\n" : "Матрицы нет.\n");
                }

                break;
            }

            case 4: {
                std::cout << "A = " << first_set << '\n';
                std::cout << "size=" << first_set.size() << ", capacity=" << first_set.capacity() << '\n';

                std::cout << "B = " << second_set << '\n';
                std::cout << "size=" << second_set.size() << ", capacity=" << second_set.capacity() << '\n';

                break;
            }

            case 5: {
                std::cout << "A | B = " << (first_set | second_set) << '\n';
                break;
            }

            case 6: {
                std::cout << "A & B = " << (first_set & second_set) << '\n';
                break;
            }

            case 7: {
                std::cout << "A - B = " << (first_set - second_set) << '\n';
                break;
            }

            default: {
                std::cout << "Неизвестная команда.\n";
                break;
            }
        }
    }
}
