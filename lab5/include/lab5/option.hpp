#pragma once

namespace lab5 {
    class Student;

    class Option {
    public:
        virtual ~Option();
        virtual bool Matches(const Student& student) const = 0;
    };

    class GradeOption final : public Option {
    public:
        GradeOption(int low, int high);
        bool Matches(const Student& student) const override;

    private:
        int low_;
        int high_;
    };

    class AllOption final : public Option {
    public:
        bool Matches(const Student&) const override;
    };
}  // namespace lab5
