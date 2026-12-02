#include "lab5/selection.hpp"

#include <stdexcept>
#include <utility>

namespace lab5 {
    Selection::Selection(const Selection& other)
        : data_{other.capacity_ == 0 ? nullptr : std::make_unique<Entry[]>(other.capacity_)},
          size_{other.size_},
          capacity_{other.capacity_} {
        for (std::size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    Selection::Selection(Selection&& other) noexcept
        : data_{std::move(other.data_)}, size_{other.size_}, capacity_{other.capacity_} {
        other.size_ = 0;
        other.capacity_ = 0;
    }

    Selection& Selection::operator=(const Selection& other) {
        if (this != &other) {
            Selection temp{other};
            *this = std::move(temp);
        }
        return *this;
    }

    Selection& Selection::operator=(Selection&& other) noexcept {
        if (this != &other) {
            data_ = std::move(other.data_);
            size_ = other.size_;
            capacity_ = other.capacity_;

            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }

    Selection::~Selection() = default;

    void Selection::Add(Entry entry) {
        if (size_ == capacity_) {
            const std::size_t new_capacity = (capacity_ == 0) ? kInitialCapacity : capacity_ * 2;
            auto data = std::make_unique<Entry[]>(new_capacity);
            for (std::size_t i = 0; i < size_; ++i) {
                data[i] = std::move(data_[i]);
            }
            data_ = std::move(data);
            capacity_ = new_capacity;
        }
        data_[size_] = std::move(entry);
        ++size_;
    }

    Selection::Entry Selection::operator[](std::size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Нет записи с таким индексом");
        }
        return data_[index];
    }

    std::size_t Selection::size() const noexcept {
        return size_;
    }

    std::size_t Selection::capacity() const noexcept {
        return capacity_;
    }

    bool Selection::empty() const noexcept {
        return size_ == 0;
    }
}  // namespace lab5
