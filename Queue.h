#ifndef QUEUE_H
#define QUEUE_H

#include <string>

using namespace std;

// Circular-buffer FIFO queue storing strings.
class MyQueue {
private:
    string* data;
    int head;
    int tail;
    int size;
    int capacity;

    void resize();

public:
    MyQueue();
    ~MyQueue();
    MyQueue(const MyQueue&) = delete;
    MyQueue& operator=(const MyQueue&) = delete;

    void create();
    void push(const string& val);
    string pop();
    string peek() const;
    bool empty() const;
    int getSize() const;
    void print() const;
    void swap(MyQueue& other);

    bool saveToFile(const string& fileName) const;
    bool loadFromFile(const string& fileName);
    bool saveBinary(const string& fileName) const;
    bool loadBinary(const string& fileName);
};

#endif
