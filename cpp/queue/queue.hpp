#ifndef QUEUE_HPP
#define QUEUE_HPP

#include "forward_list.hpp"
#include <type_traits>
#include <utility>

template <typename T, typename Container = forward_list<T>>
class queue {
public:
    using container_type = Container;
    using value_type = typename Container::value_type;
    using size_type = typename Container::size_type;
    using reference = typename Container::reference;
    using const_reference = typename Container::const_reference;

private:
    static_assert(std::is_same_v<T, value_type>,
                  "queue element type must match the container value_type");
    Container data;

public:
    queue() = default;

    explicit queue(const Container& container) : data(container) {}

    explicit queue(Container&& container) noexcept
                : data(std::move(container)) {}

    queue(const queue&) = default;
    queue(queue&&) = default;
    queue& operator=(const queue&) = default;
    queue& operator=(queue&&) = default;
    ~queue() = default;

    bool empty() const {
        return data.empty();
    }

    size_type size() const {
        return data.size();
    }

    reference front() {
        return data.front();
    }

    const_reference front() const {
        return data.front();
    }

    reference back() {
        return data.back();
    }

    const_reference back() const {
        return data.back();
    }

    void push(const T& value) {
        data.push_back(value);
    }

    void push(T&& value) {
        data.push_back(std::move(value));
    }

    template <typename... Args>
    decltype(auto) emplace(Args&&... args) {
        return data.emplace_back(std::forward<Args>(args)...);
    }

    void pop() {
        data.pop_front();
    }

    void swap(queue& other) {
        data.swap(other.data);
    }

    friend bool operator==(const queue& left, const queue& right) {
        return left.data == right.data;
    }

    friend bool operator!=(const queue& left, const queue& right) {
        return !(left == right);
    }

    friend bool operator<(const queue& left, const queue& right) {
        return left.data < right.data;
    }

    friend bool operator>(const queue& left, const queue& right) {
        return right < left;
    }

    friend bool operator<=(const queue& left, const queue& right) {
        return !(right < left);
    }

    friend bool operator>=(const queue& left, const queue& right) {
        return !(left < right);
    }
};

template <typename T, typename Container>
void swap(queue<T, Container>& left, queue<T, Container>& right) {
    left.swap(right);
}

#endif 
