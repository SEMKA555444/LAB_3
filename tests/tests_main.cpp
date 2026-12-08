#include "CompleteBinaryTree.h"
#include "DoubleHashTable.h"
#include "LinearTable.h"
#include "Queue.h"
#include "array.h"
#include "doublyList.h"
#include "linkedList.h"
#include "stack.h"

#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#ifdef _WIN32
extern "C" __declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int);
#endif

using namespace std;

static int totalTests = 0;
static int passedTests = 0;

template <typename Fn>
static string capturePrint(Fn fn) {
    ostringstream oss;
    streambuf* oldBuf = cout.rdbuf(oss.rdbuf());
    fn();
    cout.rdbuf(oldBuf);
    return oss.str();
}

static bool writeRawFile(const string& path, const char* data, size_t len) {
    ofstream out(path, ios::binary);
    if (!out) {
        return false;
    }
    out.write(data, static_cast<streamsize>(len));
    return out.good();
}

static void runTest(const string& name, bool (*fn)()) {
    ++totalTests;
    bool ok = false;
    try {
        ok = fn();
    } catch (...) {
        ok = false;
    }
    if (ok) {
        ++passedTests;
        cout << "[пройдено]    " << name << endl;
    } else {
        cout << "[не пройдено] " << name << endl;
    }
}

static bool testArrayBasicAndBounds() {
    MyArray arr;
    if (arr.length() != 0 || arr.get(0) != "ERROR: Index out of bounds" ||
        arr.get(-1) != "ERROR: Index out of bounds") {
        return false;
    }
    if (capturePrint([&]() { arr.print(); }).find("[EMPTY]") == string::npos) {
        return false;
    }
    for (int i = 0; i < 10; ++i) {
        arr.push_back("v" + to_string(i));
    }
    arr.insert_at(0, "head");
    arr.insert_at(5, "mid");
    arr.insert_at(-1, "bad");
    arr.insert_at(999, "bad");
    arr.set(1, "updated");
    arr.set(-1, "bad");
    arr.remove_at(0);
    arr.remove_at(999);
    if (arr.length() != 11 || arr.get(0) != "updated") {
        return false;
    }
    if (capturePrint([&]() { arr.print(); }).find("updated") == string::npos) {
        return false;
    }
    MyArray other;
    other.push_back("x");
    arr.swap(other);
    return arr.length() == 1 && arr.get(0) == "x" && other.length() == 11;
}

static bool testArraySerialization() {
    const string txt = "test_arr.txt";
    const string bin = "test_arr.bin";
    const string bad = "test_arr_bad.bin";
    MyArray arr;
    arr.push_back("alpha");
    arr.push_back("");
    arr.push_back("gamma");
    if (!arr.saveToFile(txt) || !arr.saveBinary(bin)) {
        return false;
    }
    MyArray tLoaded;
    MyArray bLoaded;
    if (!tLoaded.loadFromFile(txt) || !bLoaded.loadBinary(bin)) {
        return false;
    }
    if (tLoaded.length() != 3 || tLoaded.get(2) != "gamma" ||
        bLoaded.length() != 3 || bLoaded.get(1) != "") {
        return false;
    }
    static const char badHdr[] = {'X', 1, 0, 0, 0};
    writeRawFile(bad, badHdr, sizeof(badHdr));
    bool failText = tLoaded.loadFromFile("no_such_arr.txt") ||
                    tLoaded.loadFromFile(bad);
    bool failBin = bLoaded.loadBinary("no_such_arr.bin") ||
                   bLoaded.loadBinary(bad);
    static const char badCnt[] = {'A', 2};
    writeRawFile(bad, badCnt, sizeof(badCnt));
    failBin = failBin || bLoaded.loadBinary(bad);
    static const char trunc[] = {'A', 1, 0, 0, 0, 5, 0, 0, 0, 'a', 'b', 'c'};
    writeRawFile(bad, trunc, sizeof(trunc));
    failBin = failBin || bLoaded.loadBinary(bad);
    remove(txt.c_str());
    remove(bin.c_str());
    remove(bad.c_str());
    return !failText && !failBin;
}

