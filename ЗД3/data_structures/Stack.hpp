#pragma once

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace std;

template <typename T>
class Stack {
private:
    struct Node {
        T data;
        Node* next;
    };

    Node* top_;
    size_t size_;

    void copyFrom(const Stack& other) {
        vector<T> items = other.toVectorBottomToTop();
        for (const T& item : items) {
            push(item);
        }
    }

public:
    Stack() noexcept : top_(nullptr), size_(0) {}

    Stack(const Stack& other) : top_(nullptr), size_(0) {
        copyFrom(other);
    }

    Stack& operator=(const Stack& other) {
        if (this == &other) {
            return *this;
        }
        Stack copy(other);
        swap(top_, copy.top_);
        swap(size_, copy.size_);
        return *this;
    }

    Stack(Stack&& other) noexcept : top_(other.top_), size_(other.size_) {
        other.top_ = nullptr;
        other.size_ = 0;
    }

    Stack& operator=(Stack&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        clear();
        top_ = other.top_;
        size_ = other.size_;
        other.top_ = nullptr;
        other.size_ = 0;
        return *this;
    }

    ~Stack() {
        clear();
    }

    void push(const T& value) {
        Node* newNode = new Node{value, top_};
        top_ = newNode;
        ++size_;
    }

    bool pop() {
        if (top_ == nullptr) {
            return false;
        }
        Node* temp = top_;
        top_ = top_->next;
        delete temp;
        --size_;
        return true;
    }

    bool pop(T& outValue) {
        if (top_ == nullptr) {
            return false;
        }
        outValue = top_->data;
        return pop();
    }

    bool top(T& outValue) const {
        if (top_ == nullptr) {
            return false;
        }
        outValue = top_->data;
        return true;
    }

    const T& peek() const {
        if (top_ == nullptr) {
            throw runtime_error("Stack is empty");
        }
        return top_->data;
    }

    bool isEmpty() const noexcept {
        return size_ == 0;
    }

    size_t size() const noexcept {
        return size_;
    }

    void clear() noexcept {
        while (top_ != nullptr) {
            Node* temp = top_;
            top_ = top_->next;
            delete temp;
        }
        size_ = 0;
    }

    vector<T> toVectorBottomToTop() const {
        vector<T> items;
        items.reserve(size_);
        const Node* current = top_;
        while (current != nullptr) {
            items.push_back(current->data);
            current = current->next;
        }
        reverse(items.begin(), items.end());
        return items;
    }

    void print(ostream& os = cout) const {
        if (top_ == nullptr) {
            os << "Stack is empty\n";
            return;
        }
        const Node* current = top_;
        size_t idx = 0;
        while (current != nullptr) {
            os << idx << " : " << current->data << '\n';
            current = current->next;
            ++idx;
        }
    }
};
