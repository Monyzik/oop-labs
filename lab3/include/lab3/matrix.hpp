#pragma once
#include <cstddef>
#include <iosfwd>

namespace lab3 {
    class Matrix2x2 {
    public:
        Matrix2x2();
        Matrix2x2(int a11, int a12, int a21, int a22);

        bool operator==(const Matrix2x2&) const;

        friend std::ostream& operator<<(std::ostream& out, const Matrix2x2& m);

    private:
        int value_[2][2]{};
    };

    class Matrix2x2Set {
    public:
        Matrix2x2Set();
        Matrix2x2Set(const Matrix2x2Set& other);
        Matrix2x2Set(Matrix2x2Set&& other) noexcept;
        ~Matrix2x2Set();

        Matrix2x2Set& operator=(const Matrix2x2Set& other);
        Matrix2x2Set& operator=(Matrix2x2Set&& other) noexcept;

        bool add(const Matrix2x2& matrix);
        bool remove(const Matrix2x2& matrix);
        bool contains(const Matrix2x2& matrix) const noexcept;
        bool operator()(const Matrix2x2& matrix) const noexcept;

        std::size_t size() const noexcept;
        std::size_t capacity() const noexcept;
        bool empty() const noexcept;

        Matrix2x2Set& operator+=(const Matrix2x2& other);
        Matrix2x2Set& operator-=(const Matrix2x2& other);

        Matrix2x2Set operator|(const Matrix2x2Set& other) const;
        Matrix2x2Set operator&(const Matrix2x2Set& other) const;
        Matrix2x2Set operator-(const Matrix2x2Set& other) const;

        bool operator==(const Matrix2x2Set& other) const noexcept;
        bool operator!=(const Matrix2x2Set& other) const noexcept;

        friend std::ostream& operator<<(std::ostream& out, const Matrix2x2Set& set);

    private:
        void Grow();
        void Swap(Matrix2x2Set& other) noexcept;

        Matrix2x2* data_{nullptr};
        std::size_t size_{0};
        std::size_t capacity_{0};
    };
}  // namespace lab3
