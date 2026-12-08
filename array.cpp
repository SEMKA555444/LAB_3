#include "array.h"
#include <cstdint>
#include <fstream>
#include <iostream>

using namespace std;

MyArray::MyArray() : data(nullptr), size(0), capacity(0) {}

MyArray::~MyArray() {
    create();
}

void MyArray::create() {
    delete[] data;
    data = nullptr;
    size = 0;
    capacity = 0;
}

void MyArray::ensureCapacity(int minCapacity) {
    if (capacity >= minCapacity) {
        return;
    }
    int newCap = (capacity == 0) ? 4 : capacity * 2;
    while (newCap < minCapacity) {
        newCap *= 2;
    }
    string* newData = new string[static_cast<size_t>(newCap)];
    for (int i = 0; i < size; ++i) {
        newData[i] = data[i];
    }
    delete[] data;
    data = newData;
    capacity = newCap;
}

void MyArray::push_back(const string& value) {
    ensureCapacity(size + 1);
    data[size++] = value;
}

void MyArray::insert_at(int index, const string& value) {
    if (index < 0 || index > size) {
        return;
    }
    ensureCapacity(size + 1);
    for (int i = size; i > index; --i) {
        data[i] = data[i - 1];
    }
    data[index] = value;
    ++size;
}

void MyArray::remove_at(int index) {
    if (index < 0 || index >= size) {
        return;
    }
    for (int i = index; i < size - 1; ++i) {
        data[i] = data[i + 1];
    }
    --size;
}

string MyArray::get(int index) const {
    if (index < 0 || index >= size) {
        return "ERROR: Index out of bounds";
    }
    return data[index];
}

void MyArray::set(int index, const string& value) {
    if (index < 0 || index >= size) {
        return;
    }
    data[index] = value;
}

int MyArray::length() const {
    return size;
}

void MyArray::print() const {
    if (size == 0) {
        cout << "[EMPTY]" << endl;
        return;
    }
    cout << "[ ";
    for (int i = 0; i < size; ++i) {
        cout << data[i] << " ";
    }
    cout << "]" << endl;
}

void MyArray::swap(MyArray& other) {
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

bool MyArray::saveToFile(const string& fileName) const {
    ofstream out(fileName);
    if (!out) {
        return false;
    }
    out << "A\n";
    for (int i = 0; i < size; ++i) {
        out << data[i] << "\n";
    }
    return out.good();
}

bool MyArray::loadFromFile(const string& fileName) {
    ifstream in(fileName);
    if (!in) {
        return false;
    }
    string type;
    if (!getline(in, type) || type != "A") {
        return false;
    }
    MyArray loaded;
    string line;
    while (getline(in, line)) {
        loaded.push_back(line);
    }
    swap(loaded);
    return true;
}

bool MyArray::saveBinary(const string& fileName) const {
    ofstream out(fileName, ios::binary);
    if (!out) {
        return false;
    }
    out.write("A", 1);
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

bool MyArray::loadBinary(const string& fileName) {
    ifstream in(fileName, ios::binary);
    if (!in) {
        return false;
    }
    char type = 0;
    if (!in.read(&type, 1) || type != 'A') {
        return false;
    }
    uint32_t count = 0;
    if (!in.read(reinterpret_cast<char*>(&count), sizeof(count))) {
        return false;
    }
    MyArray loaded;
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t len = 0;
        if (!in.read(reinterpret_cast<char*>(&len), sizeof(len))) {
            return false;
        }
        string item(static_cast<size_t>(len), '\0');
        if (len > 0 && !in.read(&item[0], static_cast<streamsize>(len))) {
            return false;
        }
        loaded.push_back(item);
    }
    swap(loaded);
    return true;
}
