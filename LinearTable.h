#ifndef LINEAR_TABLE_H
#define LINEAR_TABLE_H

#include "array.h"
#include <string>

using namespace std;

// Hash table with linear probing (Variant 15) built on MyArray.
class LinearTable {
private:
    MyArray keys;
    MyArray values;
    MyArray states;
    int capacity;
    int size;
    int deletedCount;

    void initBuckets(int newCap);
    void rehash(int newCap);
    int findSlot(const string& key) const;

public:
    LinearTable();
    ~LinearTable();
    LinearTable(const LinearTable&) = delete;
    LinearTable& operator=(const LinearTable&) = delete;

    void create();
    void insert(const string& key, const string& value);
    string get(const string& key) const;
    bool contains(const string& key) const;
    bool remove(const string& key);
    int getSize() const;
    void print() const;
    void swap(LinearTable& other);

    bool saveToFile(const string& fileName) const;
    bool loadFromFile(const string& fileName);
    bool saveBinary(const string& fileName) const;
    bool loadBinary(const string& fileName);
};

#endif
