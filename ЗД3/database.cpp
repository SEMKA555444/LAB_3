#include "database.hpp"

#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

void Database::clearAll() noexcept {
    arrays_.clear();
    singleLists_.clear();
    doubleLists_.clear();
    stacks_.clear();
    queues_.clear();
    hashTables_.clear();
    trees_.clear();
}

Array<Value>& Database::getOrCreateArray(const string& name) {
    return arrays_[name];
}

OneLinkedList<Value>& Database::getOrCreateSingleList(const string& name) {
    return singleLists_[name];
}

DoublyLinkedList<Value>& Database::getOrCreateDoubleList(const string& name) {
    return doubleLists_[name];
}

Stack<Value>& Database::getOrCreateStack(const string& name) {
    return stacks_[name];
}

Queue<Value>& Database::getOrCreateQueue(const string& name) {
    return queues_[name];
}

HashTable<string, Value>& Database::getOrCreateHashTable(const string& name, CollisionMode mode) {
    auto it = hashTables_.find(name);
    if (it == hashTables_.end()) {
        auto inserted = hashTables_.emplace(name, HashTable<string, Value>(17, mode));
        return inserted.first->second;
    }
    return it->second;
}

CompleteBinaryTree& Database::getOrCreateTree(const string& name) {
    return trees_[name];
}

const map<string, Array<Value>>& Database::arrays() const noexcept { return arrays_; }
const map<string, OneLinkedList<Value>>& Database::singleLists() const noexcept { return singleLists_; }
const map<string, DoublyLinkedList<Value>>& Database::doubleLists() const noexcept { return doubleLists_; }
const map<string, Stack<Value>>& Database::stacks() const noexcept { return stacks_; }
const map<string, Queue<Value>>& Database::queues() const noexcept { return queues_; }
const map<string, HashTable<string, Value>>& Database::hashTables() const noexcept { return hashTables_; }
const map<string, CompleteBinaryTree>& Database::trees() const noexcept { return trees_; }

bool Database::loadFile(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        return false;
    }

    clearAll();
    string line;
    while (getline(in, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }
        vector<string> tokens = Value::tokenize(line);
        if (tokens.size() < 2) {
            continue;
        }

        const string kind = Value::toUpper(tokens[0]);
        const string& name = tokens[1];

        if (kind == "M" || kind == "ARRAY") {
            Array<Value>& arr = getOrCreateArray(name);
            for (size_t i = 2; i < tokens.size(); ++i) {
                arr.pushBack(Value::parse(tokens[i]));
            }
        } else if (kind == "F" || kind == "SLIST") {
            OneLinkedList<Value>& list = getOrCreateSingleList(name);
            for (size_t i = 2; i < tokens.size(); ++i) {
                list.pushBack(Value::parse(tokens[i]));
            }
        } else if (kind == "L" || kind == "DLIST") {
            DoublyLinkedList<Value>& list = getOrCreateDoubleList(name);
            for (size_t i = 2; i < tokens.size(); ++i) {
                list.pushBack(Value::parse(tokens[i]));
            }
        } else if (kind == "S" || kind == "STACK") {
            Stack<Value>& st = getOrCreateStack(name);
            for (size_t i = 2; i < tokens.size(); ++i) {
                st.push(Value::parse(tokens[i]));
            }
        } else if (kind == "Q" || kind == "QUEUE") {
            Queue<Value>& q = getOrCreateQueue(name);
            for (size_t i = 2; i < tokens.size(); ++i) {
                q.push(Value::parse(tokens[i]));
            }
        } else if (kind == "H" || kind == "HASH") {
            CollisionMode mode = CollisionMode::DoubleHashing;
            size_t startIdx = 2;
            if (tokens.size() >= 3 && (tokens[2] == "LP" || tokens[2] == "DH")) {
                mode = (tokens[2] == "LP") ? CollisionMode::LinearProbing : CollisionMode::DoubleHashing;
                startIdx = 3;
            }
            HashTable<string, Value>& ht = getOrCreateHashTable(name, mode);
            for (size_t i = startIdx; i + 1 < tokens.size(); i += 2) {
                ht.insert(tokens[i], Value::parse(tokens[i + 1]));
            }
        } else if (kind == "T" || kind == "TREE") {
            CompleteBinaryTree& tree = getOrCreateTree(name);
            for (size_t i = 2; i < tokens.size(); ++i) {
                double num = 0.0;
                if (Value::parseDoubleStrict(tokens[i], num)) {
                    tree.insert(num);
                }
            }
        }
    }
    return true;
}

