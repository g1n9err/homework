#pragma once
#include <cstddef>

template <typename T>
class forward_list {
private:
    struct Node {
        T value;
        Node* next;

        explicit Node(const T& val)
            : value(val), next(nullptr) {}
    };

    Node* head = nullptr;
    Node* tail = nullptr;
    std::size_t count = 0;

public:
    bool empty() const {
        return head == nullptr;
    }
    void push_front(const T& value) {
        Node* new_node = new Node(value);
        new_node -> next = head;
        head = new_node;
        if(tail == nullptr) tail = new_node;
        ++count;
    }
    void push_back(const T& value){
        Node* new_node = new Node(value);
        if (empty()) {
            head = new_node;
        } else {
            tail->next = new_node;
        }   
        tail = new_node;
        ++count;
    }
    void pop_front() {
        if(empty()) return ;
        Node* old_head = head;
        head = head -> next;
        delete old_head;
        if(empty()) tail = nullptr;
        --count;
    }
    void clear() {
        while(!empty()) {
            pop_front();
        }
    } 
    ~forward_list(){ clear();}

    T& front() {
        return head->value;
    }

    T& back() {
        return tail->value;
    }
    
    std::size_t size() const {
        return count;
    }

};
    
