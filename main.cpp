#include "CompleteBinaryTree.h"
#include "DoubleHashTable.h"
#include "LinearTable.h"
#include "Queue.h"
#include "array.h"
#include "doublyList.h"
#include "linkedList.h"
#include "stack.h"

#include <iostream>
#include <sstream>
#include <string>

using namespace std;

template <typename T>
class PtrList {
private:
    struct Entry {
        string name;
        T* ptr;
        Entry* next;
        Entry(const string& n, T* p) : name(n), ptr(p), next(nullptr) {}
    };

    Entry* head;

public:
    PtrList() : head(nullptr) {}
    ~PtrList() { clear(); }
    PtrList(const PtrList&) = delete;
    PtrList& operator=(const PtrList&) = delete;

    void clear() {
        while (head) {
            Entry* tmp = head;
            head = head->next;
            delete tmp->ptr;
            delete tmp;
        }
    }

    T* find(const string& name) const {
        for (Entry* cur = head; cur; cur = cur->next) {
            if (cur->name == name) {
                return cur->ptr;
            }
        }
        return nullptr;
    }

    void add(const string& name, T* ptr) {
        Entry* e = new Entry(name, ptr);
        e->next = head;
        head = e;
    }
};

struct Storage {
    PtrList<MyArray> arrays;
    PtrList<ForwardList> flists;
    PtrList<DoubleList> dlists;
    PtrList<MyStack> stacks;
    PtrList<MyQueue> queues;
    PtrList<CompleteBinaryTree> trees;
    PtrList<LinearTable> linears;
    PtrList<DoubleHashTable> doubles;
};

template <typename T>
T* getOrLoad(PtrList<T>& list, const string& name, const string& baseFile,
             const string& typeTag, bool isBinary) {
    T* existing = list.find(name);
    if (existing) {
        return existing;
    }
    T* obj = new T();
    if (!baseFile.empty()) {
        string path = baseFile + "." + typeTag + "." + name;
        if (isBinary) {
            obj->loadBinary(path);
        } else {
            obj->loadFromFile(path);
        }
    }
    list.add(name, obj);
    return obj;
}

template <typename T>
void saveObject(T* obj, const string& baseFile, const string& typeTag,
                const string& name, bool isBinary) {
    if (baseFile.empty() || !obj) {
        return;
    }
    string path = baseFile + "." + typeTag + "." + name;
    if (isBinary) {
        obj->saveBinary(path);
    } else {
        obj->saveToFile(path);
    }
}

static bool parseIntSafe(const string& s, int& out) {
    istringstream iss(s);
    int val = 0;
    char extra = '\0';
    if (!(iss >> val) || (iss >> extra)) {
        return false;
    }
    out = val;
    return true;
}

static int splitTokens(const string& query, string* out, int maxTokens) {
    istringstream iss(query);
    int count = 0;
    string tok;
    while (count < maxTokens && (iss >> tok)) {
        out[count++] = tok;
    }
    return count;
}

static void printUsage() {
    cout << "Usage: app --file <base_path> [--format text|binary] --query \"<CMD> <NAME> [ARGS]\""
         << endl;
}

static bool processArrayCmd(Storage& st, const string* tok, int argc,
                            const string& file, bool bin) {
    const string& cmd = tok[0];
    const string& name = tok[1];
    MyArray* obj = getOrLoad(st.arrays, name, file, "array", bin);
    if (cmd == "APUSH" && argc >= 3) {
        obj->push_back(tok[2]);
        saveObject(obj, file, "array", name, bin);
        return true;
    }
    if (cmd == "AINSERT" && argc >= 4) {
        int idx = 0;
        if (!parseIntSafe(tok[2], idx)) {
            cout << "INVALID_INDEX" << endl;
            return true;
        }
        obj->insert_at(idx, tok[3]);
        saveObject(obj, file, "array", name, bin);
        return true;
    }
    if (cmd == "ADEL" && argc >= 3) {
        int idx = 0;
        if (!parseIntSafe(tok[2], idx)) {
            cout << "INVALID_INDEX" << endl;
            return true;
        }
        obj->remove_at(idx);
        saveObject(obj, file, "array", name, bin);
        return true;
    }
    if (cmd == "ASET" && argc >= 4) {
        int idx = 0;
        if (!parseIntSafe(tok[2], idx)) {
            cout << "INVALID_INDEX" << endl;
            return true;
        }
        obj->set(idx, tok[3]);
        saveObject(obj, file, "array", name, bin);
        return true;
    }
    if (cmd == "AGET" && argc >= 3) {
        int idx = 0;
        if (!parseIntSafe(tok[2], idx)) {
            cout << "INVALID_INDEX" << endl;
            return true;
        }
        cout << obj->get(idx) << endl;
        return true;
    }
    if (cmd == "ALEN") {
        cout << obj->length() << endl;
        return true;
    }
    return false;
}

