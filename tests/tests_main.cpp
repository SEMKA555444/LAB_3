#include "CompleteBinaryTree.h"
#include "DoubleHashTable.h"
#include "LinearTable.h"
#include "Queue.h"
#include "array.h"
#include "doublyList.h"
#include "linkedList.h"
#include "stack.h"

#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

namespace {

template <typename Fn>
string capturePrint(Fn fn) {
    ostringstream oss;
    streambuf* oldBuf = cout.rdbuf(oss.rdbuf());
    fn();
    cout.rdbuf(oldBuf);
    return oss.str();
}

bool writeRawFile(const string& path, const char* data, size_t len) {
    ofstream out(path, ios::binary);
    if (!out) {
        return false;
    }
    out.write(data, static_cast<streamsize>(len));
    return out.good();
}

}  // namespace

TEST(MyArrayTest, BasicAndBounds) {
    MyArray arr;
    EXPECT_EQ(arr.length(), 0);
    EXPECT_EQ(arr.get(0), "ERROR: Index out of bounds");
    EXPECT_EQ(arr.get(-1), "ERROR: Index out of bounds");
    EXPECT_NE(capturePrint([&]() { arr.print(); }).find("[EMPTY]"), string::npos);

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

    EXPECT_EQ(arr.length(), 11);
    EXPECT_EQ(arr.get(0), "updated");
    EXPECT_NE(capturePrint([&]() { arr.print(); }).find("updated"), string::npos);

    MyArray other;
    other.push_back("x");
    arr.swap(other);
    EXPECT_EQ(arr.length(), 1);
    EXPECT_EQ(arr.get(0), "x");
    EXPECT_EQ(other.length(), 11);
}

TEST(MyArrayTest, Serialization) {
    const string txt = "test_arr.txt";
    const string bin = "test_arr.bin";
    const string bad = "test_arr_bad.bin";

    MyArray arr;
    arr.push_back("alpha");
    arr.push_back("");
    arr.push_back("gamma");
    ASSERT_TRUE(arr.saveToFile(txt));
    ASSERT_TRUE(arr.saveBinary(bin));

    MyArray tLoaded;
    MyArray bLoaded;
    ASSERT_TRUE(tLoaded.loadFromFile(txt));
    ASSERT_TRUE(bLoaded.loadBinary(bin));
    EXPECT_EQ(tLoaded.length(), 3);
    EXPECT_EQ(tLoaded.get(2), "gamma");
    EXPECT_EQ(bLoaded.length(), 3);
    EXPECT_EQ(bLoaded.get(1), "");

    static const char badHdr[] = {'X', 1, 0, 0, 0};
    ASSERT_TRUE(writeRawFile(bad, badHdr, sizeof(badHdr)));
    EXPECT_FALSE(tLoaded.loadFromFile("no_such_arr.txt"));
    EXPECT_FALSE(tLoaded.loadFromFile(bad));
    EXPECT_FALSE(bLoaded.loadBinary("no_such_arr.bin"));
    EXPECT_FALSE(bLoaded.loadBinary(bad));

    static const char badCnt[] = {'A', 2};
    ASSERT_TRUE(writeRawFile(bad, badCnt, sizeof(badCnt)));
    EXPECT_FALSE(bLoaded.loadBinary(bad));

    static const char trunc[] = {'A', 1, 0, 0, 0, 5, 0, 0, 0, 'a', 'b', 'c'};
    ASSERT_TRUE(writeRawFile(bad, trunc, sizeof(trunc)));
    EXPECT_FALSE(bLoaded.loadBinary(bad));

    remove(txt.c_str());
    remove(bin.c_str());
    remove(bad.c_str());
}

