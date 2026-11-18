#pragma once
#include "figure.hpp"

namespace figure {
    class Pentagon : public Figure {
    public:
        using Vertices = Point[5];

        Pentagon();
        explicit Pentagon(const Vertices& points);

        bool isRegular() const noexcept;
        Figure* clone() const override;

    private:
        const char* Name() const noexcept override;
    };
}  // namespace figure
