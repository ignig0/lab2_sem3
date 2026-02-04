#pragma once
#include "sequence.hpp"
#include "linked_list.hpp"
#include <stdexcept>
#include "array_sequence.hpp"

template <typename T>
class array_sequence;

template <typename T>
class list_sequence : public sequence<T> {
private:
    linked_list<T> items;
public:


    list_sequence(T* list_items, int count) : items(list_items, count) {}

    list_sequence() = default;
    
    list_sequence(const linked_list<T>& other) : items(other) {}
    
    list_sequence(const list_sequence<T>& other) : items(other.items) {}

    list_sequence(const array_sequence<T>& other) {
        for (int i = 0; i < other.get_length(); ++i) {
            items.append(other.get(i));
        }
    }
    virtual ~list_sequence() override = default; 

    const T& get_first() const override {
        return items.get_first();
    }

    T& get_first() override {
        return const_cast<T&>(static_cast<const list_sequence<T>*>(this)->get_first());
    }

    const T& get_last() const override {
        return items.get_last();
    }

    T& get_last() override {
        return const_cast<T&>(static_cast<const list_sequence<T>*>(this)->get_last());
    }

    int get_length() const override {
        return items.get_length();
    }

    

    const T& get(int index) const override{
        return items.get(index);
    }

    T& get(int index) override {
        return const_cast<T&>(static_cast<const list_sequence<T>*>(this)->get(index));
    }

    void append(const T& item) override {
        items.append(item);
        
    }

    void prepend(const T& item) override {
        items.prepend(item);
        
    }

    void insert_at(const T& item, int index) override {
        items.insert_at(item, index);
        
    }

    void concat(const sequence<T>& other) override {
        
        for (int i = 0; i < other.get_length(); ++i) {
            items.append(other.get(i));
        }
        
    }

    sequence<T>* get_sub_sequence(const int start_index, const int end_index) const override {
        linked_list<T> sub_list = items.get_sub_list(start_index, end_index);
        return new list_sequence<T>(sub_list);
        
    }

    sequence<T>* append_immutable(const T& item) const override {
        linked_list<T> new_items(items);
        new_items.append(item);
        return new list_sequence<T>(new_items);
    }
 
    sequence<T>* prepend_immutable(const T& item) const override {
        linked_list<T> new_items(items);
        new_items.prepend(item);
        return new list_sequence<T>(new_items);
    }

    sequence<T>* insert_at_immutable(const T& item, int index) const override {
        linked_list<T> new_items(items);
        new_items.insert_at(item, index);
        return new list_sequence<T>(new_items);
    }

    sequence<T>* concat_immutable(const sequence<T>& sequence) const override {
        linked_list<T> new_items(items);
        for (int i = 0; i < sequence.get_length(); ++i) {
            new_items.append(sequence.get(i));
        }
        return new list_sequence<T>(new_items);
    }
   

};