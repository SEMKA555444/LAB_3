#pragma once

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace std;

template <typename T>
class Queue {
private:
    struct Node {
        T data;
        Node* next;
    };

    Node* head_;
    Node* tail_;
    size_t size_;

    void copyFrom(const Queue& other) {
        const Node* current = other.head_;
        while (current != nullptr) {
            push(current->data);
            current = current->next;
        }
    }

public:
    Queue() noexcept : head_(nullptr), tail_(nullptr), size_(0) {}

    Queue(const Queue& other) : head_(nullptr), tail_(nullptr), size_(0) {
        copyFrom(other);
    }

    Queue& operator=(const Queue& other) {
        if (this == &other) {
            return *this;
        }
        Queue copy(other);
        swap(head_, copy.head_);
        swap(tail_, copy.tail_);
        swap(size_, copy.size_);
        return *this;
    }

    Queue(Queue&& other) noexcept
        : head_(other.head_), tail_(other.tail_), size_(other.size_) {
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
    }

    Queue& operator=(Queue&& other) noexcept {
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

    ~Queue() {
        clear();
    }

    void push(const T& value) {
        Node* newNode = new Node{value, nullptr};
        if (head_ == nullptr) {
            head_ = newNode;
            tail_ = newNode;
        } else {
            tail_->next = newNode;
            tail_ = newNode;
        }
        ++size_;
    }

    bool pop() {
        if (head_ == nullptr) {
            return false;
        }
        Node* temp = head_;
        head_ = head_->next;
        --size_;
        if (head_ == nullptr) {
            tail_ = nullptr;
        }
        delete temp;
        return true;
    }

    bool pop(T& outValue) {
        if (head_ == nullptr) {
            return false;
        }
        outValue = head_->data;
        return pop();
    }

    bool front(T& outValue) const {
        if (head_ == nullptr) {
            return false;
        }
        outValue = head_->data;
        return true;
    }

    const T& peek() const {
        if (head_ == nullptr) {
            throw runtime_error("Queue is empty");
        }
        return head_->data;
    }

    bool isEmpty() const noexcept {
        return size_ == 0;
    }

    size_t size() const noexcept {
        return size_;
    }

    void clear() noexcept {
        while (head_ != nullptr) {
            Node* temp = head_;
            head_ = head_->next;
            delete temp;
        }
        tail_ = nullptr;
        size_ = 0;
    }

    vector<T> toVector() const {
        vector<T> items;
        items.reserve(size_);
        const Node* current = head_;
        while (current != nullptr) {
            items.push_back(current->data);
            current = current->next;
        }
        return items;
    }

    void print(ostream& os = cout) const {
        if (head_ == nullptr) {
            os << "Queue is empty\n";
            return;
        }
        const Node* current = head_;
        size_t idx = 0;
        while (current != nullptr) {
            os << idx << " : " << current->data << '\n';
            current = current->next;
            ++idx;
        }
    }
};
