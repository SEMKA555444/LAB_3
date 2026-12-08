#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <string>

using namespace std;

// Singly linked list storing string elements.
class ForwardList {
private:
    struct Node {
        string value;
        Node* next;
        explicit Node(const string& val) : value(val), next(nullptr) {}
    };

    Node* head;

public:
    ForwardList();
    ~ForwardList();
    ForwardList(const ForwardList&) = delete;
    ForwardList& operator=(const ForwardList&) = delete;

    void create();
    void push_front(const string& val);
    void push_back(const string& val);
    void insert_after(const string& target, const string& val);
    void insert_before(const string& target, const string& val);
    void remove(const string& val);
    void pop_front();
    void pop_back();
    void remove_after(const string& target);
    void remove_before(const string& target);
    bool find(const string& val) const;
    void print() const;
    string get_first() const;
    string get_last() const;
    void swap(ForwardList& other);

    bool saveToFile(const string& fileName) const;
    bool loadFromFile(const string& fileName);
    bool saveBinary(const string& fileName) const;
    bool loadBinary(const string& fileName);
};

#endif
