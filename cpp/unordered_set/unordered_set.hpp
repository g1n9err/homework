#ifndef UNORDERED_SET_HPP
#define UNORDERED_SET_HPP

#include "iterator.hpp"
#include <stdexcept>
#include <cstddef>
#include <forward_list>
#include <functional>
#include <utility>
#include <vector>

// Separate chaining: buckets_[h] is the forward list of keys that hash to h.
// Keys are reached only through iterators, which walk those lists.
template <typename Key,
          typename Hash = std::hash<Key>,
          typename KeyEqual = std::equal_to<Key>>
class unordered_set {
public:
    //default
    unordered_set():buckets_(8),size_(0), max_load_factor_(1.0f) {}
    //param
    explicit unordered_set(std::size_t bucket_count)
    : buckets_(bucket_count  == 0 ? 1 : bucket_count),
      size_(0),
      max_load_factor_(1.0f){}

    unordered_set_iterator<Key, Hash, KeyEqual> begin();
    unordered_set_iterator<Key, Hash, KeyEqual> end();
    unordered_set_const_iterator<Key, Hash, KeyEqual> begin() const;
    unordered_set_const_iterator<Key, Hash, KeyEqual> end() const;
    unordered_set_const_iterator<Key, Hash, KeyEqual> cbegin() const;
    unordered_set_const_iterator<Key, Hash, KeyEqual> cend() const;

    bool empty() const {
        return size_ == 0;
    }
    std::size_t size() const {
        return size_;
    }

    std::pair<unordered_set_iterator<Key, Hash, KeyEqual>, bool> insert(const Key& value);
    std::size_t erase(const Key& key);
    unordered_set_iterator<Key, Hash, KeyEqual> erase(
        unordered_set_iterator<Key, Hash, KeyEqual> pos);
    
    void clear() {
        for(auto& x : buckets_) {
            x.clear();
        }
        size_ = 0;
    }

    unordered_set_iterator<Key, Hash, KeyEqual> find(const Key& key);
    unordered_set_const_iterator<Key, Hash, KeyEqual> find(const Key& key) const;
    bool contains(const Key& key) const;
    //getter
    std::size_t bucket_count() const {
        return buckets_.size();
    }
    float load_factor() const{
        return static_cast<float>(size_) / buckets_.size();
    }
    float max_load_factor() const{
         return max_load_factor_;
    }
    //setter
    void max_load_factor(float value) {
        (value <= 0)
            ? throw std::invalid_argument("value must be positive")
            : max_load_factor_ = value;
    }
    void rehash(std::size_t count);

private:
    friend class unordered_set_iterator<Key, Hash, KeyEqual>;
    friend class unordered_set_const_iterator<Key, Hash, KeyEqual>;

    std::vector<std::forward_list<Key>> buckets_;
    std::size_t size_;
    float max_load_factor_;
    Hash hash_;
    KeyEqual equal_;

    std::size_t bucket_of(const Key& key) const {
        return hash_(key) % buckets_.size();
    }
    void grow_if_needed();
};

#endif
