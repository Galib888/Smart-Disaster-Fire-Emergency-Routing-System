#pragma once

#include <cstddef>
#include <functional>

// A small separate-chaining hash table. Keys and values are stored in linked nodes.
template <typename Key, typename Value>
class HashTable {
private:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
        Entry(const Key& keyValue, const Value& storedValue, Entry* nextEntry)
            : key(keyValue), value(storedValue), next(nextEntry) {}
    };

    Entry** buckets;
    std::size_t bucketCount;
    std::size_t count;

    std::size_t index_for(const Key& key) const {
        return std::hash<Key>{}(key) % bucketCount;
    }

    void resize() {
        const std::size_t newBucketCount = bucketCount * 2 + 1;
        Entry** newBuckets = new Entry*[newBucketCount]();
        for (std::size_t i = 0; i < bucketCount; ++i) {
            Entry* current = buckets[i];
            while (current != nullptr) {
                Entry* next = current->next;
                const std::size_t newIndex = std::hash<Key>{}(current->key) % newBucketCount;
                current->next = newBuckets[newIndex];
                newBuckets[newIndex] = current;
                current = next;
            }
        }
        delete[] buckets;
        buckets = newBuckets;
        bucketCount = newBucketCount;
    }

public:
    explicit HashTable(std::size_t size = 31)
        : buckets(nullptr), bucketCount(size == 0 ? 1 : size), count(0) {
        buckets = new Entry*[bucketCount]();
    }

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    std::size_t size() const { return count; }
    bool is_empty() const { return count == 0; }

    // Insert a new key or replace the value for an existing key.
    void put(const Key& key, const Value& value) {
        const std::size_t index = index_for(key);
        for (Entry* current = buckets[index]; current != nullptr; current = current->next) {
            if (current->key == key) {
                current->value = value;
                return;
            }
        }
        buckets[index] = new Entry(key, value, buckets[index]);
        ++count;
        if (count * 4 > bucketCount * 3) resize();
    }

    bool get(const Key& key, Value& value) const {
        for (Entry* current = buckets[index_for(key)]; current != nullptr; current = current->next) {
            if (current->key == key) {
                value = current->value;
                return true;
            }
        }
        return false;
    }

    bool remove(const Key& key) {
        const std::size_t index = index_for(key);
        Entry* current = buckets[index];
        Entry* previous = nullptr;
        while (current != nullptr) {
            if (current->key == key) {
                if (previous == nullptr) buckets[index] = current->next;
                else previous->next = current->next;
                delete current;
                --count;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }

    ~HashTable() {
        for (std::size_t i = 0; i < bucketCount; ++i) {
            Entry* current = buckets[i];
            while (current != nullptr) {
                Entry* next = current->next;
                delete current;
                current = next;
            }
        }
        delete[] buckets;
    }
};
