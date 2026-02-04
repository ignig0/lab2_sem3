#pragma once
#include "sequence.hpp"
#include "dynamic_array.hpp"
#include "list_sequence.hpp"
#include <stdexcept>

template <typename T>
class list_sequence;

template <typename T>
class array_sequence : public sequence<T> {
private:
    dynamic_array<T> items;
public:
    array_sequence() = default;

    array_sequence(const T* array_items, int count) : items(array_items, count) {}

    array_sequence(const dynamic_array<T>& items) : items(items) {}

    array_sequence(const array_sequence<T>& other) : items(other.items) {}

    array_sequence(const list_sequence<T>& other) {
        items.resize(other.get_length());  
        for (int i = 0; i < other.get_length(); ++i) {
            items.set(i, other.get(i));
        }
    }

    
    T& get_first() override {
        if (items.get_size() == 0) {
            throw std::out_of_range("Sequence is empty");
        }
        return items.get(0);   
    }

    const T& get_first() const override {
        if (items.get_size() == 0) {
            throw std::out_of_range("Sequence is empty");
        }
        return items.get(0);
    }

    T& get_last() override {
        if (items.get_size() == 0) {
            throw std::out_of_range("Sequence is empty");
        }
        return items.get(items.get_size() - 1);
    }

    const T& get_last() const override {
        if (items.get_size() == 0) {
            throw std::out_of_range("Sequence is empty");
        }
        return items.get(items.get_size() - 1);
    }

    T& get(int index) override {
        if (index < 0 || index >= items.get_size()) {
            throw std::out_of_range("Index out of range");
        }
        return items.get(index);
    }

    const T& get(int index) const override {
        if (index < 0 || index >= items.get_size()) {
            throw std::out_of_range("Index out of range");
        }
        return items.get(index);
    }

    int get_length() const override {
        return items.get_size();
    }
    void resize(int new_size) {
        items.resize(new_size);
    }   
    

    void append(const T& item) override {
        items.resize(items.get_size() + 1);
        items.set(items.get_size()-1, item);
    }

    void prepend(const T& item) override {
        items.resize(items.get_size() + 1);
        for (int i = items.get_size() - 1; i > 0; --i) {
            items.set(i, items.get(i - 1));
        }
        items.set(0, item);
    }

    void insert_at(const T& item, int index) override {
        if (index < 0 || index > items.get_size()) {
            throw std::out_of_range("Index out of range3");
        }
        items.resize(items.get_size() + 1);
        for (int i = items.get_size() - 1; i > index; --i) {
            items.set(i, items.get(i - 1));
        }
        items.set(index, item);
    }

    
     void concat(const sequence<T>& other) override {
        int old_size = items.get_size();
        items.resize(old_size + other.get_length());
        for (int i = 0; i < other.get_length(); ++i) {
            items.set(old_size + i, other.get(i));
        }
    }
    sequence<T>* get_sub_sequence(const int start_index, const int end_index) const override {
        if (start_index < 0 || end_index >= items.get_size() || start_index > end_index) {
            throw std::out_of_range("Invalid start or end index");
        }
        dynamic_array<T> sub_items(end_index - start_index + 1);
         for (int i = start_index; i <= end_index; ++i) {
            sub_items.set(i - start_index, items.get(i));
        }
        return new array_sequence<T>(sub_items);
    }

    sequence<T>* append_immutable(const T& item) const override {
        array_sequence<T>* new_seq = new array_sequence<T>(items);
        new_seq->append(item);
        return new_seq;
    }

    sequence<T>* prepend_immutable(const T& item) const   override{
        dynamic_array<T> new_items(items.get_size() + 1);
        new_items.set(0, item);
        for (int i = 0; i < items.get_size(); ++i) {
            new_items.set(i + 1, items.get(i));
        }
        return new array_sequence<T>(new_items);
    }

    sequence<T>* insert_at_immutable(const T& item, int index) const  override{
        if (index < 0 || index > items.get_size()) {
            throw std::out_of_range("Index out of range4");
        }
        dynamic_array<T> new_items(items.get_size() + 1);
        for (int i = 0; i < index; ++i) {
            new_items.set(i, items.get(i));
        }
        new_items.set(index, item);
        for (int i = index; i < items.get_size(); ++i) {
            new_items.set(i + 1, items.get(i));
        }
        return new array_sequence<T>(new_items);
    }

    sequence<T>* concat_immutable(const sequence<T> &sequence) const  override{
         dynamic_array<T> new_items(items.get_size() + sequence.get_length());
        for (int i = 0; i < items.get_size(); ++i) {
            new_items.set(i, items.get(i));
        }
        for (int i = 0; i < sequence.get_length(); ++i) {
            new_items.set(i + items.get_size(), sequence.get(i));
        }
        return new array_sequence<T>(new_items);
    }
    template<typename Func>
    void map(Func func) {
        for (int i = 0; i < items.get_size(); i++) {
            items.set(i, func(items.get(i)));
        }
    }
    T& operator[](size_t index) {
        return get(index);
    }

    const T& operator[](size_t index) const {
        return get(index);
    }

public:
    class iterator {
    private:
        array_sequence<T>* seq;
        int index;
        
    public:
        iterator(array_sequence<T>* s, int idx) : seq(s), index(idx) {}
        
        T& operator*() {
            return seq->get(index);
        }
        
        iterator& operator++() {
            ++index;
            return *this;
        }
        
        bool operator!=(const iterator& other) const {
            return index != other.index;
        }
    };
    
    class const_iterator {
    private:
        const array_sequence<T>* seq;
        int index;
        
    public:
        const_iterator(const array_sequence<T>* s, int idx) : seq(s), index(idx) {}
        
        const T& operator*() const {
            return seq->get(index);
        }
        
        const_iterator& operator++() {
            ++index;
            return *this;
        }
        
        bool operator!=(const const_iterator& other) const {
            return index != other.index;
        }
    };
    
    iterator begin() {
        return iterator(this, 0);
    }
    
    iterator end() {
        return iterator(this, get_length());
    }
    
    const_iterator begin() const {
        return const_iterator(this, 0);
    }
    
    const_iterator end() const {
        return const_iterator(this, get_length());
    }

};