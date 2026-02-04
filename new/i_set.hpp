#pragma once
#include "../sequences/array_sequence.hpp"

template<typename T>
class i_set {
private:
    array_sequence<T> data;

public:
    void add(const T& item) {
        if (!contains(item)) {
            data.append(item);
        }
    }

    void remove(const T& item) {
        int len = data.get_length();
        for (int i = 0; i < len; ++i) {
            if (data[i] == item) {
                for (int j = i; j < len - 1; ++j) {
                    data[j] = data[j + 1];
                }
                data.resize(len - 1);
                return;
            }
        }
    }

    bool contains(const T& item) const {
        for (size_t i = 0; i < data.get_length(); ++i) {
            if (data[i] == item) {
                return true;
            }
        }
        return false;
    }

    size_t size() const {
        return data.get_length();
    }

    bool empty() const {
        return data.get_length() == 0;
    }

    T& operator[](size_t index) {
        return data[index];
    }

    const T& operator[](size_t index) const {
        return data[index];
    }
};