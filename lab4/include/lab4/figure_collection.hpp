#pragma once
#include "figure.hpp"

namespace figure {
    class FigureCollection {
    public:
        FigureCollection() = default;
        FigureCollection(const FigureCollection& other);
        FigureCollection(FigureCollection&& other) noexcept;
        ~FigureCollection();

        FigureCollection& operator=(const FigureCollection& other);
        FigureCollection& operator=(FigureCollection&& other) noexcept;

        void add(const Figure& figure);
        bool remove(std::size_t index);
        std::size_t size() const noexcept;
        double totalMetric() const noexcept;

        const Figure& operator[](std::size_t index) const;
        Figure& operator[](std::size_t index);

    private:
        void Grow();
        void Swap(FigureCollection& other) noexcept;

        Figure** data_{nullptr};
        std::size_t size_{0};
        std::size_t capacity_{0};
    };
}  // namespace figure