TEST(ForwardListTest, Operations) {
    ForwardList list;
    EXPECT_EQ(list.get_first(), "EMPTY");
    EXPECT_EQ(list.get_last(), "EMPTY");
    EXPECT_FALSE(list.find("a"));
    EXPECT_NE(capturePrint([&]() { list.print(); }).find("EMPTY"), string::npos);

    list.pop_front();
    list.pop_back();
    list.insert_before("a", "x");
    list.insert_after("a", "x");
    list.remove("a");
    list.remove_after("a");
    list.remove_before("a");
    EXPECT_EQ(list.get_first(), "EMPTY");
    EXPECT_EQ(list.get_last(), "EMPTY");

    list.push_back("solo");
    list.pop_back();
    EXPECT_EQ(list.get_first(), "EMPTY");
    EXPECT_EQ(list.get_last(), "EMPTY");
    EXPECT_FALSE(list.find("solo"));

    list.push_front("solo_front");
    list.pop_front();
    EXPECT_EQ(list.get_first(), "EMPTY");
    EXPECT_EQ(list.get_last(), "EMPTY");
    EXPECT_FALSE(list.find("solo_front"));

    list.push_front("b");
    list.push_back("d");
    list.insert_after("b", "c");
    list.insert_before("b", "a");
    list.insert_before("d", "c2");
    list.insert_before("missing", "z");
    list.insert_after("missing", "z");
    EXPECT_EQ(list.get_first(), "a");
    EXPECT_EQ(list.get_last(), "d");
    EXPECT_TRUE(list.find("c2"));
    EXPECT_TRUE(list.find("c"));
    EXPECT_FALSE(list.find("z"));

    list.remove_after("c2");
    EXPECT_FALSE(list.find("d"));
    EXPECT_EQ(list.get_last(), "c2");

    list.remove_before("b");
    EXPECT_FALSE(list.find("a"));
    EXPECT_EQ(list.get_first(), "b");

    list.remove_before("b");
    list.remove_before("missing");
    EXPECT_EQ(list.get_first(), "b");

    list.remove_before("c2");
    EXPECT_FALSE(list.find("c"));
    EXPECT_EQ(list.get_first(), "b");
    EXPECT_EQ(list.get_last(), "c2");

    list.push_front("top");
    list.remove("top");
    list.remove("missing");
    EXPECT_EQ(list.get_first(), "b");
    EXPECT_EQ(list.get_last(), "c2");
    EXPECT_FALSE(list.find("top"));

    list.pop_back();
    EXPECT_EQ(list.get_first(), "b");
    EXPECT_EQ(list.get_last(), "b");
    EXPECT_FALSE(list.find("c2"));

    list.pop_front();
    EXPECT_EQ(list.get_first(), "EMPTY");
    EXPECT_EQ(list.get_last(), "EMPTY");
    EXPECT_FALSE(list.find("b"));

    list.push_back("one");
    list.push_back("two");
    EXPECT_TRUE(list.find("one"));
    EXPECT_TRUE(list.find("two"));
    EXPECT_EQ(list.get_first(), "one");
    EXPECT_EQ(list.get_last(), "two");
    EXPECT_NE(capturePrint([&]() { list.print(); }).find("two"), string::npos);
}

TEST(ForwardListTest, Serialization) {
    const string txt = "test_fl.txt";
    const string bin = "test_fl.bin";
    const string bad = "test_fl_bad.bin";

    ForwardList list;
    list.push_back("first");
    list.push_back("");
    list.push_back("third");
    ASSERT_TRUE(list.saveToFile(txt));
    ASSERT_TRUE(list.saveBinary(bin));

    ForwardList tLoaded;
    ForwardList bLoaded;
    ASSERT_TRUE(tLoaded.loadFromFile(txt));
    ASSERT_TRUE(bLoaded.loadBinary(bin));
    EXPECT_EQ(tLoaded.get_first(), "first");
    EXPECT_EQ(bLoaded.get_last(), "third");

    ASSERT_TRUE(writeRawFile(bad, "Z\n", 2));
    EXPECT_FALSE(tLoaded.loadFromFile("missing.txt"));
    EXPECT_FALSE(tLoaded.loadFromFile(bad));
    EXPECT_FALSE(bLoaded.loadBinary("missing.bin"));
    EXPECT_FALSE(bLoaded.loadBinary(bad));

    static const char badCnt[] = {'L', 1};
    ASSERT_TRUE(writeRawFile(bad, badCnt, sizeof(badCnt)));
    EXPECT_FALSE(bLoaded.loadBinary(bad));

    static const char trunc[] = {'L', 1, 0, 0, 0, 4, 0, 0, 0, 'x', 'y'};
    ASSERT_TRUE(writeRawFile(bad, trunc, sizeof(trunc)));
    EXPECT_FALSE(bLoaded.loadBinary(bad));

    remove(txt.c_str());
    remove(bin.c_str());
    remove(bad.c_str());
}

