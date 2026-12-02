#pragma once

#include <cstddef>
#include <string>

namespace lab5 {
    class Student final {
    public:
        Student(std::string name, int group, int grade);
        explicit Student(int grade);
        Student(const Student& other);
        Student& operator=(const Student& other) = default;
        ~Student();

        bool operator<(const Student& other) const;
        bool operator==(const Student& other) const;

        const std::string& name() const noexcept;
        int group() const noexcept;
        int grade() const noexcept;
        static std::size_t live_count() noexcept;

    private:
        std::string name_;
        int group_;
        int grade_;
        static std::size_t live_count_;
    };
}  // namespace lab5