bool Database::saveFile(const string& filename) const {
    ofstream out(filename);
    if (!out.is_open()) {
        cerr << "Error: cannot open file for writing: " << filename << '\n';
        return false;
    }

    out << "# DBMS Data File (LR3 OOP)\n";

    for (const auto& kv : arrays_) {
        if (kv.second.isEmpty()) continue;
        out << "M " << Value::formatToken(kv.first);
        for (const Value& v : kv.second.toVector()) {
            out << ' ' << v.formatForFile();
        }
        out << '\n';
    }

    for (const auto& kv : singleLists_) {
        if (kv.second.isEmpty()) continue;
        out << "F " << Value::formatToken(kv.first);
        for (const Value& v : kv.second.toVector()) {
            out << ' ' << v.formatForFile();
        }
        out << '\n';
    }

    for (const auto& kv : doubleLists_) {
        if (kv.second.isEmpty()) continue;
        out << "L " << Value::formatToken(kv.first);
        for (const Value& v : kv.second.toVector()) {
            out << ' ' << v.formatForFile();
        }
        out << '\n';
    }

    for (const auto& kv : stacks_) {
        if (kv.second.isEmpty()) continue;
        out << "S " << Value::formatToken(kv.first);
        for (const Value& v : kv.second.toVectorBottomToTop()) {
            out << ' ' << v.formatForFile();
        }
        out << '\n';
    }

    for (const auto& kv : queues_) {
        if (kv.second.isEmpty()) continue;
        out << "Q " << Value::formatToken(kv.first);
        for (const Value& v : kv.second.toVector()) {
            out << ' ' << v.formatForFile();
        }
        out << '\n';
    }

    for (const auto& kv : hashTables_) {
        if (kv.second.isEmpty()) continue;
        out << "H " << Value::formatToken(kv.first)
            << (kv.second.collisionMode() == CollisionMode::LinearProbing ? " LP" : " DH");
        for (const auto& entry : kv.second.entries()) {
            out << ' ' << Value::formatToken(entry.first) << ' ' << entry.second.formatForFile();
        }
        out << '\n';
    }

    for (const auto& kv : trees_) {
        if (kv.second.isEmpty()) continue;
        out << "T " << Value::formatToken(kv.first);
        for (double num : kv.second.toBfsVector()) {
            out << ' ' << num;
        }
        out << '\n';
    }

    return true;
}

bool Database::execPrintCmd(const vector<string>& tokens) const {
    if (tokens.size() < 2) {
        cerr << "Usage: PRINT <name>\n";
        return false;
    }
    const string& name = tokens[1];
    if (trees_.find(name) != trees_.end()) {
        cout << "Tree [" << name << "]:\n";
        trees_.at(name).printTree();
        return true;
    }
    if (arrays_.find(name) != arrays_.end()) {
        cout << "Array [" << name << "]: ";
        arrays_.at(name).print();
        return true;
    }
    if (singleLists_.find(name) != singleLists_.end()) {
        cout << "SinglyLinkedList [" << name << "]:\n";
        singleLists_.at(name).print();
        return true;
    }
    if (doubleLists_.find(name) != doubleLists_.end()) {
        cout << "DoublyLinkedList [" << name << "]:\n";
        doubleLists_.at(name).print();
        return true;
    }
    if (stacks_.find(name) != stacks_.end()) {
        cout << "Stack [" << name << "]:\n";
        stacks_.at(name).print();
        return true;
    }
    if (queues_.find(name) != queues_.end()) {
        cout << "Queue [" << name << "]:\n";
        queues_.at(name).print();
        return true;
    }
    if (hashTables_.find(name) != hashTables_.end()) {
        cout << "HashTable [" << name << "]:\n";
        hashTables_.at(name).print();
        return true;
    }
    cout << "Structure '" << name << "' not found\n";
    return false;
}