TEST(DoubleListTest, OperationsAndIO) {
    DoubleList list;
    EXPECT_EQ(list.get_first(), "EMPTY");
    EXPECT_EQ(list.get_last(), "EMPTY");
    EXPECT_FALSE(list.find("x"));
    EXPECT_NE(capturePrint([&]() { list.print(); }).find("EMPTY"), string::npos);

    list.pop_front();
    list.pop_back();
    list.remove("x");
    list.remove_after("x");
    list.remove_before("x");
    EXPECT_EQ(list.get_first(), "EMPTY");
    EXPECT_EQ(list.get_last(), "EMPTY");

    list.push_back("only_back");
    list.pop_back();
    EXPECT_EQ(list.get_first(), "EMPTY");
    EXPECT_EQ(list.get_last(), "EMPTY");
    EXPECT_FALSE(list.find("only_back"));

    list.push_front("only_front");
    list.pop_front();
    EXPECT_EQ(list.get_first(), "EMPTY");
    EXPECT_EQ(list.get_last(), "EMPTY");
    EXPECT_FALSE(list.find("only_front"));

    list.push_back("b");
    list.push_front("a");
    list.insert_after("b", "c");
    list.insert_after("missing", "x");
    list.insert_before("a", "z");
    list.insert_before("c", "b2");
    list.insert_before("missing", "x");
    EXPECT_EQ(list.get_first(), "z");
    EXPECT_EQ(list.get_last(), "c");
    EXPECT_TRUE(list.find("b2"));
    EXPECT_FALSE(list.find("x"));

    list.remove_after("b");
    EXPECT_FALSE(list.find("b2"));
    EXPECT_TRUE(list.find("c"));

    list.remove_after("b");
    EXPECT_FALSE(list.find("c"));
    EXPECT_EQ(list.get_last(), "b");

    list.remove_before("z");
    list.remove_before("b");
    EXPECT_FALSE(list.find("a"));
    EXPECT_EQ(list.get_first(), "z");
    EXPECT_EQ(list.get_last(), "b");

    list.remove("z");
    list.remove("missing");
    EXPECT_EQ(list.get_first(), "b");
    EXPECT_EQ(list.get_last(), "b");
    EXPECT_FALSE(list.find("z"));

    list.remove("b");
    list.push_back("p");
    list.push_back("q");
    list.pop_front();
    EXPECT_EQ(list.get_first(), "q");
    EXPECT_EQ(list.get_last(), "q");
    EXPECT_FALSE(list.find("p"));

    list.pop_back();
    EXPECT_EQ(list.get_first(), "EMPTY");
    EXPECT_EQ(list.get_last(), "EMPTY");
    EXPECT_FALSE(list.find("q"));

    list.push_back("one");
    list.push_back("two");
    EXPECT_TRUE(list.find("one"));
    EXPECT_TRUE(list.find("two"));
    EXPECT_EQ(list.get_first(), "one");
    EXPECT_EQ(list.get_last(), "two");
    EXPECT_NE(capturePrint([&]() { list.print(); }).find("one"), string::npos);

    const string txt = "test_dl.txt";
    const string bin = "test_dl.bin";
    const string bad = "test_dl_bad.bin";
    ASSERT_TRUE(list.saveToFile(txt));
    ASSERT_TRUE(list.saveBinary(bin));

    DoubleList tLoaded;
    DoubleList bLoaded;
    ASSERT_TRUE(tLoaded.loadFromFile(txt));
    ASSERT_TRUE(bLoaded.loadBinary(bin));
    EXPECT_EQ(tLoaded.get_last(), "two");
    EXPECT_EQ(bLoaded.get_first(), "one");

    static const char badHdr[] = {'A', 1};
    ASSERT_TRUE(writeRawFile(bad, badHdr, sizeof(badHdr)));
    EXPECT_FALSE(tLoaded.loadFromFile("no.txt"));
    EXPECT_FALSE(tLoaded.loadFromFile(bad));
    EXPECT_FALSE(bLoaded.loadBinary("no.bin"));
    EXPECT_FALSE(bLoaded.loadBinary(bad));

    static const char trunc[] = {'D', 1, 0, 0, 0, 3, 0, 0, 0, 'a'};
    ASSERT_TRUE(writeRawFile(bad, trunc, sizeof(trunc)));
    EXPECT_FALSE(bLoaded.loadBinary(bad));

    remove(txt.c_str());
    remove(bin.c_str());
    remove(bad.c_str());
}

