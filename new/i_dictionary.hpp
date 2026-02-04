#pragma once
#include "../sequences/list_sequence.hpp"
#include <stdexcept>
#include <functional>
#include <memory>

template<typename TKey, typename TElement>
class i_dictionary {
public:
    virtual ~i_dictionary() = default;
    virtual int get_count() const = 0;
    virtual int get_capacity() const = 0;
    virtual TElement get(TKey key) const = 0;
    virtual bool contains_key(TKey key) const = 0;
    virtual void add(TKey key, TElement element) = 0;
    virtual void remove(TKey key) = 0;
};

template<typename TKey, typename TElement>
struct KeyValuePair {
    TKey key;
    TElement value;
    KeyValuePair() = default;
    KeyValuePair(const TKey& k, const TElement& v) : key(k), value(v) {}
};

template<typename TKey, typename TElement>
class hash_table : public i_dictionary<TKey, TElement> {
private:
    std::function<int(const TKey&)> hash_func; 
    std::unique_ptr<linked_list<KeyValuePair<TKey, TElement>>[]> table;
    int count = 0;
    int capacity;
    static constexpr double LOAD_FACTOR_THRESHOLD = 0.75;

    int hash(const TKey& key) const {
        return std::abs(hash_func(key)) % capacity;
    }

    void rehash() {
        int old_capacity = capacity;
        auto old_table = std::move(table); 

        capacity *= 2;
        table = std::make_unique<linked_list<KeyValuePair<TKey, TElement>>[]>(capacity);
        count = 0;
        for (int i = 0; i < old_capacity; ++i) {
            for (auto it = old_table[i].begin(); it != old_table[i].end(); ++it) {
                add(it->key, it->value);
            }
        }
    }

public:
    
    hash_table(int cap = 16)
        : capacity(cap), count(0), hash_func([](const TKey& key) {
            return std::abs(static_cast<int>(std::hash<TKey>{}(key)));
        }) {
        if (cap <= 0) throw std::invalid_argument("Capacity must be positive");
        table = std::make_unique<linked_list<KeyValuePair<TKey, TElement>>[]>(capacity);
    }

    hash_table(std::function<int(const TKey&)> hash_function, int initial_capacity= 16)
        : capacity(initial_capacity), count(0), hash_func(hash_function) {
        if (initial_capacity<= 0) throw std::invalid_argument("Capacity must be positive");
        table = std::make_unique<linked_list<KeyValuePair<TKey, TElement>>[]>(capacity);
    }

    hash_table(const hash_table& other): capacity(other.capacity), count(other.count), hash_func(other.hash_func) {
        table = std::make_unique<linked_list<KeyValuePair<TKey, TElement>>[]>(capacity);
        for (int i = 0; i < capacity; ++i) {
            table[i] = other.table[i];
        }
    }

    hash_table& operator=(const hash_table& other) {
        if (this == &other) return *this;

        capacity = other.capacity;
        count = other.count;
        hash_func = other.hash_func;  
        table = std::make_unique<linked_list<KeyValuePair<TKey, TElement>>[]>(capacity);
        for (int i = 0; i < capacity; ++i) {
            table[i] = other.table[i];
        }
        return *this;
    }

    int get_count() const override { return count; }
    int get_capacity() const override { return capacity; }

    bool contains_key(TKey key) const override {
        int idx = hash(key);
        for (auto it = table[idx].begin(); it != table[idx].end(); ++it) {
            if (it->key == key) return true;
        }
        return false;
    }

    TElement get(TKey key) const override {
        int idx = hash(key);
        for (auto it = table[idx].begin(); it != table[idx].end(); ++it) {
            if (it->key == key) return it->value;
        }
        throw std::runtime_error("Key not found");
    }

    void add(TKey key, TElement element) override {
        if (static_cast<double>(count) / capacity >= LOAD_FACTOR_THRESHOLD) {
            rehash();
        }

        int idx = hash(key);
        for (auto it = table[idx].begin(); it != table[idx].end(); ++it) {
            if (it->key == key) {
                it->value = element;
                return;
            }
        }
        table[idx].prepend(KeyValuePair<TKey, TElement>(key, element));
        ++count;
    }

    void remove(TKey key) override {
        int idx = hash(key);
        auto& list = table[idx];
        int index = -1;
        int i = 0;
        for (auto it = list.begin(); it != list.end(); ++it, ++i) {
            if (it->key == key) {
                index = i;
                break;
            }
        }
        if (index == -1) {
            throw std::runtime_error("Key not found");
        }
        list.remove_at(index);
        --count;
    }
public:
class iterator {
    private:
        const hash_table* ht;
        int bucket_idx;
        typename linked_list<KeyValuePair<TKey, TElement>>::iterator list_it;
        
        void find_next() {
            while (bucket_idx < ht->capacity) {
                if (list_it != ht->table[bucket_idx].end()) {
                    return;
                }
                ++bucket_idx;
                if (bucket_idx < ht->capacity) {
                    list_it = ht->table[bucket_idx].begin();
                }
            }
        }

    public:
        iterator(const hash_table* table, int bucket, 
                typename linked_list<KeyValuePair<TKey, TElement>>::iterator it)
            : ht(table), bucket_idx(bucket), list_it(it) {
            find_next();
        }

        KeyValuePair<TKey, TElement>& operator*() {
            return *list_it;
        }

        iterator& operator++() {
            ++list_it;
            find_next();
            return *this;
        }

        bool operator!=(const iterator& other) const {
            return bucket_idx != other.bucket_idx || list_it != other.list_it;
        }
    };

    iterator begin() const {
        return iterator(this, 0, table[0].begin());
    }

    iterator end() const {
        return iterator(this, capacity, typename linked_list<KeyValuePair<TKey, TElement>>::iterator());
    }
};