bool Database::execArrayCmd(const string& cmd, const vector<string>& tokens, bool& modified) {
    if (cmd == "MPUSH_BACK" || cmd == "MPUSH") {
        if (tokens.size() < 3) {
            cerr << "Usage: MPUSH_BACK <name> <value>\n";
            return false;
        }
        Value val = Value::parse(tokens[2]);
        getOrCreateArray(tokens[1]).pushBack(val);
        modified = true;
        cout << "-> " << val << '\n';
        return true;
    }
    if (cmd == "MINSERT") {
        if (tokens.size() < 4) {
            cerr << "Usage: MINSERT <name> <index> <value>\n";
            return false;
        }
        size_t idx = 0;
        if (!Value::parseIndexStrict(tokens[2], idx)) {
            cerr << "Invalid index: " << tokens[2] << '\n';
            return false;
        }
        Value val = Value::parse(tokens[3]);
        Array<Value>& arr = getOrCreateArray(tokens[1]);
        if (!arr.insert(idx, val)) {
            cerr << "Index out of range\n";
            return false;
        }
        modified = true;
        cout << "-> " << val << '\n';
        return true;
    }
    if (cmd == "MGET") {
        if (tokens.size() < 3) {
            cerr << "Usage: MGET <name> <index>\n";
            return false;
        }
        size_t idx = 0;
        if (!Value::parseIndexStrict(tokens[2], idx)) {
            cerr << "Invalid index: " << tokens[2] << '\n';
            return false;
        }
        auto it = arrays_.find(tokens[1]);
        if (it == arrays_.end()) {
            cerr << "Array not found\n";
            return false;
        }
        Value out;
        if (!it->second.tryGet(idx, out)) {
            cerr << "Index out of range\n";
            return false;
        }
        cout << "-> " << out << '\n';
        return true;
    }
    if (cmd == "MDEL") {
        if (tokens.size() < 3) {
            cerr << "Usage: MDEL <name> <index>\n";
            return false;
        }
        size_t idx = 0;
        if (!Value::parseIndexStrict(tokens[2], idx)) {
            cerr << "Invalid index: " << tokens[2] << '\n';
            return false;
        }
        auto it = arrays_.find(tokens[1]);
        if (it == arrays_.end()) {
            cerr << "Array not found\n";
            return false;
        }
        if (!it->second.erase(idx)) {
            cerr << "Index out of range\n";
            return false;
        }
        modified = true;
        cout << "-> OK\n";
        return true;
    }
    if (cmd == "MSET") {
        if (tokens.size() < 4) {
            cerr << "Usage: MSET <name> <index> <value>\n";
            return false;
        }
        size_t idx = 0;
        if (!Value::parseIndexStrict(tokens[2], idx)) {
            cerr << "Invalid index: " << tokens[2] << '\n';
            return false;
        }
        auto it = arrays_.find(tokens[1]);
        if (it == arrays_.end()) {
            cerr << "Array not found\n";
            return false;
        }
        Value val = Value::parse(tokens[3]);
        if (!it->second.set(idx, val)) {
            cerr << "Index out of range\n";
            return false;
        }
        modified = true;
        cout << "-> " << val << '\n';
        return true;
    }
    if (cmd == "MLEN" || cmd == "MSIZE") {
        if (tokens.size() < 2) {
            cerr << "Usage: MLEN <name>\n";
            return false;
        }
        auto it = arrays_.find(tokens[1]);
        const size_t len = (it != arrays_.end()) ? it->second.length() : 0;
        cout << "-> " << len << '\n';
        return true;
    }
    if (cmd == "MPRINT") {
        if (tokens.size() < 2) {
            cerr << "Usage: MPRINT <name>\n";
            return false;
        }
        auto it = arrays_.find(tokens[1]);
        if (it != arrays_.end()) {
            it->second.print();
        }
        return true;
    }
    return false;
}

