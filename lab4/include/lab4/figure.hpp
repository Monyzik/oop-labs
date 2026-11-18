#pragma once
#include <iosfwd>

#include "point.hpp"

namespace figure {
    class Figure {
    public:
        virtual ~Figure() = default;

        virtual double metric() const noexcept;
        virtual Point center() const noexcept;

        virtual Figure* clone() const = 0;

        explicit operator double() const noexcept;
        bool operator==(const Figure& other) const noexcept;

        friend std::ostream& operator<<(std::ostream& out, const Figure& figure);
        friend std::istream& operator>>(std::istream& in, Figure& figure);

    protected:
        Figure(const Point* points, std::size_t count);
        Figure(const Figure& other) = default;
        Figure& operator=(const Figure& other) = default;

        const Point* points() const noexcept;

        static constexpr double kEps = 1e-6;
        static bool EqualsSides(const Point* points, std::size_t count, double eps) noexcept;
        static bool RegularPolygon(const Point* points, std::size_t count, double side_eps);

    private:
        virtual const char* Name() const noexcept = 0;
        virtual bool Accepts(const Point* points) const noexcept;

        virtual void Read(std::istream& in);
        virtual void Print(std::ostream& out) const;

        static constexpr std::size_t kMaxPoints = 5;
        Point points_[kMaxPoints];
        std::size_t count_;
    };
}  // namespace figure