TEST(StackAndQueueTest, LifoFifoAndSerialization) {
    MyStack st;
    EXPECT_TRUE(st.empty());
    EXPECT_EQ(st.pop(), "EMPTY");
    EXPECT_EQ(st.peek(), "EMPTY");
    EXPECT_NE(capturePrint([&]() { st.print(); }).find("EMPTY"), string::npos);

    for (int i = 0; i < 6; ++i) {
        st.push("s" + to_string(i));
    }
    EXPECT_EQ(st.getSize(), 6);
    EXPECT_EQ(st.peek(), "s5");
    EXPECT_EQ(st.pop(), "s5");
    capturePrint([&]() { st.print(); });

    const string sTxt = "test_s.txt";
    const string sBin = "test_s.bin";
    ASSERT_TRUE(st.saveToFile(sTxt));
    ASSERT_TRUE(st.saveBinary(sBin));

    MyStack st2;
    ASSERT_TRUE(st2.loadFromFile(sTxt));
    EXPECT_EQ(st2.pop(), "s4");

    MyStack st3;
    ASSERT_TRUE(st3.loadBinary(sBin));
    EXPECT_EQ(st3.getSize(), 5);
    EXPECT_FALSE(st3.loadFromFile("none.txt"));
    EXPECT_FALSE(st3.loadBinary("none.bin"));

    remove(sTxt.c_str());
    remove(sBin.c_str());

    MyQueue q;
    EXPECT_TRUE(q.empty());
    EXPECT_EQ(q.pop(), "EMPTY");
    EXPECT_EQ(q.peek(), "EMPTY");
    EXPECT_NE(capturePrint([&]() { q.print(); }).find("EMPTY"), string::npos);

    q.push("a");
    q.push("b");
    q.push("c");
    EXPECT_EQ(q.pop(), "a");
    EXPECT_EQ(q.pop(), "b");

    for (int i = 0; i < 8; ++i) {
        q.push("q" + to_string(i));
    }
    EXPECT_EQ(q.getSize(), 9);
    EXPECT_EQ(q.peek(), "c");
    capturePrint([&]() { q.print(); });

    const string qTxt = "test_q.txt";
    const string qBin = "test_q.bin";
    ASSERT_TRUE(q.saveToFile(qTxt));
    ASSERT_TRUE(q.saveBinary(qBin));

    MyQueue q2;
    MyQueue q3;
    ASSERT_TRUE(q2.loadFromFile(qTxt));
    ASSERT_TRUE(q3.loadBinary(qBin));
    EXPECT_EQ(q2.pop(), "c");
    EXPECT_EQ(q3.getSize(), 9);
    EXPECT_FALSE(q3.loadFromFile("none.txt"));
    EXPECT_FALSE(q3.loadBinary("none.bin"));

    remove(qTxt.c_str());
    remove(qBin.c_str());
}