static bool processListCmd(Storage& st, const string* tok, int argc,
                           const string& file, bool bin) {
    const string& cmd = tok[0];
    const string& name = tok[1];

    if (cmd[0] == 'F') {
        ForwardList* obj = getOrLoad(st.flists, name, file, "flist", bin);
        if (cmd == "FPUSH_HEAD" && argc >= 3) {
            obj->push_front(tok[2]);
            saveObject(obj, file, "flist", name, bin);
            return true;
        }
        if (cmd == "FPUSH_BACK" && argc >= 3) {
            obj->push_back(tok[2]);
            saveObject(obj, file, "flist", name, bin);
            return true;
        }
        if (cmd == "FINSERT_AFTER" && argc >= 4) {
            obj->insert_after(tok[2], tok[3]);
            saveObject(obj, file, "flist", name, bin);
            return true;
        }
        if (cmd == "FINSERT_BEFORE" && argc >= 4) {
            obj->insert_before(tok[2], tok[3]);
            saveObject(obj, file, "flist", name, bin);
            return true;
        }
        if (cmd == "FDEL" && argc >= 3) {
            obj->remove(tok[2]);
            saveObject(obj, file, "flist", name, bin);
            return true;
        }
        if (cmd == "FPOP_HEAD") {
            obj->pop_front();
            saveObject(obj, file, "flist", name, bin);
            return true;
        }
        if (cmd == "FPOP_BACK") {
            obj->pop_back();
            saveObject(obj, file, "flist", name, bin);
            return true;
        }
        if (cmd == "FFIND" && argc >= 3) {
            cout << (obj->find(tok[2]) ? "TRUE" : "FALSE") << endl;
            return true;
        }
    }

    if (cmd[0] == 'L') {
        DoubleList* obj = getOrLoad(st.dlists, name, file, "dlist", bin);
        if (cmd == "LPUSH_HEAD" && argc >= 3) {
            obj->push_front(tok[2]);
            saveObject(obj, file, "dlist", name, bin);
            return true;
        }
        if (cmd == "LPUSH_BACK" && argc >= 3) {
            obj->push_back(tok[2]);
            saveObject(obj, file, "dlist", name, bin);
            return true;
        }
        if (cmd == "LDEL" && argc >= 3) {
            obj->remove(tok[2]);
            saveObject(obj, file, "dlist", name, bin);
            return true;
        }
        if (cmd == "LPOP_HEAD") {
            obj->pop_front();
            saveObject(obj, file, "dlist", name, bin);
            return true;
        }
        if (cmd == "LPOP_BACK") {
            obj->pop_back();
            saveObject(obj, file, "dlist", name, bin);
            return true;
        }
        if (cmd == "LFIND" && argc >= 3) {
            cout << (obj->find(tok[2]) ? "TRUE" : "FALSE") << endl;
            return true;
        }
    }

    return false;
}

