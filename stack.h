#ifndef STACK_H
#define STACK_H

#include <string>

using namespace std;

// Array-backed LIFO stack storing strings.
class MyStack {
private:
    string* data;
    int size;
    int capacity;

    void resize();

public:
    MyStack();
    ~MyStack();
    MyStack(const MyStack&) = delete;
    MyStack& operator=(const MyStack&) = delete;

    void create();
    void push(const string& val);
    string pop();
    string peek() const;
    bool empty() const;
    int getSize() const;
    void print() const;
    void swap(MyStack& other);

    bool saveToFile(const string& fileName) const;
    bool loadFromFile(const string& fileName);
    bool saveBinary(const string& fileName) const;
    bool loadBinary(const string& fileName);
};

#endif
