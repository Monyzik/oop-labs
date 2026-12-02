#pragma once

#include <cstddef>
#include <memory>

namespace lab5 {
    class Student;

    class Selection final {
    public:
        using Entry = std::weak_ptr<const Student>;

        Selection() = default;
        Selection(const Selection& other);
        Selection(Selection&& other) noexcept;
        Selection& operator=(const Selection& other);
        Selection& operator=(Selection&& other) noexcept;
        ~Selection();

        void Add(Entry entry);
        Entry operator[](std::size_t index) const;
        std::size_t size() const noexcept;
        std::size_t capacity() const noexcept;
        bool empty() const noexcept;

    private:
        static constexpr std::size_t kInitialCapacity{4};
        std::unique_ptr<Entry[]> data_;
        std::size_t size_{0};
        std::size_t capacity_{0};
    };
}  // namespace lab5
