#pragma once

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace std;

template <typename T>
class Array {
private:
    T* data_;
    size_t size_;
    size_t capacity_;

    void reserveInternal(size_t newCapacity) {
        if (newCapacity <= capacity_) {
            return;
        }
        T* newData = new T[newCapacity];
        for (size_t i = 0; i < size_; ++i) {
            newData[i] = move(data_[i]);
        }
        delete[] data_;
        data_ = newData;
        capacity_ = newCapacity;
    }

public:
    explicit Array(size_t initialCapacity = 4)
        : data_(nullptr),
          size_(0),
          capacity_(initialCapacity > 0 ? initialCapacity : 1) {
        data_ = new T[capacity_];
    }

    Array(const Array& other)
        : data_(new T[other.capacity_]),
          size_(other.size_),
          capacity_(other.capacity_) {
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    Array& operator=(const Array& other) {
        if (this == &other) {
            return *this;
        }
        Array copy(other);
        swap(data_, copy.data_);
        swap(size_, copy.size_);
        swap(capacity_, copy.capacity_);
        return *this;
    }

    Array(Array&& other) noexcept
        : data_(other.data_),
          size_(other.size_),
          capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    Array& operator=(Array&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
        return *this;
    }

    ~Array() {
        delete[] data_;
        data_ = nullptr;
        size_ = 0;
        capacity_ = 0;
    }

    void reserve(size_t newCapacity) {
        reserveInternal(newCapacity);
    }

    void pushBack(const T& value) {
        if (capacity_ == 0) {
            reserveInternal(4);
        } else if (size_ == capacity_) {
            reserveInternal(capacity_ * 2);
        }
        data_[size_] = value;
        ++size_;
    }

    bool insert(size_t index, const T& value) {
        if (index > size_) {
            return false;
        }
        if (capacity_ == 0) {
            reserveInternal(4);
        } else if (size_ == capacity_) {
            reserveInternal(capacity_ * 2);
        }
        for (size_t i = size_; i > index; --i) {
            data_[i] = move(data_[i - 1]);
        }
        data_[index] = value;
        ++size_;
        return true;
    }

    const T& get(size_t index) const {
        if (index >= size_) {
            throw out_of_range("Array index out of range");
        }
        return data_[index];
    }

    T& at(size_t index) {
        if (index >= size_) {
            throw out_of_range("Array index out of range");
        }
        return data_[index];
    }

    const T& at(size_t index) const {
        return get(index);
    }

    bool tryGet(size_t index, T& outValue) const {
        if (index >= size_) {
            return false;
        }
        outValue = data_[index];
        return true;
    }

    bool popBack() {
        if (size_ == 0) {
            return false;
        }
        --size_;
        data_[size_] = T{};
        return true;
    }

    bool erase(size_t index) {
        if (index >= size_) {
            return false;
        }
        for (size_t i = index; i + 1 < size_; ++i) {
            data_[i] = move(data_[i + 1]);
        }
        --size_;
        data_[size_] = T{};
        return true;
    }

    bool set(size_t index, const T& value) {
        if (index >= size_) {
            return false;
        }
        data_[index] = value;
        return true;
    }

    void clear() {
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = T{};
        }
        size_ = 0;
    }

    size_t length() const noexcept {
        return size_;
    }

    size_t capacity() const noexcept {
        return capacity_;
    }

    bool isEmpty() const noexcept {
        return size_ == 0;
    }

    vector<T> toVector() const {
        vector<T> result;
        result.reserve(size_);
        for (size_t i = 0; i < size_; ++i) {
            result.push_back(data_[i]);
        }
        return result;
    }

    void print(ostream& os = cout) const {
        for (size_t i = 0; i < size_; ++i) {
            if (i > 0) {
                os << ' ';
            }
            os << data_[i];
        }
        os << '\n';
    }
};
