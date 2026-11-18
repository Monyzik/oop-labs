#pragma once
#include "figure.hpp"

namespace figure {
    class Triangle final : public Figure {
    public:
        using Vertices = Point[3];

        Triangle();
        explicit Triangle(const Vertices& points);

        bool isEquilateral() const noexcept;
        Figure* clone() const override;

    private:
        const char* Name() const noexcept override;
    };
}  // namespace figure
