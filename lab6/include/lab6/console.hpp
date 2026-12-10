#pragma once

#include "lab6/library.hpp"

namespace lab6 {
    enum class Command { kExit, kBooks, kReaders, kLoans, kFind, kCount, kAverage, kTop, kRemove };

    class Console final {
    public:
        Console(Commands& commands, const Queries& queries);

        void Records(Command table);
        void FilterLoans(Command action);

    private:
        void ApplyCriterion(Command action, const BookCriterion& criterion);
        void PrintLoan(int id, const Loan& loan) const;

        Commands& commands_;
        const Queries& queries_;
    };
}  // namespace lab6
