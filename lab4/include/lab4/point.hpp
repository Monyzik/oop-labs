#pragma once
#include <cmath>

namespace figure {
    struct Point {
        double x{};
        double y{};

        constexpr Point operator-(const Point& other) const noexcept {
            return {.x = x - other.x, .y = y - other.y};
        }

        constexpr double cross(const Point& other) const noexcept {
            return x * other.y - y * other.x;
        }

        double distance(const Point& other) const noexcept {
            auto [x, y] = *this - other;
            return std::hypot(x, y);
        }
    };
}  // namespace figure
