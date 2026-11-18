#include "figure.hpp"

#include <iostream>
#include <limits>
#include <numbers>
#include <sstream>

namespace figure {
    double Area(const Point* points, std::size_t count) noexcept {
        const Point origin = points[0];
        double twice_area{0.0};

        for (std::size_t i = 1; i + 1 < count; i++) {
            const Point first = points[i] - origin;
            twice_area += first.cross(points[i + 1] - origin);
        }
        return std::abs(twice_area) / 2.;
    }

    int Orientation(Point a, Point b, Point c) noexcept {
        const double cross = (b - a).cross(c - a);
        return (cross > 0) - (cross < 0);
    }

    bool Overlap(double a, double b, double c, double d) noexcept {
        return std::max(std::min(a, b), std::min(c, d)) <= std::min(std::max(a, b), std::max(c, d));
    }

    bool Intersects(Point a, Point b, Point c, Point d) noexcept {
        return Overlap(a.x, b.x, c.x, d.x) and Overlap(a.y, b.y, c.y, d.y) &&
               Orientation(a, b, c) * Orientation(a, b, d) <= 0 and Orientation(c, d, a) * Orientation(c, d, b) <= 0;
    }

    bool IsValidPolygon(const Point* points, std::size_t count) noexcept {
        for (std::size_t i = 0; i < count; ++i) {
            if (!std::isfinite(points[i].x) || !std::isfinite(points[i].y)) {
                return false;
            }
        }

        for (std::size_t i = 0; i < count; ++i) {
            const Point a = points[i];
            const Point b = points[(i + 1) % count];
            const double turn = (b - a).cross(points[(i + 2) % count] - a);
            if (turn == 0.0 or !std::isfinite(turn) or !std::isfinite(a.distance(b))) {
                return false;
            }

            for (std::size_t j = i + 2; j < count; ++j) {
                if (i == 0 && j == count - 1) {
                    continue;
                }
                if (Intersects(a, b, points[j], points[(j + 1) % count])) {
                    return false;
                }
            }
        }

        const double area = Area(points, count);
        return area > 0.0 and std::isfinite(area);
    }

    double TurnAngle(Point a, Point b, Point c) noexcept {
        const Point first = b - a;
        const Point second = c - b;
        const double angle = std::atan2(second.y, second.x) - std::atan2(first.y, first.x);
        return std::remainder(angle, 2.0 * std::numbers::pi);
    }

    bool ReadLabel(std::istream& in, const char* label) {
        in >> std::ws;
        for (; *label != '\0'; ++label) {
            if (in.get() != *label) {
                return false;
            }
        }
        return true;
    }

    bool Figure::EqualsSides(const Point* points, std::size_t count, double eps) noexcept {
        const double side = points[0].distance(points[1]);
        for (std::size_t i = 1; i < count; i++) {
            if (std::abs(points[i].distance(points[(i + 1) % count]) - side) > eps) {
                return false;
            }
        }
        return true;
    }

    bool Figure::RegularPolygon(const Point* points, std::size_t count, double side_eps) {
        if (!EqualsSides(points, count, side_eps)) {
            return false;
        }
        const double figure_angle = TurnAngle(points[0], points[1], points[2]);
        for (std::size_t i = 1; i < count; i++) {
            const double angle = TurnAngle(points[i], points[(i + 1) % count], points[(i + 2) % count]);
            if (std::abs(angle - figure_angle) > kEps) {
                return false;
            }
        }
        return true;
    }

    Figure::Figure(const Point* points, std::size_t count) : count_(count) {
        if (points == nullptr or count < 3 or count > kMaxPoints or !IsValidPolygon(points, count)) {
            throw std::invalid_argument("Некорректные вершины многоугольника");
        }
        for (std::size_t i = 0; i < count; ++i) {
            points_[i] = points[i];
        }
    }

    double Figure::metric() const noexcept {
        return Area(points_, count_);
    }

    Point Figure::center() const noexcept {
        Point center{0.0, 0.0};
        for (std::size_t i = 0; i < count_; ++i) {
            center.x += points_[i].x / static_cast<double>(count_);
            center.y += points_[i].y / static_cast<double>(count_);
        }
        return center;
    }

    const Point* Figure::points() const noexcept {
        return points_;
    }

    bool Figure::Accepts(const Point* points) const noexcept {
        return true;
    }

    Figure::operator double() const noexcept {
        return metric();
    }

    bool Figure::operator==(const Figure& other) const noexcept {
        return std::abs(metric() - other.metric()) <= kEps;
    }

    std::ostream& operator<<(std::ostream& out, const Figure& figure) {
        figure.Print(out);
        return out;
    }

    std::istream& operator>>(std::istream& in, Figure& figure) {
        figure.Read(in);
        return in;
    }

    void Figure::Print(std::ostream& out) const {
        const auto old_precision = out.precision(std::numeric_limits<double>::max_digits10);

        out << Name() << ':';
        for (std::size_t i = 0; i < count_; ++i) {
            out << ' ' << points_[i].x << ' ' << points_[i].y;
        }

        const Point middle = center();
        out << " | center: " << middle.x << ' ' << middle.y << " | area: " << metric();
        out.precision(old_precision);
    }

    void Figure::Read(std::istream& in) {
        in >> std::ws;
        const char* name = Name();
        const bool formatted = (in.peek() == name[0]);

        if (formatted && (!ReadLabel(in, name) || !ReadLabel(in, ":"))) {
            in.setstate(std::ios::failbit);
            return;
        }

        Point candidate[kMaxPoints]{};
        for (std::size_t i = 0; i < count_; ++i) {
            if (!(in >> candidate[i].x >> candidate[i].y)) {
                return;
            }
        }

        if (!IsValidPolygon(candidate, count_) || !Accepts(candidate)) {
            in.setstate(std::ios::failbit);
            return;
        }

        if (formatted) {
            in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        for (std::size_t i = 0; i < count_; ++i) {
            points_[i] = candidate[i];
        }
    }
}  // namespace figure
