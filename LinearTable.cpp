#include "LinearTable.h"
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

uint32_t computeHash(const string& key, uint32_t mod) {
    uint32_t h = 2166136261u;
    for (char ch : key) {
        h ^= static_cast<unsigned char>(ch);
        h *= 16777619u;
    }
    return h % mod;
}
} // namespace

LinearTable::LinearTable() : capacity(0), size(0), deletedCount(0) {
    initBuckets(11);
}

LinearTable::~LinearTable() {
    keys.create();
    values.create();
    states.create();
}

void LinearTable::initBuckets(int newCap) {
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

void LinearTable::create() {
    initBuckets(11);
}

void LinearTable::rehash(int newCap) {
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

int LinearTable::findSlot(const string& key) const {
    uint32_t start = computeHash(key, static_cast<uint32_t>(capacity));
    for (int step = 0; step < capacity; ++step) {
        int idx = static_cast<int>((start + static_cast<uint32_t>(step)) %
                                   static_cast<uint32_t>(capacity));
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

void LinearTable::insert(const string& key, const string& value) {
    if ((size + deletedCount + 1) * 10 >= capacity * 7) {
        rehash(capacity * 2);
    }

    uint32_t start = computeHash(key, static_cast<uint32_t>(capacity));
    int firstDeleted = -1;

    for (int step = 0; step < capacity; ++step) {
        int idx = static_cast<int>((start + static_cast<uint32_t>(step)) %
                                   static_cast<uint32_t>(capacity));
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

string LinearTable::get(const string& key) const {
    int idx = findSlot(key);
    if (idx == -1) {
        return "NOT_FOUND";
    }
    return values.get(idx);
}

bool LinearTable::contains(const string& key) const {
    return findSlot(key) != -1;
}

bool LinearTable::remove(const string& key) {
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

int LinearTable::getSize() const {
    return size;
}

void LinearTable::print() const {
    if (size == 0) {
        cout << "[EMPTY LINEAR TABLE]" << endl;
        return;
    }
    for (int i = 0; i < capacity; ++i) {
        if (states.get(i) == STATE_OCCUPIED) {
            cout << "[" << i << "] " << keys.get(i) << " => " << values.get(i) << endl;
        }
    }
}

void LinearTable::swap(LinearTable& other) {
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

bool LinearTable::saveToFile(const string& fileName) const {
    ofstream out(fileName);
    if (!out) {
        return false;
    }
    out << "P\n";
    for (int i = 0; i < capacity; ++i) {
        if (states.get(i) == STATE_OCCUPIED) {
            out << keys.get(i) << "\n" << values.get(i) << "\n";
        }
    }
    return out.good();
}

bool LinearTable::loadFromFile(const string& fileName) {
    ifstream in(fileName);
    if (!in) {
        return false;
    }
    string type;
    if (!getline(in, type) || type != "P") {
        return false;
    }
    LinearTable loaded;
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

bool LinearTable::saveBinary(const string& fileName) const {
    ofstream out(fileName, ios::binary);
    if (!out) {
        return false;
    }
    out.write("P", 1);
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

bool LinearTable::loadBinary(const string& fileName) {
    ifstream in(fileName, ios::binary);
    if (!in) {
        return false;
    }
    char type = 0;
    if (!in.read(&type, 1) || type != 'P') {
        return false;
    }
    uint32_t count = 0;
    if (!in.read(reinterpret_cast<char*>(&count), sizeof(count))) {
        return false;
    }
    LinearTable loaded;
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
