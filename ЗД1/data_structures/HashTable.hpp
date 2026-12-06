#pragma once

#include "Array.hpp"
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

enum class CollisionMode {
    LinearProbing,
    DoubleHashing
};

namespace detail {
inline uint64_t splitMix64(uint64_t x) noexcept {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30U)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27U)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31U);
}

inline size_t hashRawKey(int key) noexcept {
    return static_cast<size_t>(splitMix64(static_cast<uint64_t>(static_cast<int64_t>(key))));
}

inline size_t hashRawKey(size_t key) noexcept {
    return static_cast<size_t>(splitMix64(static_cast<uint64_t>(key)));
}

inline size_t hashRawKey(char key) noexcept {
    return hashRawKey(static_cast<int>(static_cast<unsigned char>(key)));
}

inline size_t hashRawKey(const string& key) noexcept {
    uint64_t h = 14695981039346656037ULL;
    for (char ch : key) {
        const auto c = static_cast<unsigned char>(ch);
        h ^= static_cast<uint64_t>(c);
        h *= 1099511628211ULL;
    }
    return static_cast<size_t>(h);
}

template <typename K>
size_t hashAnyKey(const K& key) {
    return hash<K>{}(key);
}

inline size_t hashAnyKey(int key) noexcept {
    return hashRawKey(key);
}

inline size_t hashAnyKey(size_t key) noexcept {
    return hashRawKey(key);
}

inline size_t hashAnyKey(char key) noexcept {
    return hashRawKey(key);
}

inline size_t hashAnyKey(const string& key) noexcept {
    return hashRawKey(key);
}
} // namespace detail

template <typename K, typename V>
class HashTable {
private:
    enum class SlotState {
        Empty,
        Occupied,
        Deleted
    };

    struct Entry {
        K key{};
        V value{};
        SlotState state = SlotState::Empty;
    };

    Array<Entry> slots_;
    size_t capacity_;
    size_t count_;
    size_t deletedCount_;
    CollisionMode mode_;
    bool autoRehash_;
    mutable size_t totalInsertProbes_;
    mutable size_t totalFindProbes_;

    static bool isPrime(size_t n) noexcept {
        if (n < 2) return false;
        if (n == 2 || n == 3) return true;
        if (n % 2 == 0 || n % 3 == 0) return false;
        for (size_t i = 5; i * i <= n; i += 6) {
            if (n % i == 0 || n % (i + 2) == 0) {
                return false;
            }
        }
        return true;
    }

    static size_t nextPrime(size_t n) noexcept {
        size_t candidate = n < 3 ? 3 : n;
        if (candidate % 2 == 0) {
            ++candidate;
        }
        while (!isPrime(candidate)) {
            candidate += 2;
        }
        return candidate;
    }

    size_t hash1(const K& key) const {
        return detail::hashAnyKey(key) % capacity_;
    }

    size_t probeStep(const K& key) const {
        if (mode_ == CollisionMode::LinearProbing || capacity_ <= 2) {
            return 1;
        }
        size_t h = detail::hashAnyKey(key) ^ 0x9e3779b9U;
        return (h % (capacity_ - 1)) + 1;
    }

    void initEmptySlots(size_t cap) {
        slots_ = Array<Entry>(cap);
        for (size_t i = 0; i < cap; ++i) {
            slots_.pushBack(Entry{});
        }
        capacity_ = cap;
        count_ = 0;
        deletedCount_ = 0;
    }

public:
    explicit HashTable(size_t initialCapacity = 17,
                       CollisionMode mode = CollisionMode::DoubleHashing,
                       bool autoRehash = true)
        : slots_(initialCapacity > 2 ? initialCapacity : 17),
          capacity_(nextPrime(initialCapacity > 2 ? initialCapacity : 17)),
          count_(0),
          deletedCount_(0),
          mode_(mode),
          autoRehash_(autoRehash),
          totalInsertProbes_(0),
          totalFindProbes_(0) {
        initEmptySlots(capacity_);
    }