static bool testForwardListOps() {
    ForwardList list;
    if (list.get_first() != "EMPTY" || list.get_last() != "EMPTY" ||
        list.find("a")) {
        return false;
    }
    if (capturePrint([&]() { list.print(); }).find("EMPTY") == string::npos) {
        return false;
    }
    list.pop_front();
    list.pop_back();
    list.insert_before("a", "x");
    list.insert_after("a", "x");
    list.remove("a");
    list.remove_after("a");
    list.remove_before("a");

    list.push_back("b");
    list.pop_back();
    list.push_front("b");
    list.push_back("d");
    list.insert_after("b", "c");
    list.insert_before("b", "a");
    list.insert_before("d", "c2");
    list.insert_before("missing", "z");
    list.insert_after("missing", "z");
    list.remove_after("c");
    list.remove_before("b");
    list.remove_before("missing");
    list.remove("c");
    list.remove("missing");
    list.push_front("top");
    list.remove("top");
    list.remove_before("d");
    list.pop_back();
    list.pop_front();
    list.push_back("one");
    list.push_back("two");
    if (!list.find("two") || list.get_first() != "one" ||
        list.get_last() != "two") {
        return false;
    }
    return capturePrint([&]() { list.print(); }).find("two") != string::npos;
}

static bool testForwardListSerialization() {
    const string txt = "test_fl.txt";
    const string bin = "test_fl.bin";
    const string bad = "test_fl_bad.bin";
    ForwardList list;
    list.push_back("first");
    list.push_back("");
    list.push_back("third");
    if (!list.saveToFile(txt) || !list.saveBinary(bin)) {
        return false;
    }
    ForwardList tLoaded;
    ForwardList bLoaded;
    if (!tLoaded.loadFromFile(txt) || !bLoaded.loadBinary(bin)) {
        return false;
    }
    if (tLoaded.get_first() != "first" || bLoaded.get_last() != "third") {
        return false;
    }
    writeRawFile(bad, "Z\n", 2);
    bool badRes = tLoaded.loadFromFile("missing.txt") ||
                  tLoaded.loadFromFile(bad) ||
                  bLoaded.loadBinary("missing.bin") ||
                  bLoaded.loadBinary(bad);
    static const char badCnt[] = {'L', 1};
    writeRawFile(bad, badCnt, sizeof(badCnt));
    badRes = badRes || bLoaded.loadBinary(bad);
    static const char trunc[] = {'L', 1, 0, 0, 0, 4, 0, 0, 0, 'x', 'y'};
    writeRawFile(bad, trunc, sizeof(trunc));
    badRes = badRes || bLoaded.loadBinary(bad);
    remove(txt.c_str());
    remove(bin.c_str());
    remove(bad.c_str());
    return !badRes;
}

static bool testDoubleListOpsAndIO() {
    DoubleList list;
    if (list.get_first() != "EMPTY" || list.get_last() != "EMPTY" ||
        list.find("x")) {
        return false;
    }
    if (capturePrint([&]() { list.print(); }).find("EMPTY") == string::npos) {
        return false;
    }
    list.pop_front();
    list.pop_back();
    list.push_back("b");
    list.push_front("a");
    list.insert_after("b", "c");
    list.insert_after("missing", "x");
    list.insert_before("a", "z");
    list.insert_before("c", "b2");
    list.insert_before("missing", "x");
    list.remove_after("b");
    list.remove_after("b");
    list.remove_before("a");
    list.remove_before("b");
    list.remove("z");
    list.remove("c");
    list.remove("missing");
    list.pop_front();
    list.pop_back();
    list.push_back("p");
    list.push_back("q");
    list.pop_front();
    list.pop_back();
    list.push_back("one");
    list.push_back("two");
    if (!list.find("one") || list.get_first() != "one" ||
        list.get_last() != "two") {
        return false;
    }
    if (capturePrint([&]() { list.print(); }).find("one") == string::npos) {
        return false;
    }

    const string txt = "test_dl.txt";
    const string bin = "test_dl.bin";
    const string bad = "test_dl_bad.bin";
    list.saveToFile(txt);
    list.saveBinary(bin);
    DoubleList tLoaded;
    DoubleList bLoaded;
    if (!tLoaded.loadFromFile(txt) || !bLoaded.loadBinary(bin) ||
        tLoaded.get_last() != "two" || bLoaded.get_first() != "one") {
        return false;
    }
    static const char badHdr[] = {'A', 1};
    writeRawFile(bad, badHdr, sizeof(badHdr));
    bool badLoad = tLoaded.loadFromFile("no.txt") || tLoaded.loadFromFile(bad) ||
                   bLoaded.loadBinary("no.bin") || bLoaded.loadBinary(bad);
    static const char trunc[] = {'D', 1, 0, 0, 0, 3, 0, 0, 0, 'a'};
    writeRawFile(bad, trunc, sizeof(trunc));
    badLoad = badLoad || bLoaded.loadBinary(bad);
    remove(txt.c_str());
    remove(bin.c_str());
    remove(bad.c_str());
    return !badLoad;
}

