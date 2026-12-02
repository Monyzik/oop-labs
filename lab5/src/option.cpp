#include "lab5/option.hpp"

#include "lab5/student.hpp"

namespace lab5 {
    Option::~Option() = default;

    GradeOption::GradeOption(int low, int high) : low_{low}, high_{high} {}

    bool GradeOption::Matches(const Student& student) const {
        return low_ <= student.grade() and student.grade() < high_;
    }

    bool AllOption::Matches(const Student&) const {
        return true;
    }
}  // namespace lab5
