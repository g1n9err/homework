#ifndef FORWARD_LIST_HPP
#define FORWARD_LIST_HPP

#include "forward_list_iterator.hpp"
#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class forward_list {
private:
    friend class forward_list_iterator<T>;
    friend class forward_list_const_iterator<T>;

    struct NodeBase {
        NodeBase* next = nullptr;
    }x;

    struct Node : NodeBase {
        T value;

        template <typename... Args>
        explicit Node(Args&&... args)
            : value(std::forward<Args>(args)...) {}
    };

    NodeBase before_head;
    NodeBase* tail = nullptr;
    std::size_t count = 0;

public:
    using value_type = T;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using const_pointer = const T*;
    using reference = T&;
    using const_reference = const T&;
    using iterator = forward_list_iterator<T>;
    using const_iterator = forward_list_const_iterator<T>;

    forward_list() = default;

    forward_list(const forward_list& other)
        : forward_list() {
        for (const T& value : other) {
            push_back(value);
        }
    }

    forward_list(forward_list&& other) noexcept
        : tail(other.tail), count(other.count) {
        before_head.next = other.before_head.next;
        other.before_head.next = nullptr;
        other.tail = nullptr;
        other.count = 0;
    }

    forward_list& operator=(const forward_list& other) {
        if (this != &other) {
            forward_list copy(other);
            swap(copy);
        }
        return *this;
    }

    forward_list& operator=(forward_list&& other) noexcept {
        if (this != &other) {
            clear();
            before_head.next = other.before_head.next;
            tail = other.tail;
            count = other.count;
            other.before_head.next = nullptr;
            other.tail = nullptr;
            other.count = 0;
        }
        return *this;
    }

    ~forward_list() {
        clear();
    }

    iterator before_begin() noexcept {
        return iterator(&before_head);
    }

    const_iterator before_begin() const noexcept {
        return const_iterator(&before_head);
    }

    const_iterator cbefore_begin() const noexcept {
        return before_begin();
    }

    iterator begin() noexcept {
        return iterator(before_head.next);
    }

    iterator end() noexcept {
        return iterator(nullptr);
    }

    const_iterator begin() const noexcept {
        return const_iterator(before_head.next);
    }

    const_iterator end() const noexcept {
        return const_iterator(nullptr);
    }

    const_iterator cbegin() const noexcept {
        return begin();
    }

    const_iterator cend() const noexcept {
        return end();
    }

    bool empty() const noexcept {
        return before_head.next == nullptr;
    }

    std::size_t size() const noexcept {
        return count;
    }

  
    T& front() {
        return static_cast<Node*>(before_head.next)->value;
    }

    const T& front() const {
        return static_cast<const Node*>(before_head.next)->value;
    }

    T& back() {
        return static_cast<Node*>(tail)->value;
    }

    const T& back() const {
        return static_cast<const Node*>(tail)->value;
    }

    // pos must belong to this list, either before_begin() or an element.
    template <typename... Args>
    iterator emplace_after(const_iterator pos, Args&&... args) {
        NodeBase* node = const_cast<NodeBase*>(pos.current);
        if (node == nullptr) {
            throw std::out_of_range("emplace_after: end position");
        }

        Node* new_node = new Node(std::forward<Args>(args)...);
        new_node->next = node->next;
        node->next = new_node;
        if (tail == node || tail == nullptr) {
            tail = new_node;
        }
        ++count;
        return iterator(new_node);
    }

    iterator insert_after(const_iterator pos, const T& value) {
        return emplace_after(pos, value);
    }

    iterator insert_after(const_iterator pos, T&& value) {
        return emplace_after(pos, std::move(value));
    }

    // Removes the element following pos and returns the next iterator.
    iterator erase_after(const_iterator pos) {
        NodeBase* node = const_cast<NodeBase*>(pos.current);
        if (node == nullptr || node->next == nullptr) {
            throw std::out_of_range("erase_after: no following element");
        }

        Node* old_node = static_cast<Node*>(node->next);
        node->next = old_node->next;
        if (tail == old_node) {
            tail = node == &before_head ? nullptr : node;
        }
        delete old_node;
        --count;
        return iterator(node->next);
    }

    template <typename... Args>
    T& emplace_front(Args&&... args) {
        return *emplace_after(cbefore_begin(), std::forward<Args>(args)...);
    }

    template <typename... Args>
    T& emplace_back(Args&&... args) {
        const_iterator pos(tail == nullptr ? &before_head : tail);
        return *emplace_after(pos, std::forward<Args>(args)...);
    }

    void push_front(const T& value) {
        emplace_front(value);
    }

    void push_front(T&& value) {
        emplace_front(std::move(value));
    }

    void push_back(const T& value) {
        emplace_back(value);
    }

    void push_back(T&& value) {
        emplace_back(std::move(value));
    }

    void pop_front() {
        if (!empty()) {
            erase_after(cbefore_begin());
        }
    }

    void clear() noexcept {
        while (!empty()) {
            pop_front();
        }
    }

    void swap(forward_list& other) noexcept {
        using std::swap;
        swap(before_head.next, other.before_head.next);
        swap(tail, other.tail);
        swap(count, other.count);
    }
};

template <typename T>
void swap(forward_list<T>& left, forward_list<T>& right) noexcept {
    left.swap(right);
}

template <typename T>
bool operator==(const forward_list<T>& left, const forward_list<T>& right) {
    if (left.size() != right.size()) {
        return false;
    }
    auto a = left.begin();
    auto b = right.begin();
    while (a != left.end()) {
        if (!(*a == *b)) {
            return false;
        }
        ++a;
        ++b;
    }
    return true;
}

template <typename T>
bool operator!=(const forward_list<T>& left, const forward_list<T>& right) {
    return !(left == right);
}

template <typename T>
bool operator<(const forward_list<T>& left, const forward_list<T>& right) {
    auto a = left.begin();
    auto b = right.begin();
    while (a != left.end() && b != right.end()) {
        if (*a < *b) {
            return true;
        }
        if (*b < *a) {
            return false;
        }
        ++a;
        ++b;
    }
    return a == left.end() && b != right.end();
}

template <typename T>
bool operator>(const forward_list<T>& left, const forward_list<T>& right) {
    return right < left;
}

template <typename T>
bool operator<=(const forward_list<T>& left, const forward_list<T>& right) {
    return !(right < left);
}

template <typename T>
bool operator>=(const forward_list<T>& left, const forward_list<T>& right) {
    return !(left < right);
}

#endif 