static bool processStackQueueCmd(Storage& st, const string* tok, int argc,
                                 const string& file, bool bin) {
    const string& cmd = tok[0];
    const string& name = tok[1];

    if (cmd == "SPUSH" && argc >= 3) {
        MyStack* obj = getOrLoad(st.stacks, name, file, "stack", bin);
        obj->push(tok[2]);
        saveObject(obj, file, "stack", name, bin);
        return true;
    }
    if (cmd == "SPOP") {
        MyStack* obj = getOrLoad(st.stacks, name, file, "stack", bin);
        cout << obj->pop() << endl;
        saveObject(obj, file, "stack", name, bin);
        return true;
    }
    if (cmd == "SPEEK") {
        MyStack* obj = getOrLoad(st.stacks, name, file, "stack", bin);
        cout << obj->peek() << endl;
        return true;
    }

    if (cmd == "QPUSH" && argc >= 3) {
        MyQueue* obj = getOrLoad(st.queues, name, file, "queue", bin);
        obj->push(tok[2]);
        saveObject(obj, file, "queue", name, bin);
        return true;
    }
    if (cmd == "QPOP") {
        MyQueue* obj = getOrLoad(st.queues, name, file, "queue", bin);
        cout << obj->pop() << endl;
        saveObject(obj, file, "queue", name, bin);
        return true;
    }
    if (cmd == "QPEEK") {
        MyQueue* obj = getOrLoad(st.queues, name, file, "queue", bin);
        cout << obj->peek() << endl;
        return true;
    }
    return false;
}

static bool processTreeAndHashCmd(Storage& st, const string* tok, int argc,
                                  const string& file, bool bin) {
    const string& cmd = tok[0];
    const string& name = tok[1];

    if (cmd[0] == 'T') {
        CompleteBinaryTree* obj = getOrLoad(st.trees, name, file, "tree", bin);
        if (cmd == "TINSERT" && argc >= 3) {
            obj->insert(tok[2]);
            saveObject(obj, file, "tree", name, bin);
            return true;
        }
        if (cmd == "TDEL" && argc >= 3) {
            cout << (obj->remove(tok[2]) ? "TRUE" : "FALSE") << endl;
            saveObject(obj, file, "tree", name, bin);
            return true;
        }
        if (cmd == "TFIND" && argc >= 3) {
            cout << (obj->find(tok[2]) ? "TRUE" : "FALSE") << endl;
            return true;
        }
        if (cmd == "TISCOMPLETE") {
            cout << (obj->isComplete() ? "TRUE" : "FALSE") << endl;
            return true;
        }
        if (cmd == "TSUCC" && argc >= 3) {
            cout << obj->findSuccessor(tok[2]) << endl;
            return true;
        }
        if (cmd == "TPRED" && argc >= 3) {
            cout << obj->findPredecessor(tok[2]) << endl;
            return true;
        }
        if (cmd == "TBFS") {
            obj->printBFS();
            return true;
        }
        if (cmd == "TINORDER") {
            obj->printInOrder();
            return true;
        }
    }

    if (cmd == "HLP_PUT" && argc >= 4) {
        LinearTable* obj = getOrLoad(st.linears, name, file, "linear", bin);
        obj->insert(tok[2], tok[3]);
        saveObject(obj, file, "linear", name, bin);
        return true;
    }
    if (cmd == "HLP_GET" && argc >= 3) {
        LinearTable* obj = getOrLoad(st.linears, name, file, "linear", bin);
        cout << obj->get(tok[2]) << endl;
        return true;
    }
    if (cmd == "HLP_DEL" && argc >= 3) {
        LinearTable* obj = getOrLoad(st.linears, name, file, "linear", bin);
        cout << (obj->remove(tok[2]) ? "TRUE" : "FALSE") << endl;
        saveObject(obj, file, "linear", name, bin);
        return true;
    }

    if (cmd == "HDH_PUT" && argc >= 4) {
        DoubleHashTable* obj = getOrLoad(st.doubles, name, file, "doublehash", bin);
        obj->insert(tok[2], tok[3]);
        saveObject(obj, file, "doublehash", name, bin);
        return true;
    }
    if (cmd == "HDH_GET" && argc >= 3) {
        DoubleHashTable* obj = getOrLoad(st.doubles, name, file, "doublehash", bin);
        cout << obj->get(tok[2]) << endl;
        return true;
    }
    if (cmd == "HDH_DEL" && argc >= 3) {
        DoubleHashTable* obj = getOrLoad(st.doubles, name, file, "doublehash", bin);
        cout << (obj->remove(tok[2]) ? "TRUE" : "FALSE") << endl;
        saveObject(obj, file, "doublehash", name, bin);
        return true;
    }

    return false;
}

