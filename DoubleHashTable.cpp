#include "DoubleHashTable.h"
#include <cstdint>
#include <fstream>
#include <iostream>

using namespace std;

namespace {
const string STATE_EMPTY = "0";
const string STATE_OCCUPIED = "1";
const string STATE_DELETED = "2";

bool isPrime(int n) {
    if (n < 2) {
        return false;
    }
    for (int i = 2; i * i <= n; ++i) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}

int nextPrime(int n) {
    int candidate = (n <= 2) ? 2 : (n % 2 == 0 ? n + 1 : n);
    while (!isPrime(candidate)) {
        candidate += 2;
    }
    return candidate;
}

uint32_t hashPrimary(const string& key, uint32_t mod) {
    uint32_t h = 2166136261u;
    for (char ch : key) {
        h ^= static_cast<unsigned char>(ch);
        h *= 16777619u;
    }
    return h % mod;
}

uint32_t hashSecondary(const string& key, uint32_t mod) {
    uint32_t h = 5381u;
    for (char ch : key) {
        h = h * 33u + static_cast<unsigned char>(ch);
    }
    return 1u + (h % (mod - 1u));
}
} // namespace

DoubleHashTable::DoubleHashTable() : capacity(0), size(0), deletedCount(0) {
    initBuckets(11);
}

DoubleHashTable::~DoubleHashTable() {
    keys.create();
    values.create();
    states.create();
}

void DoubleHashTable::initBuckets(int newCap) {
    keys.create();
    values.create();
    states.create();
    capacity = newCap;
    size = 0;
    deletedCount = 0;
    for (int i = 0; i < capacity; ++i) {
        keys.push_back("");
        values.push_back("");
        states.push_back(STATE_EMPTY);
    }
}

void DoubleHashTable::create() {
    initBuckets(11);
}

void DoubleHashTable::rehash(int newCap) {
    MyArray oldKeys;
    MyArray oldValues;
    MyArray oldStates;
    oldKeys.swap(keys);
    oldValues.swap(values);
    oldStates.swap(states);
    int oldCap = capacity;

    initBuckets(nextPrime(newCap));
    for (int i = 0; i < oldCap; ++i) {
        if (oldStates.get(i) == STATE_OCCUPIED) {
            insert(oldKeys.get(i), oldValues.get(i));
        }
    }
}

int DoubleHashTable::findSlot(const string& key) const {
    uint32_t mod = static_cast<uint32_t>(capacity);
    uint32_t h1 = hashPrimary(key, mod);
    uint32_t h2 = hashSecondary(key, mod);

    for (int step = 0; step < capacity; ++step) {
        uint64_t pos = (static_cast<uint64_t>(h1) +
                        static_cast<uint64_t>(step) * static_cast<uint64_t>(h2)) %
                       mod;
        int idx = static_cast<int>(pos);
        const string st = states.get(idx);
        if (st == STATE_EMPTY) {
            return -1;
        }
        if (st == STATE_OCCUPIED && keys.get(idx) == key) {
            return idx;
        }
    }
    return -1;
}

void DoubleHashTable::insert(const string& key, const string& value) {
    if ((size + deletedCount + 1) * 10 >= capacity * 7) {
        rehash(capacity * 2);
    }

    uint32_t mod = static_cast<uint32_t>(capacity);
    uint32_t h1 = hashPrimary(key, mod);
    uint32_t h2 = hashSecondary(key, mod);
    int firstDeleted = -1;

    for (int step = 0; step < capacity; ++step) {
        uint64_t pos = (static_cast<uint64_t>(h1) +
                        static_cast<uint64_t>(step) * static_cast<uint64_t>(h2)) %
                       mod;
        int idx = static_cast<int>(pos);
        const string st = states.get(idx);

        if (st == STATE_EMPTY) {
            int target = (firstDeleted != -1) ? firstDeleted : idx;
            if (firstDeleted != -1) {
                --deletedCount;
            }
            keys.set(target, key);
            values.set(target, value);
            states.set(target, STATE_OCCUPIED);
            ++size;
            return;
        }
        if (st == STATE_DELETED && firstDeleted == -1) {
            firstDeleted = idx;
        } else if (st == STATE_OCCUPIED && keys.get(idx) == key) {
            values.set(idx, value);
            return;
        }
    }

    if (firstDeleted != -1) {
        --deletedCount;
        keys.set(firstDeleted, key);
        values.set(firstDeleted, value);
        states.set(firstDeleted, STATE_OCCUPIED);
        ++size;
    }
}

