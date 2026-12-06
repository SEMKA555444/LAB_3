#pragma once

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* next;
        Node* prev;
    };

    Node* head_;
    Node* tail_;
    size_t size_;

    void copyFrom(const DoublyLinkedList& other) {
        const Node* current = other.head_;
        while (current != nullptr) {
            pushBack(current->data);
            current = current->next;
        }
    }

public:
    DoublyLinkedList() noexcept : head_(nullptr), tail_(nullptr), size_(0) {}

    DoublyLinkedList(const DoublyLinkedList& other)
        : head_(nullptr), tail_(nullptr), size_(0) {
        copyFrom(other);
    }

    DoublyLinkedList& operator=(const DoublyLinkedList& other) {
        if (this == &other) {
            return *this;
        }
        DoublyLinkedList copy(other);
        swap(head_, copy.head_);
        swap(tail_, copy.tail_);
        swap(size_, copy.size_);
        return *this;
    }

    DoublyLinkedList(DoublyLinkedList&& other) noexcept
        : head_(other.head_), tail_(other.tail_), size_(other.size_) {
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
    }

    DoublyLinkedList& operator=(DoublyLinkedList&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        clear();
        head_ = other.head_;
        tail_ = other.tail_;
        size_ = other.size_;
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
        return *this;
    }

    ~DoublyLinkedList() {
        clear();
    }

    void pushFront(const T& value) {
        Node* newNode = new Node{value, head_, nullptr};
        if (head_ != nullptr) {
            head_->prev = newNode;
        } else {
            tail_ = newNode;
        }
        head_ = newNode;
        ++size_;
    }

    void pushBack(const T& value) {
        Node* newNode = new Node{value, nullptr, tail_};
        if (tail_ != nullptr) {
            tail_->next = newNode;
        } else {
            head_ = newNode;
        }
        tail_ = newNode;
        ++size_;
    }

    bool getAt(size_t index, T& outValue) const {
        if (index >= size_) {
            return false;
        }
        const Node* current = head_;
        for (size_t i = 0; i < index && current != nullptr; ++i) {
            current = current->next;
        }
        if (current == nullptr) {
            return false;
        }
        outValue = current->data;
        return true;
    }

    bool insertBefore(const T& targetValue, const T& newValue) {
        Node* current = head_;
        while (current != nullptr && !(current->data == targetValue)) {
            current = current->next;
        }
        if (current == nullptr) {
            return false;
        }
        if (current == head_) {
            pushFront(newValue);
            return true;
        }
        Node* newNode = new Node{newValue, current, current->prev};
        current->prev->next = newNode;
        current->prev = newNode;
        ++size_;
        return true;
    }

    bool insertAfter(const T& targetValue, const T& newValue) {
        Node* current = head_;
        while (current != nullptr && !(current->data == targetValue)) {
            current = current->next;
        }
        if (current == nullptr) {
            return false;
        }
        if (current == tail_) {
            pushBack(newValue);
            return true;
        }
        Node* newNode = new Node{newValue, current->next, current};
        current->next->prev = newNode;
        current->next = newNode;
        ++size_;
        return true;
    }

    bool popFront() {
        if (head_ == nullptr) {
            return false;
        }
        Node* temp = head_;
        head_ = head_->next;
        if (head_ != nullptr) {
            head_->prev = nullptr;
        } else {
            tail_ = nullptr;
        }
        delete temp;
        --size_;
        return true;
    }

    bool popBack() {
        if (tail_ == nullptr) {
            return false;
        }
        Node* temp = tail_;
        tail_ = tail_->prev;
        if (tail_ != nullptr) {
            tail_->next = nullptr;
        } else {
            head_ = nullptr;
        }
        delete temp;
        --size_;
        return true;
    }

    bool removeBefore(const T& targetValue) {
        Node* current = head_;
        while (current != nullptr && !(current->data == targetValue)) {
            current = current->next;
        }
        if (current == nullptr || current->prev == nullptr) {
            return false;
        }
        Node* toDelete = current->prev;
        if (toDelete == head_) {
            return popFront();
        }
        toDelete->prev->next = current;
        current->prev = toDelete->prev;
        delete toDelete;
        --size_;
        return true;
    }

    bool removeAfter(const T& targetValue) {
        Node* current = head_;
        while (current != nullptr && !(current->data == targetValue)) {
            current = current->next;
        }
        if (current == nullptr || current->next == nullptr) {
            return false;
        }
        Node* toDelete = current->next;
        if (toDelete == tail_) {
            return popBack();
        }
        current->next = toDelete->next;
        toDelete->next->prev = current;
        delete toDelete;
        --size_;
        return true;
    }

    size_t removeByValue(const T& value) {
        size_t removed = 0;
        Node* current = head_;
        while (current != nullptr) {
            if (current->data == value) {
                Node* toDelete = current;
                current = current->next;
                if (toDelete == head_) {
                    popFront();
                } else if (toDelete == tail_) {
                    popBack();
                } else {
                    toDelete->prev->next = toDelete->next;
                    toDelete->next->prev = toDelete->prev;
                    delete toDelete;
                    --size_;
                }
                ++removed;
            } else {
                current = current->next;
            }
        }
        return removed;
    }

    int searchByValue(const T& value) const {
        const Node* current = head_;
        int index = 0;
        while (current != nullptr) {
            if (current->data == value) {
                return index;
            }
            current = current->next;
            ++index;
        }
        return -1;
    }

    size_t length() const noexcept {
        return size_;
    }

    bool isEmpty() const noexcept {
        return size_ == 0;
    }

    void clear() noexcept {
        Node* current = head_;
        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head_ = nullptr;
        tail_ = nullptr;
        size_ = 0;
    }

    vector<T> toVector() const {
        vector<T> result;
        result.reserve(size_);
        const Node* current = head_;
        while (current != nullptr) {
            result.push_back(current->data);
            current = current->next;
        }
        return result;
    }

    void print(ostream& os = cout) const {
        const Node* current = head_;
        size_t idx = 0;
        while (current != nullptr) {
            os << idx << " : " << current->data << '\n';
            current = current->next;
            ++idx;
        }
    }

    void printReverse(ostream& os = cout) const {
        const Node* current = tail_;
        size_t idx = size_;
        while (current != nullptr && idx > 0) {
            --idx;
            os << idx << " : " << current->data << '\n';
            current = current->prev;
        }
    }

    void printAscending(ostream& os = cout) const {
        vector<T> items = toVector();
        sort(items.begin(), items.end());
        for (size_t i = 0; i < items.size(); ++i) {
            os << i << " : " << items[i] << '\n';
        }
    }

    void printDescending(ostream& os = cout) const {
        vector<T> items = toVector();
        sort(items.begin(), items.end(), [](const T& a, const T& b) { return b < a; });
        for (size_t i = 0; i < items.size(); ++i) {
            os << i << " : " << items[i] << '\n';
        }
    }
};
