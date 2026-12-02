#include "lab5/student.hpp"

#include <utility>

namespace lab5 {
    std::size_t Student::live_count_{0};

    Student::Student(std::string name, int group, int grade) : name_{std::move(name)}, group_{group}, grade_{grade} {
        ++live_count_;
    }

    Student::Student(int grade) : Student{"", 0, grade} {}

    Student::Student(const Student& other) : Student{other.name_, other.group_, other.grade_} {}

    Student::~Student() {
        --live_count_;
    }

    bool Student::operator<(const Student& other) const {
        return grade_ < other.grade_;
    }

    bool Student::operator==(const Student& other) const {
        return grade_ == other.grade_;
    }

    int Student::grade() const noexcept {
        return grade_;
    }

    int Student::group() const noexcept {
        return group_;
    }

    std::size_t Student::live_count() noexcept {
        return live_count_;
    }

    const std::string& Student::name() const noexcept {
        return name_;
    }
}  // namespace lab5