string DoubleHashTable::get(const string& key) const {
    int idx = findSlot(key);
    if (idx == -1) {
        return "NOT_FOUND";
    }
    return values.get(idx);
}

bool DoubleHashTable::contains(const string& key) const {
    return findSlot(key) != -1;
}

bool DoubleHashTable::remove(const string& key) {
    int idx = findSlot(key);
    if (idx == -1) {
        return false;
    }
    keys.set(idx, "");
    values.set(idx, "");
    states.set(idx, STATE_DELETED);
    --size;
    ++deletedCount;
    return true;
}

int DoubleHashTable::getSize() const {
    return size;
}

void DoubleHashTable::print() const {
    if (size == 0) {
        cout << "[EMPTY DOUBLE HASH TABLE]" << endl;
        return;
    }
    for (int i = 0; i < capacity; ++i) {
        if (states.get(i) == STATE_OCCUPIED) {
            cout << "[" << i << "] " << keys.get(i) << " => " << values.get(i) << endl;
        }
    }
}

void DoubleHashTable::swap(DoubleHashTable& other) {
    keys.swap(other.keys);
    values.swap(other.values);
    states.swap(other.states);

    int tmpCap = capacity;
    capacity = other.capacity;
    other.capacity = tmpCap;

    int tmpSize = size;
    size = other.size;
    other.size = tmpSize;

    int tmpDel = deletedCount;
    deletedCount = other.deletedCount;
    other.deletedCount = tmpDel;
}

bool DoubleHashTable::saveToFile(const string& fileName) const {
    ofstream out(fileName);
    if (!out) {
        return false;
    }
    out << "H\n";
    for (int i = 0; i < capacity; ++i) {
        if (states.get(i) == STATE_OCCUPIED) {
            out << keys.get(i) << "\n" << values.get(i) << "\n";
        }
    }
    return out.good();
}

bool DoubleHashTable::loadFromFile(const string& fileName) {
    ifstream in(fileName);
    if (!in) {
        return false;
    }
    string type;
    if (!getline(in, type) || type != "H") {
        return false;
    }
    DoubleHashTable loaded;
    string key;
    string val;
    while (getline(in, key)) {
        if (!getline(in, val)) {
            return false;
        }
        loaded.insert(key, val);
    }
    swap(loaded);
    return true;
}

bool DoubleHashTable::saveBinary(const string& fileName) const {
    ofstream out(fileName, ios::binary);
    if (!out) {
        return false;
    }
    out.write("H", 1);
    uint32_t count = static_cast<uint32_t>(size);
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (int i = 0; i < capacity; ++i) {
        if (states.get(i) == STATE_OCCUPIED) {
            string k = keys.get(i);
            string v = values.get(i);
            uint32_t kLen = static_cast<uint32_t>(k.size());
            uint32_t vLen = static_cast<uint32_t>(v.size());
            out.write(reinterpret_cast<const char*>(&kLen), sizeof(kLen));
            if (kLen > 0) {
                out.write(k.data(), static_cast<streamsize>(kLen));
            }
            out.write(reinterpret_cast<const char*>(&vLen), sizeof(vLen));
            if (vLen > 0) {
                out.write(v.data(), static_cast<streamsize>(vLen));
            }
        }
    }
    return out.good();
}

bool DoubleHashTable::loadBinary(const string& fileName) {
    ifstream in(fileName, ios::binary);
    if (!in) {
        return false;
    }
    char type = 0;
    if (!in.read(&type, 1) || type != 'H') {
        return false;
    }
    uint32_t count = 0;
    if (!in.read(reinterpret_cast<char*>(&count), sizeof(count))) {
        return false;
    }
    DoubleHashTable loaded;
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t kLen = 0;
        if (!in.read(reinterpret_cast<char*>(&kLen), sizeof(kLen))) {
            return false;
        }
        string k(static_cast<size_t>(kLen), '\0');
        if (kLen > 0 && !in.read(&k[0], static_cast<streamsize>(kLen))) {
            return false;
        }
        uint32_t vLen = 0;
        if (!in.read(reinterpret_cast<char*>(&vLen), sizeof(vLen))) {
            return false;
        }
        string v(static_cast<size_t>(vLen), '\0');
        if (vLen > 0 && !in.read(&v[0], static_cast<streamsize>(vLen))) {
            return false;
        }
        loaded.insert(k, v);
    }
    swap(loaded);
    return true;
}
