#pragma once
#include <stdexcept>

template <typename T>
class dynamic_array {
private:
    T* data;
    int size;
    int capacity;
public:
    dynamic_array(const T* items, int count): size(count),capacity(count), data(new T[count]) {
       for (int i = 0; i < count; ++i) {
            data[i] = items[i];
        }
    }
    
   dynamic_array(int size = 0) : size(size), capacity(size), data(size > 0 ? new T[size]() : nullptr) {}
    
    dynamic_array(const dynamic_array<T>& other): size(other.size), capacity(other.capacity), data(new T[other.capacity]) {
        for (int i = 0; i < other.size; ++i) {
            data[i] = other.data[i];
        }
    }

    dynamic_array<T>& operator=(const dynamic_array<T>& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            capacity = other.capacity;
            data = new T[capacity]();
            for (int i = 0; i < size; ++i) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    int get_capacity() const {
        return capacity;
    }

    T& get(const int index) {
        if (index < 0 || index >= size) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    const T& get(int index) const {
        if (index < 0 || index >= size) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    int get_size() const {
        return size;
    }

    void set(const int index, const T& value) {
        if (index < 0 || index >= size) {
            throw std::out_of_range("Index out of range");
        }
        data[index] = value;
    }

    void resize(int new_size) {
        if (new_size < 0) throw std::invalid_argument("Size cannot be negative");

        if (new_size > capacity) {
            reserve(new_size); 
        }
        
        size = new_size;
    }
    void reserve(int new_capacity) {
        if (new_capacity <= capacity) return;
        
        T* new_data = new T[new_capacity]();
        for (int i = 0; i < size; ++i) {
            new_data[i] = std::move(data[i]);
        }
        
        delete[] data;
        data = new_data;
        capacity = new_capacity;
    }

    ~dynamic_array() {
        delete[] data;
    }
};