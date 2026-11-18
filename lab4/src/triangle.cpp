#include "triangle.hpp"

namespace figure {
    Triangle::Triangle() : Triangle({{0, 0}, {4, 0}, {2, 3}}) {}

    Triangle::Triangle(const Vertices& points) : Figure(points, 3) {}

    bool Triangle::isEquilateral() const noexcept {
        return EqualsSides(points(), 3, kEps);
    }

    Figure* Triangle::clone() const {
        return new Triangle(*this);
    }

    const char* Triangle::Name() const noexcept {
        return "Triangle";
    }
}  // namespace figure