bool Database::execSingleListCmd(const string& cmd, const vector<string>& tokens, bool& modified) {
    if (cmd == "FPUSH_BACK" || cmd == "FPUSH") {
        if (tokens.size() < 3) return false;
        Value val = Value::parse(tokens[2]);
        getOrCreateSingleList(tokens[1]).pushBack(val);
        modified = true;
        cout << "-> " << val << '\n';
        return true;
    }
    if (cmd == "FPUSH_FRONT") {
        if (tokens.size() < 3) return false;
        Value val = Value::parse(tokens[2]);
        getOrCreateSingleList(tokens[1]).pushFront(val);
        modified = true;
        cout << "-> " << val << '\n';
        return true;
    }
    if (cmd == "FINSERT_BEFORE") {
        if (tokens.size() < 4) return false;
        Value targetVal = Value::parse(tokens[2]);
        Value val = Value::parse(tokens[3]);
        const bool ok = getOrCreateSingleList(tokens[1]).insertBefore(targetVal, val);
        if (ok) modified = true;
        cout << "-> " << val << '\n';
        return true;
    }
    if (cmd == "FINSERT_AFTER") {
        if (tokens.size() < 4) return false;
        Value targetVal = Value::parse(tokens[2]);
        Value val = Value::parse(tokens[3]);
        const bool ok = getOrCreateSingleList(tokens[1]).insertAfter(targetVal, val);
        if (ok) modified = true;
        cout << "-> " << val << '\n';
        return true;
    }
    if (cmd == "FPOP_FRONT") {
        if (tokens.size() < 2) return false;
        auto it = singleLists_.find(tokens[1]);
        if (it == singleLists_.end()) return false;
        it->second.popFront();
        modified = true;
        cout << "-> OK\n";
        return true;
    }
    if (cmd == "FPOP_BACK") {
        if (tokens.size() < 2) return false;
        auto it = singleLists_.find(tokens[1]);
        if (it == singleLists_.end()) return false;
        it->second.popBack();
        modified = true;
        cout << "-> OK\n";
        return true;
    }
    if (cmd == "FDEL" || cmd == "FDEL_VAL") {
        if (tokens.size() < 3) return false;
        auto it = singleLists_.find(tokens[1]);
        if (it == singleLists_.end()) return false;
        it->second.removeByValue(Value::parse(tokens[2]));
        modified = true;
        cout << "-> OK\n";
        return true;
    }
    if (cmd == "FDEL_BEFORE") {
        if (tokens.size() < 3) return false;
        auto it = singleLists_.find(tokens[1]);
        if (it == singleLists_.end()) return false;
        it->second.removeBefore(Value::parse(tokens[2]));
        modified = true;
        cout << "-> OK\n";
        return true;
    }
    if (cmd == "FDEL_AFTER") {
        if (tokens.size() < 3) return false;
        auto it = singleLists_.find(tokens[1]);
        if (it == singleLists_.end()) return false;
        it->second.removeAfter(Value::parse(tokens[2]));
        modified = true;
        cout << "-> OK\n";
        return true;
    }
    if (cmd == "FGET") {
        if (tokens.size() < 3) return false;
        size_t idx = 0;
        if (!Value::parseIndexStrict(tokens[2], idx)) {
            cerr << "Invalid index: " << tokens[2] << '\n';
            return false;
        }
        auto it = singleLists_.find(tokens[1]);
        Value out;
        if (it != singleLists_.end() && it->second.getAt(idx, out)) {
            cout << "-> " << out << '\n';
            return true;
        }
        cerr << "Element not found\n";
        return false;
    }
    if (cmd == "FSEARCH") {
        if (tokens.size() < 3) return false;
        auto it = singleLists_.find(tokens[1]);
        if (it == singleLists_.end()) return false;
        Value val = Value::parse(tokens[2]);
        const int idx = it->second.searchByValue(val);
        if (idx >= 0) {
            cout << "Value " << val << " found at index: " << idx << '\n';
        } else {
            cout << "Value " << val << " not found in the list.\n";
        }
        return true;
    }
    if (cmd == "FLEN" || cmd == "FSIZE") {
        if (tokens.size() < 2) return false;
        auto it = singleLists_.find(tokens[1]);
        cout << "-> " << (it != singleLists_.end() ? it->second.length() : 0) << '\n';
        return true;
    }
    if (cmd == "FPRINT" || cmd == "FPRINT_REV" || cmd == "FPRINT_ASC" || cmd == "FPRINT_DESC") {
        if (tokens.size() < 2) return false;
        auto it = singleLists_.find(tokens[1]);
        if (it != singleLists_.end()) {
            if (cmd == "FPRINT") it->second.print();
            else if (cmd == "FPRINT_REV") it->second.printReverse();
            else if (cmd == "FPRINT_ASC") it->second.printAscending();
            else it->second.printDescending();
        }
        return true;
    }
    return false;
}

