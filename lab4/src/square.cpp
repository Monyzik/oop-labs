#include "square.hpp"

#include <stdexcept>

namespace figure {
    Square::Square() : Square({{0, 0}, {1, 0}, {1, 1}, {0, 1}}) {}

    Square::Square(const Vertices& points) : Figure(points, 4) {
        if (!Accepts(points)) {
            throw std::invalid_argument("Вершины не образуют квадрат");
        }
    }

    double Square::side() const noexcept {
        return points()[0].distance(points()[1]);
    }

    Figure* Square::clone() const {
        return new Square(*this);
    }

    const char* Square::Name() const noexcept {
        return "Square";
    }

    bool Square::Accepts(const Point* points) const noexcept {
        const double side_length = points[0].distance(points[1]);
        return RegularPolygon(points, 4, kEps * side_length);
    }
}  // namespace figure
