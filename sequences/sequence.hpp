#pragma once

 
template <typename T>
class sequence {
public:
    virtual T &get_first() = 0;
    virtual T &get_last() = 0;
    virtual T &get(int index) = 0;

    virtual const T &get_first() const = 0;
    virtual const T &get_last() const = 0;
    virtual const T &get(int index) const = 0;

    virtual int get_length() const = 0;
    virtual ~sequence() = default;
    virtual void append(const T &item) = 0;
    virtual void prepend(const T &item) = 0;
    virtual void insert_at(const T &item, int index) = 0;
    virtual void concat(const sequence<T>& list) = 0;
    

    virtual sequence<T>* get_sub_sequence(const int start_index,const int end_index) const = 0;
    virtual sequence<T>* append_immutable(const T &item) const = 0;
    virtual sequence<T>* prepend_immutable(const T &item) const = 0;
    virtual sequence<T>* insert_at_immutable(const T &item, int index) const = 0;
    virtual sequence<T>* concat_immutable(const sequence<T>& list) const = 0;
   
};