bool Database::execDoubleListCmd(const string& cmd, const vector<string>& tokens, bool& modified) {
    if (cmd == "LPUSH_BACK" || cmd == "LPUSH") {
        if (tokens.size() < 3) return false;
        Value val = Value::parse(tokens[2]);
        getOrCreateDoubleList(tokens[1]).pushBack(val);
        modified = true;
        cout << "-> " << val << '\n';
        return true;
    }
    if (cmd == "LPUSH_FRONT") {
        if (tokens.size() < 3) return false;
        Value val = Value::parse(tokens[2]);
        getOrCreateDoubleList(tokens[1]).pushFront(val);
        modified = true;
        cout << "-> " << val << '\n';
        return true;
    }
    if (cmd == "LINSERT_BEFORE") {
        if (tokens.size() < 4) return false;
        Value targetVal = Value::parse(tokens[2]);
        Value val = Value::parse(tokens[3]);
        if (getOrCreateDoubleList(tokens[1]).insertBefore(targetVal, val)) {
            modified = true;
        }
        cout << "-> " << val << '\n';
        return true;
    }
    if (cmd == "LINSERT_AFTER") {
        if (tokens.size() < 4) return false;
        Value targetVal = Value::parse(tokens[2]);
        Value val = Value::parse(tokens[3]);
        if (getOrCreateDoubleList(tokens[1]).insertAfter(targetVal, val)) {
            modified = true;
        }
        cout << "-> " << val << '\n';
        return true;
    }
    if (cmd == "LPOP_FRONT") {
        if (tokens.size() < 2) return false;
        auto it = doubleLists_.find(tokens[1]);
        if (it == doubleLists_.end()) return false;
        it->second.popFront();
        modified = true;
        cout << "-> OK\n";
        return true;
    }
    if (cmd == "LPOP_BACK") {
        if (tokens.size() < 2) return false;
        auto it = doubleLists_.find(tokens[1]);
        if (it == doubleLists_.end()) return false;
        it->second.popBack();
        modified = true;
        cout << "-> OK\n";
        return true;
    }
    if (cmd == "LDEL" || cmd == "LDEL_VAL") {
        if (tokens.size() < 3) return false;
        auto it = doubleLists_.find(tokens[1]);
        if (it == doubleLists_.end()) return false;
        it->second.removeByValue(Value::parse(tokens[2]));
        modified = true;
        cout << "-> OK\n";
        return true;
    }
    if (cmd == "LDEL_BEFORE") {
        if (tokens.size() < 3) return false;
        auto it = doubleLists_.find(tokens[1]);
        if (it == doubleLists_.end()) return false;
        it->second.removeBefore(Value::parse(tokens[2]));
        modified = true;
        cout << "-> OK\n";
        return true;
    }
    if (cmd == "LDEL_AFTER") {
        if (tokens.size() < 3) return false;
        auto it = doubleLists_.find(tokens[1]);
        if (it == doubleLists_.end()) return false;
        it->second.removeAfter(Value::parse(tokens[2]));
        modified = true;
        cout << "-> OK\n";
        return true;
    }
    if (cmd == "LGET") {
        if (tokens.size() < 3) return false;
        size_t idx = 0;
        if (!Value::parseIndexStrict(tokens[2], idx)) {
            cerr << "Invalid index: " << tokens[2] << '\n';
            return false;
        }
        auto it = doubleLists_.find(tokens[1]);
        Value out;
        if (it != doubleLists_.end() && it->second.getAt(idx, out)) {
            cout << "-> " << out << '\n';
            return true;
        }
        cerr << "Element not found\n";
        return false;
    }
    if (cmd == "LSEARCH") {
        if (tokens.size() < 3) return false;
        auto it = doubleLists_.find(tokens[1]);
        if (it == doubleLists_.end()) return false;
        Value val = Value::parse(tokens[2]);
        const int idx = it->second.searchByValue(val);
        if (idx >= 0) {
            cout << "Value " << val << " found at index: " << idx << '\n';
        } else {
            cout << "Value " << val << " not found in the list.\n";
        }
        return true;
    }
    if (cmd == "LLEN" || cmd == "LSIZE") {
        if (tokens.size() < 2) return false;
        auto it = doubleLists_.find(tokens[1]);
        cout << "-> " << (it != doubleLists_.end() ? it->second.length() : 0) << '\n';
        return true;
    }
    if (cmd == "LPRINT" || cmd == "LPRINT_REV" || cmd == "LPRINT_ASC" || cmd == "LPRINT_DESC") {
        if (tokens.size() < 2) return false;
        auto it = doubleLists_.find(tokens[1]);
        if (it != doubleLists_.end()) {
            if (cmd == "LPRINT") it->second.print();
            else if (cmd == "LPRINT_REV") it->second.printReverse();
            else if (cmd == "LPRINT_ASC") it->second.printAscending();
            else it->second.printDescending();
        }
        return true;
    }
    return false;
}

