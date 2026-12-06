#pragma once

#include "database.hpp"
#include <cstdint>
#include <istream>
#include <ostream>
#include <string>

using namespace std;

class BinarySerializer {
private:
    static void writeU8(ostream& os, uint8_t val);
    static void writeU32(ostream& os, uint32_t val);
    static void writeF64(ostream& os, double val);
    static void writeString(ostream& os, const string& s);
    static void writeValue(ostream& os, const Value& v);

    static bool readU8(istream& is, uint8_t& out);
    static bool readU32(istream& is, uint32_t& out);
    static bool readF64(istream& is, double& out);
    static bool readString(istream& is, string& out);
    static bool readValue(istream& is, Value& out);

public:
    static bool serializeArray(ostream& os, const Array<Value>& arr);
    static bool deserializeArray(istream& is, Array<Value>& arr);

    static bool serializeOneLinkedList(ostream& os, const OneLinkedList<Value>& list);
    static bool deserializeOneLinkedList(istream& is, OneLinkedList<Value>& list);

    static bool serializeDoublyLinkedList(ostream& os, const DoublyLinkedList<Value>& list);
    static bool deserializeDoublyLinkedList(istream& is, DoublyLinkedList<Value>& list);

    static bool serializeStack(ostream& os, const Stack<Value>& st);
    static bool deserializeStack(istream& is, Stack<Value>& st);

    static bool serializeQueue(ostream& os, const Queue<Value>& q);
    static bool deserializeQueue(istream& is, Queue<Value>& q);

    static bool serializeHashTable(ostream& os, const HashTable<string, Value>& ht);
    static bool deserializeHashTable(istream& is, HashTable<string, Value>& ht);

    static bool serializeTree(ostream& os, const CompleteBinaryTree& tree);
    static bool deserializeTree(istream& is, CompleteBinaryTree& tree);

    static bool saveDatabase(const Database& db, const string& filename);
    static bool loadDatabase(Database& db, const string& filename);
};

class TextSerializer {
private:
    static string escapeString(const string& s);
    static string formatTypedValue(const Value& v);
    static bool parseTypedValue(const string& token, Value& out);
    static bool parseQuotedString(const string& token, string& out);
    static vector<string> splitTokens(const string& line);

public:
    static string serializeArray(const string& name, const Array<Value>& arr);
    static string serializeOneLinkedList(const string& name, const OneLinkedList<Value>& list);
    static string serializeDoublyLinkedList(const string& name, const DoublyLinkedList<Value>& list);
    static string serializeStack(const string& name, const Stack<Value>& st);
    static string serializeQueue(const string& name, const Queue<Value>& q);
    static string serializeHashTable(const string& name, const HashTable<string, Value>& ht);
    static string serializeTree(const string& name, const CompleteBinaryTree& tree);

    static bool saveDatabase(const Database& db, const string& filename);
    static bool loadDatabase(Database& db, const string& filename);
};
