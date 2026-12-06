#pragma once

#include "data_structures/Array.hpp"
#include "data_structures/CompleteBinaryTree.hpp"
#include "data_structures/DoublyLinkedList.hpp"
#include "data_structures/HashTable.hpp"
#include "data_structures/OneLinkedList.hpp"
#include "data_structures/Queue.hpp"
#include "data_structures/Stack.hpp"
#include "value.hpp"

#include <map>
#include <string>
#include <vector>

using namespace std;

class Database {
private:
    map<string, Array<Value>> arrays_;
    map<string, OneLinkedList<Value>> singleLists_;
    map<string, DoublyLinkedList<Value>> doubleLists_;
    map<string, Stack<Value>> stacks_;
    map<string, Queue<Value>> queues_;
    map<string, HashTable<string, Value>> hashTables_;
    map<string, CompleteBinaryTree> trees_;

    bool execPrintCmd(const vector<string>& tokens) const;
    bool execArrayCmd(const string& cmd, const vector<string>& tokens, bool& modified);
    bool execSingleListCmd(const string& cmd, const vector<string>& tokens, bool& modified);
    bool execDoubleListCmd(const string& cmd, const vector<string>& tokens, bool& modified);
    bool execStackCmd(const string& cmd, const vector<string>& tokens, bool& modified);
    bool execQueueCmd(const string& cmd, const vector<string>& tokens, bool& modified);
    bool execHashCmd(const string& cmd, const vector<string>& tokens, bool& modified);
    bool execTreeCmd(const string& cmd, const vector<string>& tokens, bool& modified);

public:
    Database() = default;

    void clearAll() noexcept;

    Array<Value>& getOrCreateArray(const string& name);
    OneLinkedList<Value>& getOrCreateSingleList(const string& name);
    DoublyLinkedList<Value>& getOrCreateDoubleList(const string& name);
    Stack<Value>& getOrCreateStack(const string& name);
    Queue<Value>& getOrCreateQueue(const string& name);
    HashTable<string, Value>& getOrCreateHashTable(
        const string& name,
        CollisionMode mode = CollisionMode::DoubleHashing);
    CompleteBinaryTree& getOrCreateTree(const string& name);

    const map<string, Array<Value>>& arrays() const noexcept;
    const map<string, OneLinkedList<Value>>& singleLists() const noexcept;
    const map<string, DoublyLinkedList<Value>>& doubleLists() const noexcept;
    const map<string, Stack<Value>>& stacks() const noexcept;
    const map<string, Queue<Value>>& queues() const noexcept;
    const map<string, HashTable<string, Value>>& hashTables() const noexcept;
    const map<string, CompleteBinaryTree>& trees() const noexcept;

    bool loadFile(const string& filename);
    bool saveFile(const string& filename) const;
    bool executeQuery(const string& queryStr, bool& modified);
};
