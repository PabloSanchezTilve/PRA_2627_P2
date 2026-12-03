#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "Dict.h"
#include "TableEntry.h"

#include "/home/pablo/PRA/practicas/practica1/parte1/ListLinked.h"

template <typename V>
class HashTable : public Dict<V> {

    private:
        int n;
        int max;
        ListLinked<TableEntry<V>>* table;

        int h(std::string key) {
            int sum = 0;
            for (size_t i = 0; i < key.length(); i++) {
                sum += static_cast<int>(key.at(i));
            }
            return sum % max;
        }

    public:
        HashTable(int size) {
            if (size <= 0) {
                throw std::runtime_error("Invalid HashTable size");
            }
            n = 0;
            max = size;
            table = new ListLinked<TableEntry<V>>[max];
        }

        ~HashTable() {
            delete[] table;
        }

        int capacity() {
            return max;
        }

        int entries() override {
            return n;
        }

        void insert(std::string key, V value) override {
            int pos = h(key);
            TableEntry<V> entry(key, value);
            if (table[pos].search(entry) != -1) {
                throw std::runtime_error("Key '" + key + "' already exists!");
            }
            table[pos].prepend(entry);
            n++;
        }

        V search(std::string key) override {
            int pos = h(key);
            TableEntry<V> entry(key);
            int idx = table[pos].search(entry);
            if (idx == -1) {
                throw std::runtime_error("Key '" + key + "' not found!");
            }
            return table[pos].get(idx).value;
        }

        V remove(std::string key) override {
            int pos = h(key);
            TableEntry<V> entry(key);
            int idx = table[pos].search(entry);
            if (idx == -1) {
                throw std::runtime_error("Key '" + key + "' not found!");
            }
            V val = table[pos].get(idx).value;
            table[pos].remove(idx);
            n--;
            return val;
        }

        V operator[](std::string key) {
            return search(key);
        }

        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &ht) {
            out << "HashTable [entries: " << ht.n << ", capacity: " << ht.max << "]\n";
            for (int i = 0; i < ht.max; i++) {
                out << "--- Cubeta " << i << " ---\n";
                out << ht.table[i] << "\n";
            }
            return out;
        }
};

#endif
