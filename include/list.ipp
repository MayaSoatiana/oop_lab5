//func iterator

template<typename T>
LinkedList<T>::Iterator::Iterator(Node* node) : current_(node) {}

template<typename T>
typename LinkedList<T>::Iterator::reference  LinkedList<T>::Iterator::operator*() const{
    if (!current_) {
        throw std::runtime_error("Dereferencing null iterator");
    }
    return current_->value;
}

template<typename T>
typename LinkedList<T>::Iterator::pointer  LinkedList<T>::Iterator::operator->() const{
    if (!current_) {
        throw std::runtime_error("Arrow operator on null iterator");
    }
    return &current_->value;
}

template<typename T>
typename LinkedList<T>::Iterator& LinkedList<T>::Iterator::operator++() {
    if (current_) {
        current_ = current_->next;
    }
    return *this;
}

template<typename T>
typename LinkedList<T>::Iterator LinkedList<T>::Iterator::operator++(int) {
    Iterator temporary = *this;
    ++(*this);
    return temporary;
}

template<typename T>
bool LinkedList<T>::Iterator::operator==(const Iterator& other) const{
    return current_ == other.current_;
}

template<typename T>
bool LinkedList<T>::Iterator::operator!=(const Iterator& other) const{
    return current_ != other.current_;
}

//func list
template<typename T>
LinkedList<T>::LinkedList(std::pmr::memory_resource* resource)
    : node_alloc(resource), head_(nullptr), tail_(nullptr), size(0) {
}

template<typename T>
LinkedList<T>::~LinkedList(){
    clear();
}

template<typename T>
LinkedList<T>::LinkedList(LinkedList&& other) noexcept 
    : node_alloc(std::move(other.node_alloc)), head_(other.head_), tail_(other.tail_), size(other.size) {
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.size = 0;
}

template<typename T>
LinkedList<T>& LinkedList<T>::operator=(LinkedList&& other) noexcept {
    if (this != &other) {
        clear();
        head_ = other.head_;
        tail_ = other.tail_;
        size = other.size;
        node_alloc = std::move(other.node_alloc);
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size = 0;
    }
    return *this;
}

template<typename T>
typename LinkedList<T>::Iterator LinkedList<T>::begin(){
    return Iterator(head_);
}

template<typename T>
typename LinkedList<T>::Iterator LinkedList<T>::end(){
    return Iterator(nullptr);
}

template<typename T>
template<typename... Args>
void LinkedList<T>::emplace_front(Args&&... args){  
    using traits = std::allocator_traits<Node_allocator>;
    Node* new_node = traits::allocate(node_alloc, 1);
    
    try {
        new (static_cast<void*>(new_node)) Node(nullptr, head_, std::forward<Args>(args)...);
    } catch (...) {
        traits::deallocate(node_alloc, new_node, 1);
        throw;
    }
    
    if (head_ != nullptr) {
        head_->previous = new_node;
    } else {
        tail_ = new_node;
    }
    
    head_ = new_node;
    ++size;
}

template<typename T>
template<typename... Args>
void LinkedList<T>::emplace_back(Args&&... args){
    using traits = std::allocator_traits<Node_allocator>;
    Node* new_node = traits::allocate(node_alloc, 1);
    
    try {
        new (static_cast<void*>(new_node)) Node(tail_, nullptr, std::forward<Args>(args)...);
    } catch (const std::exception& e) {
        traits::deallocate(node_alloc, new_node, 1);
        throw;
    } catch (...) {
        traits::deallocate(node_alloc, new_node, 1);
        throw;
    }
    
    if (tail_ != nullptr) {
        tail_->next = new_node;
    } else {
        head_ = new_node;
    }
    
    tail_ = new_node;
    ++size;
}

template<typename T>
void LinkedList<T>::push_front(const T& value){
    emplace_front(value);
}

template<typename T>
void LinkedList<T>::push_front(T&& value) {
    emplace_front(std::move(value));
}

template<typename T>
void LinkedList<T>::pop_front(){
    if (head_){
        Node* temp = head_;
        head_ = head_->next;
        
        if (head_ != nullptr) {
            head_->previous = nullptr;
        } else {
            tail_ = nullptr;
        }

        std::allocator_traits<Node_allocator>::destroy(node_alloc, temp);
        node_alloc.deallocate(temp, 1);
        --size;
    } 
}

template<typename T>
void LinkedList<T>::push_back(const T& value){
    emplace_back(value);
}

template<typename T>
void LinkedList<T>::push_back(T&& value) {
    emplace_back(std::move(value));
}

template<typename T>
void LinkedList<T>::pop_back(){
    if (tail_){
        Node* temp = tail_; 
        tail_ = tail_->previous;

        if (tail_ != nullptr) {
            tail_->next = nullptr;
        } else {
            head_ = nullptr;
        }
        
        std::allocator_traits<Node_allocator>::destroy(node_alloc, temp);
        node_alloc.deallocate(temp, 1);
        --size;
    } 
}

template<typename T>
bool LinkedList<T>::empty(){
    return head_ == nullptr;
}

template<typename T>
void LinkedList<T>::clear(){
    while (!empty()) {
       pop_front();
    }
}