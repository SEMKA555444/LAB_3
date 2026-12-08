#include "doublyList.h"
#include <cstdint>
#include <fstream>
#include <iostream>

using namespace std;

DoubleList::DoubleList() : head(nullptr), tail(nullptr) {}

DoubleList::~DoubleList() {
    create();
}

void DoubleList::create() {
    while (head) {
        Node* tmp = head;
        head = head->next;
        delete tmp;
    }
    tail = nullptr;
}

void DoubleList::push_front(const string& val) {
    Node* newNode = new Node(val);
    if (!head) {
        head = tail = newNode;
        return;
    }
    newNode->next = head;
    head->prev = newNode;
    head = newNode;
}

void DoubleList::push_back(const string& val) {
    Node* newNode = new Node(val);
    if (!tail) {
        head = tail = newNode;
        return;
    }
    newNode->prev = tail;
    tail->next = newNode;
    tail = newNode;
}

void DoubleList::insert_after(const string& target, const string& val) {
    Node* cur = head;
    while (cur && cur->value != target) {
        cur = cur->next;
    }
    if (!cur) {
        return;
    }
    Node* newNode = new Node(val);
    newNode->next = cur->next;
    newNode->prev = cur;
    if (cur->next) {
        cur->next->prev = newNode;
    } else {
        tail = newNode;
    }
    cur->next = newNode;
}

void DoubleList::insert_before(const string& target, const string& val) {
    Node* cur = head;
    while (cur && cur->value != target) {
        cur = cur->next;
    }
    if (!cur) {
        return;
    }
    Node* newNode = new Node(val);
    newNode->prev = cur->prev;
    newNode->next = cur;
    if (cur->prev) {
        cur->prev->next = newNode;
    } else {
        head = newNode;
    }
    cur->prev = newNode;
}

void DoubleList::remove(const string& val) {
    Node* cur = head;
    while (cur) {
        if (cur->value == val) {
            if (cur->prev) {
                cur->prev->next = cur->next;
            } else {
                head = cur->next;
            }
            if (cur->next) {
                cur->next->prev = cur->prev;
            } else {
                tail = cur->prev;
            }
            delete cur;
            return;
        }
        cur = cur->next;
    }
}

void DoubleList::pop_front() {
    if (!head) {
        return;
    }
    Node* tmp = head;
    head = head->next;
    if (head) {
        head->prev = nullptr;
    } else {
        tail = nullptr;
    }
    delete tmp;
}

void DoubleList::pop_back() {
    if (!tail) {
        return;
    }
    Node* tmp = tail;
    tail = tail->prev;
    if (tail) {
        tail->next = nullptr;
    } else {
        head = nullptr;
    }
    delete tmp;
}

void DoubleList::remove_after(const string& target) {
    Node* cur = head;
    while (cur && cur->value != target) {
        cur = cur->next;
    }
    if (cur && cur->next) {
        Node* tmp = cur->next;
        cur->next = tmp->next;
        if (tmp->next) {
            tmp->next->prev = cur;
        } else {
            tail = cur;
        }
        delete tmp;
    }
}

void DoubleList::remove_before(const string& target) {
    Node* cur = head;
    while (cur && cur->value != target) {
        cur = cur->next;
    }
    if (cur && cur->prev) {
        Node* tmp = cur->prev;
        cur->prev = tmp->prev;
        if (tmp->prev) {
            tmp->prev->next = cur;
        } else {
            head = cur;
        }
        delete tmp;
    }
}

bool DoubleList::find(const string& val) const {
    Node* cur = head;
    while (cur) {
        if (cur->value == val) {
            return true;
        }
        cur = cur->next;
    }
    return false;
}

void DoubleList::print() const {
    if (!head) {
        cout << "-> EMPTY" << endl;
        return;
    }
    cout << "-> ";
    Node* cur = head;
    while (cur) {
        cout << cur->value << " ";
        cur = cur->next;
    }
    cout << endl;
}

string DoubleList::get_first() const {
    return head ? head->value : "EMPTY";
}

string DoubleList::get_last() const {
    return tail ? tail->value : "EMPTY";
}

void DoubleList::swap(DoubleList& other) {
    Node* tmpHead = head;
    head = other.head;
    other.head = tmpHead;

    Node* tmpTail = tail;
    tail = other.tail;
    other.tail = tmpTail;
}

bool DoubleList::saveToFile(const string& fileName) const {
    ofstream out(fileName);
    if (!out) {
        return false;
    }
    out << "D\n";
    Node* cur = head;
    while (cur) {
        out << cur->value << "\n";
        cur = cur->next;
    }
    return out.good();
}

bool DoubleList::loadFromFile(const string& fileName) {
    ifstream in(fileName);
    if (!in) {
        return false;
    }
    string type;
    if (!getline(in, type) || type != "D") {
        return false;
    }
    DoubleList loaded;
    string line;
    while (getline(in, line)) {
        loaded.push_back(line);
    }
    swap(loaded);
    return true;
}

bool DoubleList::saveBinary(const string& fileName) const {
    ofstream out(fileName, ios::binary);
    if (!out) {
        return false;
    }
    out.write("D", 1);
    uint32_t count = 0;
    for (Node* cur = head; cur; cur = cur->next) {
        ++count;
    }
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (Node* cur = head; cur; cur = cur->next) {
        uint32_t len = static_cast<uint32_t>(cur->value.size());
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        if (len > 0) {
            out.write(cur->value.data(), static_cast<streamsize>(len));
        }
    }
    return out.good();
}

bool DoubleList::loadBinary(const string& fileName) {
    ifstream in(fileName, ios::binary);
    if (!in) {
        return false;
    }
    char type = 0;
    if (!in.read(&type, 1) || type != 'D') {
        return false;
    }
    uint32_t count = 0;
    if (!in.read(reinterpret_cast<char*>(&count), sizeof(count))) {
        return false;
    }
    DoubleList loaded;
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
