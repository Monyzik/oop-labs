#include "figure_collection.hpp"

#include <stdexcept>

namespace figure {
    constexpr std::size_t kInitialCapacity = 4;

    FigureCollection::FigureCollection(const FigureCollection& other) : FigureCollection() {
        for (std::size_t i = 0; i < other.size_; ++i) {
            add(*other.data_[i]);
        }
    }

    FigureCollection::FigureCollection(FigureCollection&& other) noexcept {
        Swap(other);
    }

    FigureCollection::~FigureCollection() {
        for (std::size_t i = 0; i < size_; ++i) {
            delete data_[i];
        }
        delete[] data_;
    }

    FigureCollection& FigureCollection::operator=(const FigureCollection& other) {
        if (this != &other) {
            FigureCollection temp(other);
            Swap(temp);
        }
        return *this;
    }

    FigureCollection& FigureCollection::operator=(FigureCollection&& other) noexcept {
        if (this != &other) {
            FigureCollection moved{std::move(other)};
            Swap(moved);
        }
        return *this;
    }

    void FigureCollection::add(const Figure& figure) {
        if (size_ == capacity_) {
            Grow();
        }
        data_[size_] = figure.clone();
        ++size_;
    }

    bool FigureCollection::remove(std::size_t index) {
        if (index >= size_) {
            return false;
        }
        delete data_[index];
        for (std::size_t i = index; i < size_ - 1; i++) {
            data_[i] = data_[i + 1];
        }
        --size_;
        data_[size_] = nullptr;
        return true;
    }

    std::size_t FigureCollection::size() const noexcept {
        return size_;
    }

    Figure& FigureCollection::operator[](std::size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Нет фигуры с таким индексом");
        }
        return *data_[index];
    }

    const Figure& FigureCollection::operator[](std::size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Нет фигуры с таким индексом");
        }
        return *data_[index];
    }

    double FigureCollection::totalMetric() const noexcept {
        double total = 0.0;
        for (std::size_t i = 0; i < size_; i++) {
            total += data_[i]->metric();
        }
        return total;
    }

    void FigureCollection::Grow() {
        const std::size_t new_capacity = capacity_ == 0 ? kInitialCapacity : capacity_ * 2;
        Figure** new_data = new Figure*[new_capacity];
        for (std::size_t i = 0; i < size_; i++) {
            new_data[i] = data_[i];
        }
        delete[] data_;
        data_ = new_data;
        capacity_ = new_capacity;
    }

    void FigureCollection::Swap(FigureCollection& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }
}  // namespace figure
