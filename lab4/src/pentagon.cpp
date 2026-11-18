#include "pentagon.hpp"

namespace figure {
    Pentagon::Pentagon() : Pentagon({{0, 0}, {2, 0}, {3, 1}, {1, 3}, {0, 2}}) {}

    Pentagon::Pentagon(const Vertices& points) : Figure(points, 5) {}

    bool Pentagon::isRegular() const noexcept {
        return RegularPolygon(points(), 5, kEps);
    }

    Figure* Pentagon::clone() const {
        return new Pentagon(*this);
    }

    const char* Pentagon::Name() const noexcept {
        return "Pentagon";
    }
}  // namespace figure