TEST(CompleteBinaryTreeTest, CompletenessRemovalAndSerialization) {
    CompleteBinaryTree tree;
    EXPECT_EQ(tree.getSize(), 0);
    EXPECT_FALSE(tree.find("10"));
    EXPECT_FALSE(tree.remove("10"));
    EXPECT_TRUE(tree.isComplete());
    EXPECT_EQ(tree.findSuccessor("10"), "NOT_FOUND");
    EXPECT_EQ(tree.findPredecessor("10"), "NOT_FOUND");
    EXPECT_NE(capturePrint([&]() {
                  tree.printBFS();
                  tree.printTree();
              }).find("EMPTY"),
              string::npos);

    tree.insert("root");
    EXPECT_TRUE(tree.remove("root"));
    EXPECT_EQ(tree.getSize(), 0);

    const string vals[] = {"A", "B", "C", "D", "E", "F", "G"};
    for (const string& v : vals) {
        tree.insert(v);
    }
    EXPECT_EQ(tree.getSize(), 7);
    EXPECT_TRUE(tree.isComplete());
    EXPECT_TRUE(tree.find("E"));
    EXPECT_FALSE(tree.find("ZZ"));

    EXPECT_EQ(tree.findPredecessor("D"), "NOT_FOUND");
    EXPECT_EQ(tree.findSuccessor("D"), "B");
    EXPECT_EQ(tree.findPredecessor("A"), "E");
    EXPECT_EQ(tree.findSuccessor("G"), "NOT_FOUND");

    EXPECT_FALSE(tree.remove("missing"));
    EXPECT_TRUE(tree.remove("B"));
    EXPECT_TRUE(tree.remove("C"));
    EXPECT_TRUE(tree.isComplete());
    EXPECT_FALSE(tree.find("B"));
    EXPECT_EQ(tree.getSize(), 5);

    string trav = capturePrint([&]() {
        tree.printPreOrder();
        tree.printInOrder();
        tree.printPostOrder();
        tree.printBFS();
        tree.printTree();
    });
    EXPECT_NE(trav.find("A"), string::npos);

    const string txt = "test_cbt.txt";
    const string bin = "test_cbt.bin";
    const string bad = "test_cbt_bad.bin";
    ASSERT_TRUE(tree.saveToFile(txt));
    ASSERT_TRUE(tree.saveBinary(bin));

    CompleteBinaryTree tLoaded;
    CompleteBinaryTree bLoaded;
    ASSERT_TRUE(tLoaded.loadFromFile(txt));
    ASSERT_TRUE(bLoaded.loadBinary(bin));
    EXPECT_EQ(tLoaded.getSize(), 5);
    EXPECT_EQ(bLoaded.getSize(), 5);
    EXPECT_TRUE(bLoaded.isComplete());
    EXPECT_TRUE(bLoaded.find("G"));

    static const char badHdr[] = {'X', 1};
    ASSERT_TRUE(writeRawFile(bad, badHdr, sizeof(badHdr)));
    EXPECT_FALSE(tLoaded.loadFromFile("no.txt"));
    EXPECT_FALSE(tLoaded.loadFromFile(bad));
    EXPECT_FALSE(bLoaded.loadBinary("no.bin"));
    EXPECT_FALSE(bLoaded.loadBinary(bad));

    static const char trunc[] = {'T', 1, 0, 0, 0, 5, 0, 0, 0, 'h', 'i'};
    ASSERT_TRUE(writeRawFile(bad, trunc, sizeof(trunc)));
    EXPECT_FALSE(bLoaded.loadBinary(bad));

    remove(txt.c_str());
    remove(bin.c_str());
    remove(bad.c_str());
}

TEST(LinearTableTest, ProbingCollisionsAndIO) {
    LinearTable ht;
    EXPECT_EQ(ht.getSize(), 0);
    EXPECT_EQ(ht.get("k1"), "NOT_FOUND");
    EXPECT_FALSE(ht.contains("k1"));
    EXPECT_FALSE(ht.remove("k1"));
    EXPECT_NE(capturePrint([&]() { ht.print(); }).find("EMPTY"), string::npos);

    for (int i = 0; i < 60; ++i) {
        ht.insert("key" + to_string(i), "val" + to_string(i));
    }
    ht.insert("key5", "updated5");
    EXPECT_EQ(ht.getSize(), 60);
    EXPECT_EQ(ht.get("key5"), "updated5");
    EXPECT_TRUE(ht.contains("key49"));

    for (int i = 0; i < 20; ++i) {
        EXPECT_TRUE(ht.remove("key" + to_string(i)));
    }
    EXPECT_EQ(ht.getSize(), 40);
    EXPECT_EQ(ht.get("key0"), "NOT_FOUND");
    EXPECT_EQ(ht.get("key35"), "val35");

    ht.insert("key0", "reborn0");
    EXPECT_EQ(ht.get("key0"), "reborn0");
    EXPECT_EQ(ht.getSize(), 41);
    capturePrint([&]() { ht.print(); });

    const string txt = "test_lt.txt";
    const string bin = "test_lt.bin";
    const string bad = "test_lt_bad.txt";
    ASSERT_TRUE(ht.saveToFile(txt));
    ASSERT_TRUE(ht.saveBinary(bin));

    LinearTable tLoaded;
    LinearTable bLoaded;
    ASSERT_TRUE(tLoaded.loadFromFile(txt));
    ASSERT_TRUE(bLoaded.loadBinary(bin));
    EXPECT_EQ(tLoaded.getSize(), 41);
    EXPECT_EQ(tLoaded.get("key0"), "reborn0");
    EXPECT_EQ(bLoaded.get("key59"), "val59");

    ASSERT_TRUE(writeRawFile(bad, "P\norphan_key\n", 13));
    EXPECT_FALSE(tLoaded.loadFromFile("no.txt"));
    EXPECT_FALSE(tLoaded.loadFromFile(bad));
    EXPECT_FALSE(bLoaded.loadBinary("no.bin"));

    ASSERT_TRUE(writeRawFile(bad, "X\n", 2));
    EXPECT_FALSE(tLoaded.loadFromFile(bad));
    EXPECT_FALSE(bLoaded.loadBinary(bad));

    static const char badTrunc[] = {'P', 1, 0, 0, 0, 4, 0, 0, 0, 'a', 'b'};
    ASSERT_TRUE(writeRawFile(bad, badTrunc, sizeof(badTrunc)));
    EXPECT_FALSE(bLoaded.loadBinary(bad));

    remove(txt.c_str());
    remove(bin.c_str());
    remove(bad.c_str());

    ht.create();
    EXPECT_EQ(ht.getSize(), 0);
}

