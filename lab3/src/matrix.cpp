#include "lab3/matrix.hpp"

#include <cstddef>
#include <ostream>
#include <utility>

namespace lab3 {
    constexpr std::size_t kCapacityStep = 4;

    Matrix2x2::Matrix2x2() = default;

    Matrix2x2::Matrix2x2(int a11, int a12, int a21, int a22) : value_{{a11, a12}, {a21, a22}} {}

    bool Matrix2x2::operator==(const Matrix2x2& other) const {
        for (std::size_t i = 0; i < 2; i++) {
            for (std::size_t j = 0; j < 2; j++) {
                if (value_[i][j] != other.value_[i][j]) {
                    return false;
                }
            }
        }
        return true;
    }

    std::ostream& operator<<(std::ostream& out, const Matrix2x2& matrix) {
        out << "[[" << matrix.value_[0][0] << ", " << matrix.value_[0][1] << "], [" << matrix.value_[1][0] << ", "
            << matrix.value_[1][1] << "]]";
        return out;
    }

    Matrix2x2Set::Matrix2x2Set() = default;

    Matrix2x2Set::Matrix2x2Set(const Matrix2x2Set& other)
        : data_(other.capacity_ == 0 ? nullptr : new Matrix2x2[other.capacity_]),
          size_(other.size_),
          capacity_(other.capacity_) {
        for (std::size_t i = 0; i < size_; i++) {
            data_[i] = other.data_[i];
        }
    }

    Matrix2x2Set::Matrix2x2Set(Matrix2x2Set&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    Matrix2x2Set::~Matrix2x2Set() {
        delete[] data_;
    }

    Matrix2x2Set& Matrix2x2Set::operator=(const Matrix2x2Set& other) {
        if (this != &other) {
            Matrix2x2Set copy{other};
            Swap(copy);
        }
        return *this;
    }

    Matrix2x2Set& Matrix2x2Set::operator=(Matrix2x2Set&& other) noexcept {
        if (this != &other) {
            delete[] data_;

            data_ = other.data_;
            size_ = other.size_;
            capacity_ = other.capacity_;

            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }

    void Matrix2x2Set::Swap(Matrix2x2Set& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

    void Matrix2x2Set::Grow() {
        const std::size_t new_capacity{capacity_ + kCapacityStep};
        Matrix2x2* const new_data{new Matrix2x2[new_capacity]};
        for (std::size_t i = 0; i < size_; i++) {
            new_data[i] = data_[i];
        }
        delete[] data_;
        data_ = new_data;
        capacity_ = new_capacity;
    }

    bool Matrix2x2Set::add(const Matrix2x2& matrix) {
        if (contains(matrix)) {
            return false;
        }
        if (size_ == capacity_) {
            Grow();
        }
        data_[size_] = matrix;
        size_++;
        return true;
    }

    bool Matrix2x2Set::remove(const Matrix2x2& matrix) {
        for (std::size_t i = 0; i < size_; i++) {
            if (data_[i] == matrix) {
                data_[i] = data_[size_ - 1];
                size_--;
                return true;
            }
        }
        return false;
    }

    bool Matrix2x2Set::contains(const Matrix2x2& matrix) const noexcept {
        for (std::size_t i = 0; i < size_; i++) {
            if (data_[i] == matrix) {
                return true;
            }
        }
        return false;
    }

    bool Matrix2x2Set::operator()(const Matrix2x2& matrix) const noexcept {
        return contains(matrix);
    }

    std::size_t Matrix2x2Set::capacity() const noexcept {
        return capacity_;
    }

    std::size_t Matrix2x2Set::size() const noexcept {
        return size_;
    }

    bool Matrix2x2Set::empty() const noexcept {
        return size_ == 0;
    }

    Matrix2x2Set& Matrix2x2Set::operator+=(const Matrix2x2& other) {
        add(other);
        return *this;
    }

    Matrix2x2Set& Matrix2x2Set::operator-=(const Matrix2x2& other) {
        remove(other);
        return *this;
    }

    Matrix2x2Set Matrix2x2Set::operator|(const Matrix2x2Set& other) const {
        Matrix2x2Set result{*this};
        for (std::size_t i = 0; i < other.size_; i++) {
            result.add(other.data_[i]);
        }
        return result;
    }

    Matrix2x2Set Matrix2x2Set::operator&(const Matrix2x2Set& other) const {
        Matrix2x2Set result;
        for (std::size_t i = 0; i < size_; i++) {
            if (other.contains(data_[i])) {
                result.add(data_[i]);
            }
        }
        return result;
    }

    Matrix2x2Set Matrix2x2Set::operator-(const Matrix2x2Set& other) const {
        Matrix2x2Set result;
        for (std::size_t i = 0; i < size_; i++) {
            if (!other.contains(data_[i])) {
                result.add(data_[i]);
            }
        }
        return result;
    }

    bool Matrix2x2Set::operator==(const Matrix2x2Set& other) const noexcept {
        if (size_ != other.size_) {
            return false;
        }
        for (std::size_t i = 0; i < size_; i++) {
            if (!other.contains(data_[i])) {
                return false;
            }
        }
        return true;
    }

    bool Matrix2x2Set::operator!=(const Matrix2x2Set& other) const noexcept {
        return !(*this == other);
    }

    std::ostream& operator<<(std::ostream& out, const Matrix2x2Set& set) {
        out << "{";
        for (std::size_t i = 0; i < set.size_; i++) {
            out << set.data_[i];
            if (i + 1 < set.size_) {
                out << ", ";
            }
        }
        out << "}";
        return out;
    }
}  // namespace lab3
