#pragma once

#include <cstddef>
#include <memory>

#include "lab5/selection.hpp"

namespace lab5 {
    class Option;
    class Student;

    class StudentTree final {
    public:
        StudentTree();
        StudentTree(StudentTree&& other) noexcept;
        StudentTree& operator=(StudentTree&& other) noexcept;
        ~StudentTree();

        bool Insert(const Student& student);
        Selection::Entry Find(const Student& key) const;
        bool Erase(const Student& key);
        std::size_t size() const noexcept;
        std::size_t height() const noexcept;
        Selection Select(const Option& option) const;
        Selection TraverseReverse() const;

    private:
        struct Node;

        static std::unique_ptr<Node>& FindLink(std::unique_ptr<Node>& link, const Student& key);
        static std::size_t Height(const Node* node) noexcept;
        static void Collect(const Node* node, const Option* option, bool reverse, Selection& result);

        std::unique_ptr<Node> root_;
        std::size_t size_{0};
    };
}  // namespace lab5
