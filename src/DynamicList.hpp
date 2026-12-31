#ifndef DYNAMIC_LIST_HPP
#define DYNAMIC_LIST_HPP

// Project-owned singly linked list. STL containers are not allowed.
template <typename T>
class DynamicList {
public:
    struct Item {
        T value;
        Item* next;
    };

    DynamicList() = default;
    ~DynamicList();

    DynamicList(const DynamicList&) = delete;
    DynamicList& operator=(const DynamicList&) = delete;

    void pushBack(const T& value);
    int size() const;
    bool isEmpty() const;
    Item* head() const; 
    void clear();

    // TODO: add any extra operations you need, for example:
    //   void pushFront(const T& value);
    //   void popFront();
    template <typename Pred> 
    bool removeFirstIf(Pred pred);
    // Removal must keep head_, tail_ and size_ correct.

  private:
    Item* head_ = nullptr;
    Item* tail_ = nullptr;
    int size_ = 0;
};

template <typename T> DynamicList<T>::~DynamicList() { clear(); }

template <typename T>
void DynamicList<T>::pushBack(const T& value) {
    Item* item = new Item{value, nullptr};
    if (tail_ == nullptr)
        head_ = tail_ = item;
    else{
        tail_->next = item;
        tail_ = item;
    }
    size_++;
}

template <typename T>
int DynamicList<T>::size() const {
    return size_;
}

template <typename T>
bool DynamicList<T>::isEmpty() const {
    return head_ == nullptr;
}

template <typename T>
typename DynamicList<T>::Item* DynamicList<T>::head() const {
    return head_;
}

template <typename T>
void DynamicList<T>::clear() {
    while (head_ != nullptr)
    {
        Item *n = head_->next;
        delete head_;
        head_ = n;
    }
    tail_ = head_;
    size_ = 0;
}

template <typename T>
template <typename Pred>
bool DynamicList<T>::removeFirstIf(Pred pred) {
    if (head_ == nullptr)
        return false;
    else if(pred(head_->value)){
        if (head_ == tail_)
            tail_ = nullptr;
        Item *n = head_->next;
        delete head_;
        head_ = n;
        size_--;
        return true;
    }

    Item *cur = head_;
    while (cur->next != nullptr) {
        if (pred(cur->next->value)) {
            if (cur->next == tail_)
                tail_ = cur;
            Item *n = cur->next->next;
            delete cur->next;
            cur->next = n;
            size_--;
            return true;
        }
        cur = cur->next;
    }
    return false;
}

#endif