template <typename T>
static bool tryPrintFromDisk(PtrList<T>& list, const string& name,
                             const string& file, const string& tag, bool bin) {
    T* mem = list.find(name);
    if (mem) {
        mem->print();
        return true;
    }
    if (file.empty()) {
        return false;
    }
    T* loaded = new T();
    string path = file + "." + tag + "." + name;
    bool ok = bin ? loaded->loadBinary(path) : loaded->loadFromFile(path);
    if (ok) {
        loaded->print();
        list.add(name, loaded);
        return true;
    }
    delete loaded;
    return false;
}

static bool handlePrint(Storage& st, const string& name,
                        const string& file, bool bin) {
    if (tryPrintFromDisk(st.arrays, name, file, "array", bin) ||
        tryPrintFromDisk(st.flists, name, file, "flist", bin) ||
        tryPrintFromDisk(st.dlists, name, file, "dlist", bin) ||
        tryPrintFromDisk(st.stacks, name, file, "stack", bin) ||
        tryPrintFromDisk(st.queues, name, file, "queue", bin) ||
        tryPrintFromDisk(st.linears, name, file, "linear", bin) ||
        tryPrintFromDisk(st.doubles, name, file, "doublehash", bin)) {
        return true;
    }
    CompleteBinaryTree* tree = st.trees.find(name);
    if (tree) {
        tree->printTree();
        return true;
    }
    if (!file.empty()) {
        CompleteBinaryTree* loaded = new CompleteBinaryTree();
        string path = file + ".tree." + name;
        bool ok = bin ? loaded->loadBinary(path) : loaded->loadFromFile(path);
        if (ok) {
            loaded->printTree();
            st.trees.add(name, loaded);
            return true;
        }
        delete loaded;
    }
    return false;
}

static void executeQuery(Storage& st, const string& query,
                         const string& file, bool bin) {
    string tok[8];
    int argc = splitTokens(query, tok, 8);
    if (argc < 2) {
        cout << "INVALID_QUERY" << endl;
        return;
    }

    if (tok[0] == "PRINT") {
        if (!handlePrint(st, tok[1], file, bin)) {
            cout << "NOT_FOUND" << endl;
        }
        return;
    }

    const string& cmd = tok[0];
    bool handled = false;
    if (cmd[0] == 'A') {
        handled = processArrayCmd(st, tok, argc, file, bin);
    } else if (cmd[0] == 'F' || cmd[0] == 'L') {
        handled = processListCmd(st, tok, argc, file, bin);
    } else if (cmd[0] == 'S' || cmd[0] == 'Q') {
        handled = processStackQueueCmd(st, tok, argc, file, bin);
    } else if (cmd[0] == 'T' || cmd[0] == 'H') {
        handled = processTreeAndHashCmd(st, tok, argc, file, bin);
    }

    if (!handled) {
        cout << "UNKNOWN_COMMAND" << endl;
    }
}

int main(int argc, char* argv[]) {
    string filePath;
    string query;
    bool isBinary = false;

    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        if (arg == "--file" && i + 1 < argc) {
            filePath = argv[++i];
        } else if (arg == "--query" && i + 1 < argc) {
            query = argv[++i];
        } else if (arg == "--format" && i + 1 < argc) {
            string fmt = argv[++i];
            if (fmt == "binary") {
                isBinary = true;
            } else if (fmt == "text") {
                isBinary = false;
            } else {
                cerr << "Unknown format: " << fmt << endl;
                return 1;
            }
        } else if (arg == "--help" || arg == "-h") {
            printUsage();
            return 0;
        }
    }

    if (query.empty()) {
        printUsage();
        return 1;
    }

    Storage storage;
    executeQuery(storage, query, filePath, isBinary);
    return 0;
}