bool Database::execStackCmd(const string& cmd, const vector<string>& tokens, bool& modified) {
    if (cmd == "SPUSH") {
        if (tokens.size() < 3) return false;
        Value val = Value::parse(tokens[2]);
        getOrCreateStack(tokens[1]).push(val);
        modified = true;
        cout << "-> " << val << '\n';
        return true;
    }
    if (cmd == "SPOP") {
        if (tokens.size() < 2) return false;
        auto it = stacks_.find(tokens[1]);
        Value popped;
        if (it == stacks_.end() || !it->second.pop(popped)) {
            cout << "Stack is empty\n";
            return false;
        }
        modified = true;
        cout << "-> " << popped << '\n';
        return true;
    }
    if (cmd == "STOP" || cmd == "SGET") {
        if (tokens.size() < 2) return false;
        auto it = stacks_.find(tokens[1]);
        Value topVal;
        if (it == stacks_.end() || !it->second.top(topVal)) {
            cout << "Stack is empty\n";
            return false;
        }
        cout << "-> " << topVal << '\n';
        return true;
    }
    if (cmd == "SSIZE") {
        if (tokens.size() < 2) return false;
        auto it = stacks_.find(tokens[1]);
        cout << "-> " << (it != stacks_.end() ? it->second.size() : 0) << '\n';
        return true;
    }
    if (cmd == "SPRINT") {
        if (tokens.size() < 2) return false;
        auto it = stacks_.find(tokens[1]);
        if (it == stacks_.end()) {
            cout << "Stack is empty\n";
            return true;
        }
        it->second.print();
        return true;
    }
    return false;
}

