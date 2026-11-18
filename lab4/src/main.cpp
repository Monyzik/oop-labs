#include <iostream>

#include "figure_collection.hpp"
#include "pentagon.hpp"
#include "square.hpp"
#include "triangle.hpp"

int main() {
    figure::Triangle triangle;
    figure::Square square;
    figure::Pentagon pentagon;
    figure::Figure* input_figures[]{&triangle, &square, &pentagon};
    figure::FigureCollection figures;

    std::cout << "1 — Triangle, 2 — Square, 3 — Pentagon, 0 — завершить ввод\n" << std::boolalpha;

    int type{};
    while (true) {
        std::cout << "Тип фигуры (0 — завершить ввод): ";
        if (!(std::cin >> type) || type == 0) {
            break;
        }
        if (type < 1 || type > 3) {
            std::cout << "Неизвестный тип.\n";
            continue;
        }

        figure::Figure& input = *input_figures[type - 1];
        std::cout << "Введите пары x y в порядке обхода вершин: ";
        if (!(std::cin >> input)) {
            std::cerr << "Некорректные координаты.\n";
            return 1;
        }
        figures.add(input);

        const figure::Figure& current = figures[figures.size() - 1];
        std::cout << current << '\n';

        if (const auto* value = dynamic_cast<const figure::Triangle*>(&current)) {
            std::cout << "isEquilateral() = " << value->isEquilateral() << '\n';
        } else if (const auto* value = dynamic_cast<const figure::Square*>(&current)) {
            std::cout << "side() = " << value->side() << '\n';
        } else if (const auto* value = dynamic_cast<const figure::Pentagon*>(&current)) {
            std::cout << "isRegular() = " << value->isRegular() << '\n';
        }
    }

    if (!std::cin && !std::cin.eof()) {
        std::cerr << "Ожидался номер типа.\n";
        return 1;
    }

    std::cout << "Суммарная площадь: " << figures.totalMetric() << '\n';
}
