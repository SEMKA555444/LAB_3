#ifndef ARRAY_H
#define ARRAY_H

#include <string>

using namespace std;

// Dynamic array storing string elements.
class MyArray {
private:
    string* data;
    int size;
    int capacity;

    void ensureCapacity(int minCapacity);

public:
    MyArray();
    ~MyArray();
    MyArray(const MyArray&) = delete;
    MyArray& operator=(const MyArray&) = delete;

    void create();
    void push_back(const string& value);
    void insert_at(int index, const string& value);
    void remove_at(int index);
    string get(int index) const;
    void set(int index, const string& value);
    int length() const;
    void print() const;
    void swap(MyArray& other);

    bool saveToFile(const string& fileName) const;
    bool loadFromFile(const string& fileName);
    bool saveBinary(const string& fileName) const;
    bool loadBinary(const string& fileName);
};

#endif