static bool testStackAndQueueOps() {
    MyStack st;
    if (!st.empty() || st.pop() != "EMPTY" || st.peek() != "EMPTY") {
        return false;
    }
    if (capturePrint([&]() { st.print(); }).find("EMPTY") == string::npos) {
        return false;
    }
    for (int i = 0; i < 6; ++i) {
        st.push("s" + to_string(i));
    }
    if (st.getSize() != 6 || st.peek() != "s5" || st.pop() != "s5") {
        return false;
    }
    capturePrint([&]() { st.print(); });
    const string sTxt = "test_s.txt";
    const string sBin = "test_s.bin";
    st.saveToFile(sTxt);
    st.saveBinary(sBin);
    MyStack st2;
    if (!st2.loadFromFile(sTxt) || st2.pop() != "s4") {
        return false;
    }
    MyStack st3;
    if (!st3.loadBinary(sBin) || st3.getSize() != 5 ||
        st3.loadFromFile("none.txt") || st3.loadBinary("none.bin")) {
        return false;
    }
    remove(sTxt.c_str());
    remove(sBin.c_str());

    MyQueue q;
    if (!q.empty() || q.pop() != "EMPTY" || q.peek() != "EMPTY") {
        return false;
    }
    if (capturePrint([&]() { q.print(); }).find("EMPTY") == string::npos) {
        return false;
    }
    q.push("a");
    q.push("b");
    q.push("c");
    if (q.pop() != "a" || q.pop() != "b") {
        return false;
    }
    for (int i = 0; i < 8; ++i) {
        q.push("q" + to_string(i));
    }
    if (q.getSize() != 9 || q.peek() != "c") {
        return false;
    }
    capturePrint([&]() { q.print(); });
    const string qTxt = "test_q.txt";
    const string qBin = "test_q.bin";
    q.saveToFile(qTxt);
    q.saveBinary(qBin);
    MyQueue q2;
    MyQueue q3;
    bool qOk = q2.loadFromFile(qTxt) && q3.loadBinary(qBin) &&
               q2.pop() == "c" && q3.getSize() == 9 &&
               !q3.loadFromFile("none.txt") && !q3.loadBinary("none.bin");
    remove(qTxt.c_str());
    remove(qBin.c_str());
    return qOk;
}

