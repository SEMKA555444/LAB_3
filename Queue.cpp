#include "Queue.h"
#include <cstdint>
#include <fstream>
#include <iostream>

using namespace std;

MyQueue::MyQueue() : data(nullptr), head(0), tail(0), size(0), capacity(0) {}

MyQueue::~MyQueue() {
    create();
}

void MyQueue::create() {
    delete[] data;
    data = nullptr;
    head = 0;
    tail = 0;
    size = 0;
    capacity = 0;
}

void MyQueue::resize() {
    int newCap = (capacity == 0) ? 4 : capacity * 2;
    string* newData = new string[static_cast<size_t>(newCap)];
    for (int i = 0; i < size; ++i) {
        newData[i] = data[(head + i) % capacity];
    }
    delete[] data;
    data = newData;
    head = 0;
    tail = size;
    capacity = newCap;
}

void MyQueue::push(const string& val) {
    if (size >= capacity) {
        resize();
    }
    data[tail] = val;
    tail = (tail + 1) % capacity;
    ++size;
}

string MyQueue::pop() {
    if (size == 0) {
        return "EMPTY";
    }
    string val = data[head];
    head = (head + 1) % capacity;
    --size;
    return val;
}

string MyQueue::peek() const {
    if (size == 0) {
        return "EMPTY";
    }
    return data[head];
}

bool MyQueue::empty() const {
    return size == 0;
}

int MyQueue::getSize() const {
    return size;
}

void MyQueue::print() const {
    if (size == 0) {
        cout << "[EMPTY QUEUE]" << endl;
        return;
    }
    cout << "front -> [ ";
    for (int i = 0; i < size; ++i) {
        cout << data[(head + i) % capacity] << " ";
    }
    cout << "]" << endl;
}

void MyQueue::swap(MyQueue& other) {
    string* tmpData = data;
    data = other.data;
    other.data = tmpData;

    int tmpHead = head;
    head = other.head;
    other.head = tmpHead;

    int tmpTail = tail;
    tail = other.tail;
    other.tail = tmpTail;

    int tmpSize = size;
    size = other.size;
    other.size = tmpSize;

    int tmpCap = capacity;
    capacity = other.capacity;
    other.capacity = tmpCap;
}

bool MyQueue::saveToFile(const string& fileName) const {
    ofstream out(fileName);
    if (!out) {
        return false;
    }
    out << "Q\n";
    for (int i = 0; i < size; ++i) {
        out << data[(head + i) % capacity] << "\n";
    }
    return out.good();
}

bool MyQueue::loadFromFile(const string& fileName) {
    ifstream in(fileName);
    if (!in) {
        return false;
    }
    string type;
    if (!getline(in, type) || type != "Q") {
        return false;
    }
    MyQueue loaded;
    string line;
    while (getline(in, line)) {
        loaded.push(line);
    }
    swap(loaded);
    return true;
}

bool MyQueue::saveBinary(const string& fileName) const {
    ofstream out(fileName, ios::binary);
    if (!out) {
        return false;
    }
    out.write("Q", 1);
    uint32_t count = static_cast<uint32_t>(size);
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (int i = 0; i < size; ++i) {
        const string& s = data[(head + i) % capacity];
        uint32_t len = static_cast<uint32_t>(s.size());
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        if (len > 0) {
            out.write(s.data(), static_cast<streamsize>(len));
        }
    }
    return out.good();
}

bool MyQueue::loadBinary(const string& fileName) {
    ifstream in(fileName, ios::binary);
    if (!in) {
        return false;
    }
    char type = 0;
    if (!in.read(&type, 1) || type != 'Q') {
        return false;
    }
    uint32_t count = 0;
    if (!in.read(reinterpret_cast<char*>(&count), sizeof(count))) {
        return false;
    }
    MyQueue loaded;
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t len = 0;
        if (!in.read(reinterpret_cast<char*>(&len), sizeof(len))) {
            return false;
        }
        string item(static_cast<size_t>(len), '\0');
        if (len > 0 && !in.read(&item[0], static_cast<streamsize>(len))) {
            return false;
        }
        loaded.push(item);
    }
    swap(loaded);
    return true;
}
