#include <vector>

template <typename T>
class UnorderedSet {
private:
    struct Node {
        T value;
        Node* next;

        Node(const T& val)
            : value(val), next(nullptr) {}
    };

    std::vector<Node*> buckets;

public:
    UnorderedSet()
        : buckets(8, nullptr) {}
};


