#include "lab5/student_tree.hpp"

#include <algorithm>
#include <utility>

#include "lab5/option.hpp"
#include "lab5/student.hpp"

namespace lab5 {
    struct StudentTree::Node final {
        explicit Node(const Student& student) : record_{std::make_shared<const Student>(student)} {}

        std::shared_ptr<const Student> record_;
        std::unique_ptr<Node> left_;
        std::unique_ptr<Node> right_;
    };

    StudentTree::StudentTree() = default;

    StudentTree::StudentTree(StudentTree&& other) noexcept : root_{std::move(other.root_)}, size_{other.size_} {
        other.size_ = 0;
    }

    StudentTree& StudentTree::operator=(StudentTree&& other) noexcept {
        if (this != &other) {
            root_ = std::move(other.root_);
            size_ = other.size_;
            other.size_ = 0;
        }
        return *this;
    }

    StudentTree::~StudentTree() = default;

    bool StudentTree::Insert(const Student& student) {
        auto& link = FindLink(root_, student);
        if (link) {
            return false;
        }
        link = std::make_unique<Node>(student);
        ++size_;
        return true;
    }

    Selection::Entry StudentTree::Find(const Student& key) const {
        const Node* node = root_.get();
        while (node and key != *node->record_) {
            if (key < *node->record_) {
                node = node->left_.get();
            } else {
                node = node->right_.get();
            }
        }
        if (node) {
            return node->record_;
        }
        return {};
    }

    bool StudentTree::Erase(const Student& key) {
        auto& link = FindLink(root_, key);
        if (!link) {
            return false;
        }
        if (link->left_ and link->right_) {
            auto* next = &link->right_;
            while ((*next)->left_) {
                next = &(*next)->left_;
            }
            auto successor = std::move(*next);
            link->record_ = std::move(successor->record_);
            *next = std::move(successor->right_);
        } else {
            auto removed = std::move(link);
            link = removed->left_ ? std::move(removed->left_) : std::move(removed->right_);
        }
        --size_;
        return true;
    }

    std::size_t StudentTree::size() const noexcept {
        return size_;
    }

    std::size_t StudentTree::height() const noexcept {
        return Height(root_.get());
    }

    Selection StudentTree::Select(const Option& option) const {
        Selection result;
        Collect(root_.get(), &option, false, result);
        return result;
    }

    Selection StudentTree::TraverseReverse() const {
        Selection result;
        Collect(root_.get(), nullptr, true, result);
        return result;
    }

    std::unique_ptr<StudentTree::Node>& StudentTree::FindLink(std::unique_ptr<Node>& link, const Student& key) {
        if (!link or key == *link->record_) {
            return link;
        }
        if (key < *link->record_) {
            return FindLink(link->left_, key);
        }
        return FindLink(link->right_, key);
    }

    std::size_t StudentTree::Height(const Node* node) noexcept {
        if (!node) {
            return 0;
        }
        const auto left_height = Height(node->left_.get());
        const auto right_height = Height(node->right_.get());
        return 1 + std::max(left_height, right_height);
    }

    void StudentTree::Collect(const Node* node, const Option* option, bool reverse, Selection& result) {
        if (!node) {
            return;
        }
        if (reverse) {
            Collect(node->right_.get(), option, reverse, result);
        } else {
            Collect(node->left_.get(), option, reverse, result);
        }
        if (!option or option->Matches(*node->record_)) {
            result.Add(node->record_);
        }
        if (reverse) {
            Collect(node->left_.get(), option, reverse, result);
        } else {
            Collect(node->right_.get(), option, reverse, result);
        }
    }
}  // namespace lab5