    bool insert(const K& key, const V& value) {
        if (autoRehash_ && (count_ + deletedCount_ + 1) * 100 >= capacity_ * 75) {
            size_t targetCap = (count_ * 100 >= capacity_ * 60)
                                   ? nextPrime(capacity_ * 2)
                                   : capacity_;
            rehash(targetCap);
        }

        if (count_ >= capacity_) {
            return false;
        }

        const size_t h1 = hash1(key);
        const size_t step = probeStep(key);
        bool hasDeletedSlot = false;
        size_t firstDeleted = 0;
        size_t probes = 0;

        for (size_t i = 0; i < capacity_; ++i) {
            ++probes;
            const size_t idx = (h1 + i * step) % capacity_;
            Entry& entry = slots_.at(idx);

            if (entry.state == SlotState::Occupied) {
                if (entry.key == key) {
                    entry.value = value;
                    totalInsertProbes_ += probes;
                    return true;
                }
            } else if (entry.state == SlotState::Deleted) {
                if (!hasDeletedSlot) {
                    hasDeletedSlot = true;
                    firstDeleted = idx;
                }
            } else {
                const size_t target = hasDeletedSlot ? firstDeleted : idx;
                Entry& dst = slots_.at(target);
                if (dst.state == SlotState::Deleted && deletedCount_ > 0) {
                    --deletedCount_;
                }
                dst.key = key;
                dst.value = value;
                dst.state = SlotState::Occupied;
                ++count_;
                totalInsertProbes_ += probes;
                return true;
            }
        }

        if (hasDeletedSlot) {
            Entry& dst = slots_.at(firstDeleted);
            if (deletedCount_ > 0) {
                --deletedCount_;
            }
            dst.key = key;
            dst.value = value;
            dst.state = SlotState::Occupied;
            ++count_;
            totalInsertProbes_ += probes;
            return true;
        }

        totalInsertProbes_ += probes;
        return false;
    }

    bool find(const K& key, V& outValue) const {
        if (capacity_ == 0) {
            return false;
        }
        const size_t h1 = hash1(key);
        const size_t step = probeStep(key);
        size_t probes = 0;

        for (size_t i = 0; i < capacity_; ++i) {
            ++probes;
            const size_t idx = (h1 + i * step) % capacity_;
            const Entry& entry = slots_.at(idx);

            if (entry.state == SlotState::Empty) {
                totalFindProbes_ += probes;
                return false;
            }
            if (entry.state == SlotState::Occupied && entry.key == key) {
                outValue = entry.value;
                totalFindProbes_ += probes;
                return true;
            }
        }

        totalFindProbes_ += probes;
        return false;
    }

    bool contains(const K& key) const {
        V dummy{};
        return find(key, dummy);
    }

    bool remove(const K& key) {
        if (capacity_ == 0 || count_ == 0) {
            return false;
        }
        const size_t h1 = hash1(key);
        const size_t step = probeStep(key);

        for (size_t i = 0; i < capacity_; ++i) {
            const size_t idx = (h1 + i * step) % capacity_;
            Entry& entry = slots_.at(idx);
            if (entry.state == SlotState::Empty) {
                return false;
            }
            if (entry.state == SlotState::Occupied && entry.key == key) {
                entry.key = K{};
                entry.value = V{};
                entry.state = SlotState::Deleted;
                --count_;
                ++deletedCount_;
                return true;
            }
        }
        return false;
    }

    void rehash(size_t newCapacity) {
        size_t target = nextPrime(newCapacity > count_ + 1 ? newCapacity : count_ + 1);
        vector<pair<K, V>> existing = entries();
        initEmptySlots(target);
        for (const auto& kv : existing) {
            insert(kv.first, kv.second);
        }
    }

    void clear() {
        for (size_t i = 0; i < capacity_; ++i) {
            slots_.at(i) = Entry{};
        }
        count_ = 0;
        deletedCount_ = 0;
        totalInsertProbes_ = 0;
        totalFindProbes_ = 0;
    }

    size_t size() const noexcept {
        return count_;
    }

    size_t capacity() const noexcept {
        return capacity_;
    }

    bool isEmpty() const noexcept {
        return count_ == 0;
    }

    double loadFactor() const noexcept {
        if (capacity_ == 0) {
            return 0.0;
        }
        return static_cast<double>(count_) / static_cast<double>(capacity_);
    }

    CollisionMode collisionMode() const noexcept {
        return mode_;
    }

    bool autoRehashEnabled() const noexcept {
        return autoRehash_;
    }

    size_t totalInsertProbes() const noexcept {
        return totalInsertProbes_;
    }

    size_t totalFindProbes() const noexcept {
        return totalFindProbes_;
    }

    void resetProbeStats() noexcept {
        totalInsertProbes_ = 0;
        totalFindProbes_ = 0;
    }

    vector<pair<K, V>> entries() const {
        vector<pair<K, V>> result;
        result.reserve(count_);
        for (size_t i = 0; i < capacity_; ++i) {
            const Entry& entry = slots_.at(i);
            if (entry.state == SlotState::Occupied) {
                result.emplace_back(entry.key, entry.value);
            }
        }
        return result;
    }

    void print(ostream& os = cout) const {
        if (count_ == 0) {
            os << "{}\n";
            return;
        }
        os << "{\n";
        for (size_t i = 0; i < capacity_; ++i) {
            const Entry& entry = slots_.at(i);
            if (entry.state == SlotState::Occupied) {
                os << "  [" << i << "] " << entry.key << " => " << entry.value << '\n';
            }
        }
        os << "}\n";
    }
};
