#include "stack.h"
#include <cstdint>
#include <fstream>
#include <iostream>

using namespace std;

MyStack::MyStack() : data(nullptr), size(0), capacity(0) {}

MyStack::~MyStack() {
    create();
}

void MyStack::create() {
    delete[] data;
    data = nullptr;
    size = 0;
    capacity = 0;
}

void MyStack::resize() {
    int newCap = (capacity == 0) ? 4 : capacity * 2;
    string* newData = new string[static_cast<size_t>(newCap)];
    for (int i = 0; i < size; ++i) {
        newData[i] = data[i];
    }
    delete[] data;
    data = newData;
    capacity = newCap;
}

void MyStack::push(const string& val) {
    if (size >= capacity) {
        resize();
    }
    data[size++] = val;
}

string MyStack::pop() {
    if (size == 0) {
        return "EMPTY";
    }
    return data[--size];
}

string MyStack::peek() const {
    if (size == 0) {
        return "EMPTY";
    }
    return data[size - 1];
}

bool MyStack::empty() const {
    return size == 0;
}

int MyStack::getSize() const {
    return size;
}

void MyStack::print() const {
    if (size == 0) {
        cout << "[EMPTY STACK]" << endl;
        return;
    }
    cout << "[ ";
    for (int i = 0; i < size; ++i) {
        cout << data[i] << " ";
    }
    cout << "] <- top" << endl;
}

void MyStack::swap(MyStack& other) {
    string* tmpData = data;
    data = other.data;
    other.data = tmpData;

    int tmpSize = size;
    size = other.size;
    other.size = tmpSize;

    int tmpCap = capacity;
    capacity = other.capacity;
    other.capacity = tmpCap;
}

bool MyStack::saveToFile(const string& fileName) const {
    ofstream out(fileName);
    if (!out) {
        return false;
    }
    out << "S\n";
    for (int i = 0; i < size; ++i) {
        out << data[i] << "\n";
    }
    return out.good();
}

bool MyStack::loadFromFile(const string& fileName) {
    ifstream in(fileName);
    if (!in) {
        return false;
    }
    string type;
    if (!getline(in, type) || type != "S") {
        return false;
    }
    MyStack loaded;
    string line;
    while (getline(in, line)) {
        loaded.push(line);
    }
    swap(loaded);
    return true;
}

bool MyStack::saveBinary(const string& fileName) const {
    ofstream out(fileName, ios::binary);
    if (!out) {
        return false;
    }
    out.write("S", 1);
    uint32_t count = static_cast<uint32_t>(size);
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (int i = 0; i < size; ++i) {
        uint32_t len = static_cast<uint32_t>(data[i].size());
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        if (len > 0) {
            out.write(data[i].data(), static_cast<streamsize>(len));
        }
    }
    return out.good();
}

bool MyStack::loadBinary(const string& fileName) {
    ifstream in(fileName, ios::binary);
    if (!in) {
        return false;
    }
    char type = 0;
    if (!in.read(&type, 1) || type != 'S') {
        return false;
    }
    uint32_t count = 0;
    if (!in.read(reinterpret_cast<char*>(&count), sizeof(count))) {
        return false;
    }
    MyStack loaded;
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
