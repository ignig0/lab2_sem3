#pragma once
#include "../sequences/array_sequence.hpp"
#include <functional>

template<typename T>
class sorted_sequence {
private:
    array_sequence<T> data;
    std::function<bool(const T&, const T&)> comparator;
    
    int binary_search_insert_pos(const T& element) const {
        int left = 0;
        int right = data.get_length();
        
        while (left < right) {
            int mid = left + (right - left) / 2;
            if (comparator(data[mid], element)) {
                left = mid + 1;
            } else {
                right = mid;
            }
        }
        return left;
    }
    
    int binary_search(const T& element) const {
        int left = 0;
        int right = data.get_length() - 1;
        
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (data[mid] == element) {
                return mid;
            }
            if (comparator(data[mid], element)) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        return -1;
    }

public:
    sorted_sequence() : comparator([](const T& a, const T& b) { return a < b; }) {}
    
    sorted_sequence(std::function<bool(const T&, const T&)> comp) : comparator(comp) {}
    
    int get_length() const {
        return data.get_length();
    }
    
    bool is_empty() const {
        return data.get_length() == 0;
    }
    
    T get(int index) const {
        return data[index];
    }
    
    T operator[](int index) const {
        return data[index];
    }
    
    T get_first() const {
        return data[0];
    }
    
    T get_last() const {
        return data[data.get_length() - 1];
    }
    
    int index_of(const T& element) const {
        return binary_search(element);
    }
    
    sorted_sequence<T> get_subsequence(int start_index, int end_index) const {
        sorted_sequence<T> result(comparator);
        for (int i = start_index; i <= end_index && i < data.get_length(); ++i) {
            result.data.append(data[i]);
        }
        return result;
    }
    
    void add(const T& element) {
        int pos = binary_search_insert_pos(element);
        data.insert_at(element, pos);
    }
    
    array_sequence<T> get_keys() const {
        return data;
    }
    
    class Iterator {
    private:
        const sorted_sequence<T>* seq;
        int index;
    public:
        Iterator(const sorted_sequence<T>* s, int i) : seq(s), index(i) {}
        
        T operator*() const {
            return seq->get(index);
        }
        
        Iterator& operator++() {
            ++index;
            return *this;
        }
        
        bool operator!=(const Iterator& other) const {
            return index != other.index;
        }
    };
    
    Iterator begin() const {
        return Iterator(this, 0);
    }
    
    Iterator end() const {
        return Iterator(this, data.get_length());
    }
};