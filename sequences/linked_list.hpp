#pragma once
#include <stdexcept>

template <typename T>
class linked_list {
private:
    struct node {
        T data;
        node* next;
        node(const T &val) : data(val), next(nullptr) {}
    };
    node* head;
    int length;

public:
    class iterator {
    public:
        node* current;
        
        iterator(node* node_ptr = nullptr) : current(node_ptr) {}

        iterator& operator++() {
            if (!current) {
                throw std::out_of_range("Invalid iterator");
            }
            current = current->next;
            return *this;
        }

        iterator operator++(int) {
            iterator temp = *this;
            ++(*this);
            return temp;
        }

        T& operator*() const {
            if (!current){
                throw std::out_of_range("Invalid iterator");
            } 
            return current->data;
        }

        bool operator==(const iterator& other) const {
            return current == other.current;
        }

        bool operator!=(const iterator& other) const {
            return !(*this == other);
        }
        T* operator->() const {
            if (!current) {
                throw std::out_of_range("Invalid iterator");
            }
            return &(current->data);
        }
        
    };

public:
    class const_iterator {
    private:
        const node *current;
    public:
        const_iterator(const node* node_ptr = nullptr) : current(node_ptr) {}

        const_iterator& operator++() {
            if (!current) {
                throw std::out_of_range("Invalid iterator");
            }
            current = current->next;
            return *this;
        }

        const_iterator operator++(int) {
            const_iterator temp = *this;
            ++(*this);
            return temp;
        }

        const T& operator*() const {
            if (!current) {
                throw std::out_of_range("Invalid iterator");
            }
            return current->data;
        }

        bool operator==(const const_iterator& other) const {
            return current == other.current;
        }

        bool operator!=(const const_iterator& other) const {
            return !(*this == other);
        }
        const T* operator->() const {
            if (!current) {
                throw std::out_of_range("Invalid iterator");
            }
            return &(current->data);
        }

    };

    iterator begin() {
        return iterator(head);
    }

    iterator end() {
        return iterator(nullptr);
    }

    const_iterator begin() const {
        return const_iterator(head);
    }

    const_iterator end() const {
        return const_iterator(nullptr);
    }

public:
    linked_list(const T* items,const int count) : head(nullptr), length(0) {
        if (!items || count < 0) {
            throw std::invalid_argument("Invalid array");
        }
        node** current = &head;
        for (int i = 0; i < count; ++i) {
            *current = new node(items[i]);
            current = &((*current)->next);
            ++length;
        }
    }

    linked_list() : head(nullptr), length(0) {}

    linked_list(const linked_list<T>& other) : head(nullptr), length(0) { 
        node** current = &head;
        for (const_iterator it = other.begin(); it != other.end(); ++it) {
            *current = new node(*it);     
            current = &((*current)->next);
            length++;
        }
    }

    ~linked_list() {
        while (head != nullptr) {
            node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    const T& get_first() const {
        if (head == nullptr) {
            throw std::out_of_range("List is empty");
        }
        return head->data;
    }

    T& get_first() {
        return const_cast<T&>(static_cast<const linked_list<T>*>(this)->get_first());
    }
    
    const T& get_last() const{
        if (head == nullptr) {
            throw std::out_of_range("List is empty");
        }
        node* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        return current->data;
    }

    T& get_last() {
        return const_cast<T&>(static_cast<const linked_list<T>*>(this)->get_last());
    }
    
    const T& get(int index) const {
        if (index < 0 || index >= length) {
            throw std::out_of_range("Index out of range");
        }
        const_iterator it = begin();
        for (int i = 0; i < index; ++i) {
            ++it;
        }
        return *it;
    }

    T& get(int index) {
        return const_cast<T&>(static_cast<const linked_list<T>*>(this)->get(index));
    }

    void remove_at(int index) {
        if (index < 0 || index >= length) {
            throw std::out_of_range("Index out of range");
        }
        if (index == 0) {
            node* temp = head;
            head = head->next;
            delete temp;
        } else {
            node* prev = head;
            for (int i = 0; i < index - 1; ++i) {
                prev = prev->next;
            }
            node* to_delete = prev->next;
            prev->next = to_delete->next;
            delete to_delete;
        }
        --length;
    }

    linked_list<T> get_sub_list(int start_index, int end_index) const {
        if (start_index < 0 || end_index >= length || start_index > end_index) {
            throw std::out_of_range("Invalid indices for sublist");
        }
        linked_list<T> sublist;
        const_iterator it = begin();
        for (int i = 0; i < start_index; ++i) {
            ++it;
        }
        for (int i = start_index; i <= end_index; ++i) {
            sublist.append(*it);
            ++it;
        }
        return sublist; 
    }

    int get_length() const {
        return length;
    }

    void append(const T &item) {
        insert_at(item, length);
    }   
    
    void prepend(const T &item) {
        insert_at(item, 0);
    }
    
    void insert_at(const T &item, const int index) {
        if (index < 0 || index > length) {
            throw std::out_of_range("Index out of range");
        }
        
        node** current = &head;
        for (int i = 0; i < index; ++i) {
            current = &((*current)->next);
        }
        node* new_node = new node(item);
        new_node->next = *current;
        *current = new_node;
        length++;
    }
    
    void concat(const linked_list<T>& list) {
       for (const_iterator it = list.begin(); it != list.end(); ++it) {
            append(*it);
        }
    }

    linked_list<T>& operator=(const linked_list<T>& other) {
        if (this == &other) return *this;
        
        while (head) {
            node* temp = head;
            head = head->next;
            delete temp;
        }
        length = 0;
        for (const_iterator it = other.begin(); it != other.end(); ++it) {
            append(*it);
        }
        return *this;
    }
    
};