TEST(DoubleHashTableTest, DoubleHashingAndIO) {
    DoubleHashTable ht;
    EXPECT_EQ(ht.getSize(), 0);
    EXPECT_EQ(ht.get("k1"), "NOT_FOUND");
    EXPECT_FALSE(ht.contains("k1"));
    EXPECT_FALSE(ht.remove("k1"));
    EXPECT_NE(capturePrint([&]() { ht.print(); }).find("EMPTY"), string::npos);

    for (int i = 0; i < 80; ++i) {
        ht.insert("dh" + to_string(i), "val" + to_string(i));
    }
    ht.insert("dh7", "updated7");
    EXPECT_EQ(ht.getSize(), 80);
    EXPECT_EQ(ht.get("dh7"), "updated7");
    EXPECT_TRUE(ht.contains("dh79"));

    for (int i = 0; i < 30; ++i) {
        EXPECT_TRUE(ht.remove("dh" + to_string(i)));
    }
    EXPECT_EQ(ht.getSize(), 50);
    EXPECT_EQ(ht.get("dh0"), "NOT_FOUND");
    EXPECT_EQ(ht.get("dh77"), "val77");

    ht.insert("dh0", "again0");
    EXPECT_EQ(ht.get("dh0"), "again0");
    EXPECT_EQ(ht.getSize(), 51);
    capturePrint([&]() { ht.print(); });

    const string txt = "test_dh.txt";
    const string bin = "test_dh.bin";
    const string bad = "test_dh_bad.txt";
    ASSERT_TRUE(ht.saveToFile(txt));
    ASSERT_TRUE(ht.saveBinary(bin));

    DoubleHashTable tLoaded;
    DoubleHashTable bLoaded;
    ASSERT_TRUE(tLoaded.loadFromFile(txt));
    ASSERT_TRUE(bLoaded.loadBinary(bin));
    EXPECT_EQ(tLoaded.getSize(), 51);
    EXPECT_EQ(tLoaded.get("dh0"), "again0");
    EXPECT_EQ(bLoaded.get("dh79"), "val79");

    ASSERT_TRUE(writeRawFile(bad, "H\norphan_key\n", 13));
    EXPECT_FALSE(tLoaded.loadFromFile("no.txt"));
    EXPECT_FALSE(tLoaded.loadFromFile(bad));
    EXPECT_FALSE(bLoaded.loadBinary("no.bin"));

    ASSERT_TRUE(writeRawFile(bad, "X\n", 2));
    EXPECT_FALSE(tLoaded.loadFromFile(bad));
    EXPECT_FALSE(bLoaded.loadBinary(bad));

    static const char badTrunc[] = {'H', 1, 0, 0, 0, 4, 0, 0, 0, 'a', 'b'};
    ASSERT_TRUE(writeRawFile(bad, badTrunc, sizeof(badTrunc)));
    EXPECT_FALSE(bLoaded.loadBinary(bad));

    remove(txt.c_str());
    remove(bin.c_str());
    remove(bad.c_str());

    ht.create();
    EXPECT_EQ(ht.getSize(), 0);
}