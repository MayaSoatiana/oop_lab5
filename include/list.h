#pragma once 
#include <iostream>
#include <iterator>
#include <memory>
#include <memory_resource>

template<typename T>
class LinkedList{
private:
    struct Node{
        T value;
        Node* previous;
        Node* next;

        template<typename... Args>
        Node(Node* prev, Node* nxt, Args&&... args) 
            : value(std::forward<Args>(args)...), previous(prev), next(nxt) {}
    };

    using Node_allocator = std::pmr::polymorphic_allocator<Node>;
    Node_allocator node_alloc;
    Node* head_ = nullptr;
    Node * tail_ = nullptr;
    size_t size = 0;

    
public:
    using value_type = T;

    class Iterator{
    private:
        Node* current_;

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;
    
        explicit Iterator(Node* node = nullptr);
    
        reference operator*() const;
        pointer operator->() const;
    
        Iterator& operator++();
        Iterator operator++(int);
    
        bool operator==(const Iterator& other) const;
        bool operator!=(const Iterator& other) const;

        Node* get_node() const { return current_; }
    };

    explicit LinkedList(std::pmr::memory_resource* resource = std::pmr::get_default_resource());
    
    LinkedList(const LinkedList& other) = delete;
    LinkedList& operator=(const LinkedList& other) = delete;
    
    LinkedList(LinkedList&& other) noexcept;
    LinkedList& operator=(LinkedList&& other) noexcept;
    
    ~LinkedList();

    Iterator begin();
    Iterator end();

    template<typename... Args>
    void emplace_front(Args&&... args);

    template<typename... Args>
    void emplace_back(Args&&... args);

    void push_front(const T& value);
    void push_front(T&& value);
    void pop_front();

    void push_back(const T& value);
    void push_back(T&& value);
    void pop_back();

    bool empty();
    void clear();
};

#include "list.ipp"