bool Database::execQueueCmd(const string& cmd, const vector<string>& tokens, bool& modified) {
    if (cmd == "QPUSH") {
        if (tokens.size() < 3) return false;
        Value val = Value::parse(tokens[2]);
        getOrCreateQueue(tokens[1]).push(val);
        modified = true;
        cout << "-> " << val << '\n';
        return true;
    }
    if (cmd == "QPOP") {
        if (tokens.size() < 2) return false;
        auto it = queues_.find(tokens[1]);
        Value popped;
        if (it == queues_.end() || !it->second.pop(popped)) {
            cout << "Queue is empty\n";
            return false;
        }
        modified = true;
        cout << "-> " << popped << '\n';
        return true;
    }
    if (cmd == "QFRONT" || cmd == "QGET") {
        if (tokens.size() < 2) return false;
        auto it = queues_.find(tokens[1]);
        Value frontVal;
        if (it == queues_.end() || !it->second.front(frontVal)) {
            cout << "Queue is empty\n";
            return false;
        }
        cout << "-> " << frontVal << '\n';
        return true;
    }
    if (cmd == "QSIZE") {
        if (tokens.size() < 2) return false;
        auto it = queues_.find(tokens[1]);
        cout << "-> " << (it != queues_.end() ? it->second.size() : 0) << '\n';
        return true;
    }
    if (cmd == "QPRINT") {
        if (tokens.size() < 2) return false;
        auto it = queues_.find(tokens[1]);
        if (it == queues_.end()) {
            cout << "Queue is empty\n";
            return true;
        }
        it->second.print();
        return true;
    }
    return false;
}

bool Database::execHashCmd(const string& cmd, const vector<string>& tokens, bool& modified) {
    if (cmd == "HSET" || cmd == "HINSERT") {
        if (tokens.size() < 4) {
            cerr << "Usage: HSET <name> <key> <value>\n";
            return false;
        }
        Value val = Value::parse(tokens[3]);
        getOrCreateHashTable(tokens[1]).insert(tokens[2], val);
        modified = true;
        cout << "-> " << val << '\n';
        return true;
    }
    if (cmd == "HGET") {
        if (tokens.size() < 3) {
            cerr << "Usage: HGET <name> <key>\n";
            return false;
        }
        auto it = hashTables_.find(tokens[1]);
        Value out;
        if (it != hashTables_.end() && it->second.find(tokens[2], out)) {
            cout << "-> " << out << '\n';
            return true;
        }
        cout << "-> NOT_FOUND\n";
        return false;
    }
    if (cmd == "HDEL") {
        if (tokens.size() < 3) {
            cerr << "Usage: HDEL <name> <key>\n";
            return false;
        }
        auto it = hashTables_.find(tokens[1]);
        if (it != hashTables_.end() && it->second.remove(tokens[2])) {
            modified = true;
            cout << "-> OK\n";
            return true;
        }
        cout << "-> NOT_FOUND\n";
        return false;
    }
    if (cmd == "HCONTAINS") {
        if (tokens.size() < 3) return false;
        auto it = hashTables_.find(tokens[1]);
        const bool found = (it != hashTables_.end()) && it->second.contains(tokens[2]);
        cout << (found ? "-> TRUE" : "-> FALSE") << '\n';
        return true;
    }
    if (cmd == "HSIZE") {
        if (tokens.size() < 2) return false;
        auto it = hashTables_.find(tokens[1]);
        cout << "-> " << (it != hashTables_.end() ? it->second.size() : 0) << '\n';
        return true;
    }
    if (cmd == "HPRINT") {
        if (tokens.size() < 2) return false;
        auto it = hashTables_.find(tokens[1]);
        if (it != hashTables_.end()) {
            it->second.print();
        } else {
            cout << "{}\n";
        }
        return true;
    }
    return false;
}

