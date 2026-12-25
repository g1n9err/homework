#ifndef FORWARD_LIST_ITERATOR_HPP
#define FORWARD_LIST_ITERATOR_HPP

#include <cstddef>
#include <memory>

template <typename T>
class forward_list;

template <typename T>
class forward_list_const_iterator;

template <typename T>
class forward_list_iterator {
private:
    friend class forward_list<T>;
    friend class forward_list_const_iterator<T>;

    using NodeBase = typename forward_list<T>::NodeBase;
    using Node = typename forward_list<T>::Node;
    NodeBase* current = nullptr;

public:
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using reference = T&;

    forward_list_iterator() = default;

    explicit forward_list_iterator(NodeBase* node)
        : current(node) {}

    T& operator*() const {
        return static_cast<Node*>(current)->value;
    }

    forward_list_iterator& operator++() {
        current = current->next;
        return *this;
    }

    bool operator==(const forward_list_iterator& other) const {
        return current == other.current;
    }

    bool operator!=(const forward_list_iterator& other) const {
        return current != other.current;
    }

    forward_list_iterator operator++(int) {
        forward_list_iterator old = *this;
        ++(*this);
        return old;
    }
    T* operator->() const {
        return std::addressof(static_cast<Node*>(current)->value);
    }
};

template <typename T>
class forward_list_const_iterator {
private:
    friend class forward_list<T>;

    using NodeBase = typename forward_list<T>::NodeBase;
    using Node = typename forward_list<T>::Node;
    const NodeBase* current = nullptr;

public:
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = const T*;
    using reference = const T&;

    forward_list_const_iterator() = default;

    explicit forward_list_const_iterator(const NodeBase* node)
        : current(node) {}

    forward_list_const_iterator(const forward_list_iterator<T>& other)
        : current(other.current) {}

    const T& operator*() const {
        return static_cast<const Node*>(current)->value;
    }

    const T* operator->() const {
        return std::addressof(static_cast<const Node*>(current)->value);
    }

    forward_list_const_iterator& operator++() {
        current = current->next;
        return *this;
    }

    forward_list_const_iterator operator++(int) {
        forward_list_const_iterator old = *this;
        ++(*this);
        return old;
    }

    bool operator==(const forward_list_const_iterator& other) const {
        return current == other.current;
    }

    bool operator!=(const forward_list_const_iterator& other) const {
        return current != other.current;
    }

    friend bool operator==(const forward_list_iterator<T>& left,
                           const forward_list_const_iterator& right) {
        return forward_list_const_iterator(left) == right;
    }

    friend bool operator!=(const forward_list_iterator<T>& left,
                           const forward_list_const_iterator& right) {
        return forward_list_const_iterator(left) != right;
    }
};

#endif 
