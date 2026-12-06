#pragma once

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

template <typename T>
class OneLinkedList {
private:
    struct Node {
        T data;
        Node* next;
    };

    Node* head_;
    Node* tail_;
    size_t size_;

    void copyFrom(const OneLinkedList& other) {
        Node* current = other.head_;
        while (current != nullptr) {
            pushBack(current->data);
            current = current->next;
        }
    }

public:
    OneLinkedList() noexcept : head_(nullptr), tail_(nullptr), size_(0) {}

    OneLinkedList(const OneLinkedList& other)
        : head_(nullptr), tail_(nullptr), size_(0) {
        copyFrom(other);
    }

    OneLinkedList& operator=(const OneLinkedList& other) {
        if (this == &other) {
            return *this;
        }
        OneLinkedList copy(other);
        swap(head_, copy.head_);
        swap(tail_, copy.tail_);
        swap(size_, copy.size_);
        return *this;
    }

    OneLinkedList(OneLinkedList&& other) noexcept
        : head_(other.head_), tail_(other.tail_), size_(other.size_) {
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
    }

    OneLinkedList& operator=(OneLinkedList&& other) noexcept {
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

    ~OneLinkedList() {
        clear();
    }

    void pushFront(const T& value) {
        Node* newNode = new Node{value, head_};
        head_ = newNode;
        if (tail_ == nullptr) {
            tail_ = newNode;
        }
        ++size_;
    }

    void pushBack(const T& value) {
        Node* newNode = new Node{value, nullptr};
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
        if (head_ == nullptr) {
            return false;
        }
        if (head_->data == targetValue) {
            pushFront(newValue);
            return true;
        }
        Node* current = head_;
        while (current->next != nullptr && !(current->next->data == targetValue)) {
            current = current->next;
        }
        if (current->next == nullptr) {
            return false;
        }
        Node* newNode = new Node{newValue, current->next};
        current->next = newNode;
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
        Node* newNode = new Node{newValue, current->next};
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
        delete temp;
        --size_;
        if (head_ == nullptr) {
            tail_ = nullptr;
        }
        return true;
    }

    bool popBack() {
        if (head_ == nullptr) {
            return false;
        }
        if (head_ == tail_) {
            delete head_;
            head_ = nullptr;
            tail_ = nullptr;
            size_ = 0;
            return true;
        }
        Node* current = head_;
        while (current->next != tail_) {
            current = current->next;
        }
        delete tail_;
        current->next = nullptr;
        tail_ = current;
        --size_;
        return true;
    }

    bool removeBefore(const T& targetValue) {
        if (head_ == nullptr || head_->next == nullptr || head_->data == targetValue) {
            return false;
        }
        if (head_->next->data == targetValue) {
            return popFront();
        }
        Node* prev = head_;
        while (prev->next->next != nullptr && !(prev->next->next->data == targetValue)) {
            prev = prev->next;
        }
        if (prev->next->next == nullptr) {
            return false;
        }
        Node* toDelete = prev->next;
        prev->next = toDelete->next;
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
        if (current->next == tail_) {
            return popBack();
        }
        Node* toDelete = current->next;
        current->next = toDelete->next;
        delete toDelete;
        --size_;
        return true;
    }

    size_t removeByValue(const T& value) {
        size_t removed = 0;
        Node* current = head_;
        Node* previous = nullptr;
        while (current != nullptr) {
            if (current->data == value) {
                if (previous == nullptr) {
                    popFront();
                    current = head_;
                } else {
                    previous->next = current->next;
                    if (current == tail_) {
                        tail_ = previous;
                    }
                    delete current;
                    --size_;
                    current = previous->next;
                }
                ++removed;
            } else {
                previous = current;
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
        vector<T> items = toVector();
        for (size_t i = items.size(); i > 0; --i) {
            os << (i - 1) << " : " << items[i - 1] << '\n';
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