bool Database::execTreeCmd(const string& cmd, const vector<string>& tokens, bool& modified) {
    if (cmd == "TINSERT") {
        if (tokens.size() < 3) return false;
        double val = 0.0;
        if (!Value::parseDoubleStrict(tokens[2], val)) {
            cerr << "Error: tree supports only numbers\n";
            return false;
        }
        getOrCreateTree(tokens[1]).insert(val);
        modified = true;
        cout << "-> " << val << '\n';
        return true;
    }
    if (cmd == "TSEARCH" || cmd == "ISMEMBER") {
        if (tokens.size() < 3) return false;
        double val = 0.0;
        if (!Value::parseDoubleStrict(tokens[2], val)) {
            cout << "-> FALSE\n";
            return true;
        }
        auto it = trees_.find(tokens[1]);
        const bool found = (it != trees_.end()) && it->second.search(val);
        cout << (found ? "-> TRUE" : "-> FALSE") << '\n';
        return true;
    }
    if (cmd == "TISCOMPLETE" || cmd == "TCHECK") {
        if (tokens.size() < 2) return false;
        auto it = trees_.find(tokens[1]);
        const bool ok = (it == trees_.end()) || it->second.isComplete();
        cout << (ok ? "-> TRUE" : "-> FALSE") << '\n';
        return true;
    }
    if (cmd == "TDEL") {
        if (tokens.size() < 2) return false;
        auto it = trees_.find(tokens[1]);
        if (it == trees_.end()) {
            cout << "Tree not found\n";
            return false;
        }
        if (tokens.size() == 2) {
            cout << (it->second.isComplete() ? "-> TRUE" : "-> FALSE") << '\n';
            return true;
        }
        double val = 0.0;
        if (!Value::parseDoubleStrict(tokens[2], val)) {
            cerr << "Error: tree supports only numbers\n";
            return false;
        }
        if (it->second.remove(val)) {
            modified = true;
            cout << "-> OK\n";
            return true;
        }
        cout << "-> NOT_FOUND\n";
        return false;
    }
    if (cmd == "TGET") {
        if (tokens.size() < 2) return false;
        auto it = trees_.find(tokens[1]);
        if (it == trees_.end()) {
            cout << "(empty tree)\n";
            return true;
        }
        const string order = (tokens.size() >= 3) ? Value::toUpper(tokens[2]) : "INORDER";
        if (order == "PREORDER" || order == "PRE") it->second.printPreOrder();
        else if (order == "POSTORDER" || order == "POST") it->second.printPostOrder();
        else if (order == "BFS" || order == "LEVEL") it->second.printBFS();
        else it->second.printInOrder();
        return true;
    }
    if (cmd == "TPRINT") {
        if (tokens.size() < 2) return false;
        auto it = trees_.find(tokens[1]);
        if (it != trees_.end()) it->second.printTree();
        else cout << "(empty tree)\n";
        return true;
    }
    if (cmd == "TSIZE") {
        if (tokens.size() < 2) return false;
        auto it = trees_.find(tokens[1]);
        cout << "-> " << (it != trees_.end() ? it->second.size() : 0) << '\n';
        return true;
    }
    if (cmd == "TSUCC" || cmd == "TPRED") {
        if (tokens.size() < 3) return false;
        double val = 0.0;
        if (!Value::parseDoubleStrict(tokens[2], val)) {
            cerr << "Error: tree supports only numbers\n";
            return false;
        }
        auto it = trees_.find(tokens[1]);
        double outVal = 0.0;
        if (it != trees_.end()) {
            const bool ok = (cmd == "TSUCC")
                                ? it->second.findSuccessor(val, outVal)
                                : it->second.findPredecessor(val, outVal);
            if (ok) {
                cout << "-> " << outVal << '\n';
                return true;
            }
        }
        cout << (cmd == "TSUCC" ? "No successor found\n" : "No predecessor found\n");
        return false;
    }
    return false;
}

bool Database::executeQuery(const string& queryStr, bool& modified) {
    vector<string> tokens = Value::tokenize(queryStr);
    if (tokens.empty()) {
        return true;
    }

    const string cmd = Value::toUpper(tokens[0]);
    if (cmd == "PRINT") {
        return execPrintCmd(tokens);
    }
    if (!cmd.empty()) {
        switch (cmd[0]) {
            case 'M': return execArrayCmd(cmd, tokens, modified);
            case 'F': return execSingleListCmd(cmd, tokens, modified);
            case 'L': return execDoubleListCmd(cmd, tokens, modified);
            case 'S': return execStackCmd(cmd, tokens, modified);
            case 'Q': return execQueueCmd(cmd, tokens, modified);
            case 'H': return execHashCmd(cmd, tokens, modified);
            case 'T': return execTreeCmd(cmd, tokens, modified);
            default:
                if (cmd == "ISMEMBER") {
                    return execTreeCmd(cmd, tokens, modified);
                }
                break;
        }
    }

    cerr << "Unknown command: " << tokens[0] << '\n';
    return false;
}