static bool testCompleteBinaryTreeOps() {
    CompleteBinaryTree tree;
    if (tree.getSize() != 0 || tree.find("10") || tree.remove("10") ||
        !tree.isComplete() || tree.findSuccessor("10") != "NOT_FOUND" ||
        tree.findPredecessor("10") != "NOT_FOUND") {
        return false;
    }
    if (capturePrint([&]() {
            tree.printBFS();
            tree.printTree();
        }).find("EMPTY") == string::npos) {
        return false;
    }

    tree.insert("root");
    if (!tree.remove("root") || tree.getSize() != 0) {
        return false;
    }

    const string vals[] = {"A", "B", "C", "D", "E", "F", "G"};
    for (const string& v : vals) {
        tree.insert(v);
    }
    if (tree.getSize() != 7 || !tree.isComplete() || !tree.find("E") ||
        tree.find("ZZ")) {
        return false;
    }
    // In-order of level-order [A, B, C, D, E, F, G]: D, B, E, A, F, C, G.
    if (tree.findPredecessor("D") != "NOT_FOUND" ||
        tree.findSuccessor("D") != "B" ||
        tree.findPredecessor("A") != "E" ||
        tree.findSuccessor("G") != "NOT_FOUND") {
        return false;
    }
    if (tree.remove("missing") || !tree.remove("B") || !tree.remove("C") ||
        !tree.isComplete() || tree.find("B") || tree.getSize() != 5) {
        return false;
    }

    string trav = capturePrint([&]() {
        tree.printPreOrder();
        tree.printInOrder();
        tree.printPostOrder();
        tree.printBFS();
        tree.printTree();
    });
    if (trav.find("A") == string::npos) {
        return false;
    }

    const string txt = "test_cbt.txt";
    const string bin = "test_cbt.bin";
    const string bad = "test_cbt_bad.bin";
    tree.saveToFile(txt);
    tree.saveBinary(bin);
    CompleteBinaryTree tLoaded;
    CompleteBinaryTree bLoaded;
    bool loadedOk = tLoaded.loadFromFile(txt) && bLoaded.loadBinary(bin) &&
                    tLoaded.getSize() == 5 && bLoaded.getSize() == 5 &&
                    bLoaded.isComplete() && bLoaded.find("G");
    static const char badHdr[] = {'X', 1};
    writeRawFile(bad, badHdr, sizeof(badHdr));
    bool badOk = !tLoaded.loadFromFile("no.txt") && !tLoaded.loadFromFile(bad) &&
                 !bLoaded.loadBinary("no.bin") && !bLoaded.loadBinary(bad);
    static const char trunc[] = {'T', 1, 0, 0, 0, 5, 0, 0, 0, 'h', 'i'};
    writeRawFile(bad, trunc, sizeof(trunc));
    badOk = badOk && !bLoaded.loadBinary(bad);
    remove(txt.c_str());
    remove(bin.c_str());
    remove(bad.c_str());
    return loadedOk && badOk;
}

static bool testLinearTableOpsAndIO() {
    LinearTable ht;
    if (ht.getSize() != 0 || ht.get("k1") != "NOT_FOUND" || ht.contains("k1") ||
        ht.remove("k1")) {
        return false;
    }
    if (capturePrint([&]() { ht.print(); }).find("EMPTY") == string::npos) {
        return false;
    }
    for (int i = 0; i < 60; ++i) {
        ht.insert("key" + to_string(i), "val" + to_string(i));
    }
    ht.insert("key5", "updated5");
    if (ht.getSize() != 60 || ht.get("key5") != "updated5" ||
        !ht.contains("key49")) {
        return false;
    }
    for (int i = 0; i < 20; ++i) {
        if (!ht.remove("key" + to_string(i))) {
            return false;
        }
    }
    if (ht.getSize() != 40 || ht.get("key0") != "NOT_FOUND" ||
        ht.get("key35") != "val35") {
        return false;
    }
    ht.insert("key0", "reborn0");
    if (ht.get("key0") != "reborn0" || ht.getSize() != 41) {
        return false;
    }
    capturePrint([&]() { ht.print(); });

    const string txt = "test_lt.txt";
    const string bin = "test_lt.bin";
    const string bad = "test_lt_bad.txt";
    ht.saveToFile(txt);
    ht.saveBinary(bin);
    LinearTable tLoaded;
    LinearTable bLoaded;
    bool loadedOk = tLoaded.loadFromFile(txt) && bLoaded.loadBinary(bin) &&
                    tLoaded.getSize() == 41 &&
                    tLoaded.get("key0") == "reborn0" &&
                    bLoaded.get("key59") == "val59";
    writeRawFile(bad, "P\norphan_key\n", 13);
    bool badOk = !tLoaded.loadFromFile("no.txt") && !tLoaded.loadFromFile(bad) &&
                 !bLoaded.loadBinary("no.bin");
    writeRawFile(bad, "X\n", 2);
    badOk = badOk && !tLoaded.loadFromFile(bad) && !bLoaded.loadBinary(bad);
    static const char badTrunc[] = {'P', 1, 0, 0, 0, 4, 0, 0, 0, 'a', 'b'};
    writeRawFile(bad, badTrunc, sizeof(badTrunc));
    badOk = badOk && !bLoaded.loadBinary(bad);
    remove(txt.c_str());
    remove(bin.c_str());
    remove(bad.c_str());
    ht.create();
    return loadedOk && badOk && ht.getSize() == 0;
}

