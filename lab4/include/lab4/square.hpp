#pragma once
#include "figure.hpp"

namespace figure {
    class Square final : public Figure {
    public:
        using Vertices = Point[4];

        Square();
        explicit Square(const Vertices& points);

        double side() const noexcept;
        Figure* clone() const override;

    private:
        const char* Name() const noexcept override;
        bool Accepts(const Point* points) const noexcept override;
    };
}  // namespace figure
