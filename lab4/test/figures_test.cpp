#include <cmath>
#include <cstddef>
#include <numbers>
#include <sstream>
#include <stdexcept>

#include <gtest/gtest.h>

#include "figure_collection.hpp"
#include "pentagon.hpp"
#include "square.hpp"
#include "triangle.hpp"

namespace figure {
    TEST(FiguresTest, TriangleAreaAndCenter) {
        const Triangle triangle;
        const Point center = triangle.center();
        EXPECT_DOUBLE_EQ(triangle.metric(), 6.0);
        EXPECT_DOUBLE_EQ(center.x, 2.0);
        EXPECT_DOUBLE_EQ(center.y, 1.0);
    }

    TEST(FiguresTest, SquareAreaAndSide) {
        const Square square{{{0, 0}, {2, 2}, {0, 4}, {-2, 2}}};
        EXPECT_DOUBLE_EQ(square.metric(), 8.0);
        EXPECT_DOUBLE_EQ(square.side(), std::sqrt(8.0));
    }

    TEST(FiguresTest, ConcavePentagonArea) {
        const Pentagon pentagon{{{0, 0}, {4, 0}, {4, 4}, {2, 2}, {0, 4}}};
        EXPECT_DOUBLE_EQ(pentagon.metric(), 12.0);
    }

    TEST(FiguresTest, TriangleIsEquilateral) {
        const Triangle equilateral{{{0, 0}, {2, 0}, {1, std::sqrt(3.0)}}};
        EXPECT_TRUE(equilateral.isEquilateral());
        EXPECT_FALSE(Triangle{}.isEquilateral());
    }

    TEST(FiguresTest, PentagonIsRegular) {
        Point vertices[5]{};
        for (std::size_t i = 0; i < 5; ++i) {
            const double angle = 2.0 * std::numbers::pi * i / 5;
            vertices[i] = {std::cos(angle), std::sin(angle)};
        }
        const Pentagon regular{vertices};
        EXPECT_TRUE(regular.isRegular());
        EXPECT_FALSE(Pentagon{}.isRegular());
    }

    TEST(FiguresTest, StreamOutput) {
        const Triangle triangle;
        const Figure& figure = triangle;
        std::ostringstream out;
        out << figure;
        EXPECT_EQ(out.str(), "Triangle: 0 0 4 0 2 3 | center: 2 1 | area: 6");
    }

    TEST(FiguresTest, ReadsCoordinatesAndRejectsZeroSize) {
        Square square;
        Figure& figure = square;
        std::istringstream in{"0 0 3 0 3 3 0 3"};
        ASSERT_TRUE(in >> figure);
        EXPECT_DOUBLE_EQ(figure.metric(), 9.0);

        std::istringstream zero_size{"0 0 0 0 0 0 0 0"};
        EXPECT_FALSE(zero_size >> figure);
        EXPECT_DOUBLE_EQ(figure.metric(), 9.0);
    }

    TEST(FiguresTest, EqualityAndDoubleConversionUseArea) {
        const Triangle triangle{{{0, 0}, {2, 0}, {0, 1.0000005}}};
        const Square square;
        const Figure& first = triangle;
        const Figure& second = square;

        EXPECT_TRUE(first == second);
        EXPECT_FALSE(first == Pentagon{});
        EXPECT_DOUBLE_EQ(static_cast<double>(second), 1.0);
    }

    TEST(FigureCollectionTest, EmptyCollection) {
        FigureCollection figures;
        EXPECT_EQ(figures.size(), 0u);
        EXPECT_DOUBLE_EQ(figures.totalMetric(), 0.0);
        EXPECT_THROW(figures[0], std::out_of_range);
    }

    TEST(FigureCollectionTest, TotalAreaAndDynamicCast) {
        FigureCollection figures;
        figures.add(Triangle{});
        figures.add(Square{});
        figures.add(Pentagon{});

        ASSERT_EQ(figures.size(), 3u);
        EXPECT_DOUBLE_EQ(figures.totalMetric(), 13.0);
        const Figure* figure = &figures[1];
        EXPECT_NE(dynamic_cast<const Square*>(figure), nullptr);
        EXPECT_EQ(dynamic_cast<const Triangle*>(figure), nullptr);
    }
}  // namespace figure