static bool testDoubleHashTableOpsAndIO() {
    DoubleHashTable ht;
    if (ht.getSize() != 0 || ht.get("k1") != "NOT_FOUND" || ht.contains("k1") ||
        ht.remove("k1")) {
        return false;
    }
    if (capturePrint([&]() { ht.print(); }).find("EMPTY") == string::npos) {
        return false;
    }
    for (int i = 0; i < 80; ++i) {
        ht.insert("dh" + to_string(i), "val" + to_string(i));
    }
    ht.insert("dh7", "updated7");
    if (ht.getSize() != 80 || ht.get("dh7") != "updated7" ||
        !ht.contains("dh79")) {
        return false;
    }
    for (int i = 0; i < 30; ++i) {
        if (!ht.remove("dh" + to_string(i))) {
            return false;
        }
    }
    if (ht.getSize() != 50 || ht.get("dh0") != "NOT_FOUND" ||
        ht.get("dh77") != "val77") {
        return false;
    }
    ht.insert("dh0", "again0");
    if (ht.get("dh0") != "again0" || ht.getSize() != 51) {
        return false;
    }
    capturePrint([&]() { ht.print(); });

    const string txt = "test_dh.txt";
    const string bin = "test_dh.bin";
    const string bad = "test_dh_bad.txt";
    ht.saveToFile(txt);
    ht.saveBinary(bin);
    DoubleHashTable tLoaded;
    DoubleHashTable bLoaded;
    bool loadedOk = tLoaded.loadFromFile(txt) && bLoaded.loadBinary(bin) &&
                    tLoaded.getSize() == 51 &&
                    tLoaded.get("dh0") == "again0" &&
                    bLoaded.get("dh79") == "val79";
    writeRawFile(bad, "H\norphan_key\n", 13);
    bool badOk = !tLoaded.loadFromFile("no.txt") && !tLoaded.loadFromFile(bad) &&
                 !bLoaded.loadBinary("no.bin");
    writeRawFile(bad, "X\n", 2);
    badOk = badOk && !tLoaded.loadFromFile(bad) && !bLoaded.loadBinary(bad);
    static const char badTrunc[] = {'H', 1, 0, 0, 0, 4, 0, 0, 0, 'a', 'b'};
    writeRawFile(bad, badTrunc, sizeof(badTrunc));
    badOk = badOk && !bLoaded.loadBinary(bad);
    remove(txt.c_str());
    remove(bin.c_str());
    remove(bad.c_str());
    ht.create();
    return loadedOk && badOk && ht.getSize() == 0;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif
    cout << "=== Запуск модульных тестов (C++, вариант 15) ===" << endl;
    runTest("MyArray: базовые операции и границы", testArrayBasicAndBounds);
    runTest("MyArray: текстовая и бинарная сериализация", testArraySerialization);
    runTest("ForwardList: операции со списком", testForwardListOps);
    runTest("ForwardList: текстовая и бинарная сериализация",
            testForwardListSerialization);
    runTest("DoubleList: операции и сериализация", testDoubleListOpsAndIO);
    runTest("MyStack и MyQueue: LIFO/FIFO и сериализация", testStackAndQueueOps);
    runTest("CompleteBinaryTree: полнота, удаление и сериализация",
            testCompleteBinaryTreeOps);
    runTest("LinearTable: пробирование, коллизии и сериализация",
            testLinearTableOpsAndIO);
    runTest("DoubleHashTable: двойное хеширование и сериализация",
            testDoubleHashTableOpsAndIO);

    cout << "Итого: " << passedTests << " из " << totalTests
         << (passedTests == totalTests ? " — все тесты: пройдено"
                                       : " — есть тесты: не пройдено")
         << endl;
    return (passedTests == totalTests) ? 0 : 1;
}
