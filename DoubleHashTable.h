#ifndef DOUBLE_HASH_TABLE_H
#define DOUBLE_HASH_TABLE_H

#include "array.h"
#include <string>

using namespace std;

// Hash table with double hashing (Variant 15) built on MyArray.
class DoubleHashTable {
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
    DoubleHashTable();
    ~DoubleHashTable();
    DoubleHashTable(const DoubleHashTable&) = delete;
    DoubleHashTable& operator=(const DoubleHashTable&) = delete;

    void create();
    void insert(const string& key, const string& value);
    string get(const string& key) const;
    bool contains(const string& key) const;
    bool remove(const string& key);
    int getSize() const;
    void print() const;
    void swap(DoubleHashTable& other);

    bool saveToFile(const string& fileName) const;
    bool loadFromFile(const string& fileName);
    bool saveBinary(const string& fileName) const;
    bool loadBinary(const string& fileName);
};

#endif
