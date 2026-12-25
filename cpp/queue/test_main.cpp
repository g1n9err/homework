#include "queue.hpp"
#include <cassert>
#include <iostream>
#include <utility>

void check_forward_list() {
    forward_list<int> list;
    assert(list.empty() && list.size() == 0);

    auto first = list.insert_after(list.before_begin(), 10);
    auto last = list.insert_after(first, 20);
    list.insert_after(first, 15);
    assert(list.size() == 3 && list.front() == 10 && list.back() == 20);
    assert(list.erase_after(first) == last);
    assert(list.size() == 2);

    const auto& view = list;
    int expected = 10;
    for (auto it = view.begin(); it != view.end(); ++it) {
        assert(*it == expected);
        expected += 10;
    }
    assert(expected == 30);

    forward_list<int> copy(list);
    copy.front() = 99;
    assert(list.front() == 10);
    forward_list<int> moved(std::move(copy));
    assert(copy.empty() && moved.front() == 99);
    list.clear();
    assert(list.empty() && list.size() == 0);
    std::cout << "forward_list: OK\n";
}

void check_queue() {
    queue<int> q;
    q.push(10);
    q.push(20);
    q.emplace(30);
    assert(q.size() == 3 && q.front() == 10 && q.back() == 30);

    queue<int> copy(q);
    copy.pop();
    assert(q.front() == 10 && copy.front() == 20);
    queue<int> moved(std::move(copy));
    assert(copy.empty() && moved.front() == 20);

    queue<int> other;
    other.push(99);
    q.swap(other);
    assert(q.front() == 99 && other.front() == 10);
    swap(q, other);
    assert(q != other && q < other && other > q);

    int expected = 10;
    while (!q.empty()) {
        assert(q.front() == expected);
        std::cout << q.front() << ' ';
        q.pop();
        expected += 10;
    }
    assert(expected == 40 && q.size() == 0);
    std::cout << "\nqueue: OK\n";
}

int main() {
    check_forward_list();
    check_queue();
    return 0;
}
