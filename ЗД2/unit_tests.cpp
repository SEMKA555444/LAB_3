#include "database.hpp"
#include "test_framework.hpp"

#include <cstdio>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

TEST_CASE("Array", "Constructors_RuleOfFive_And_Bounds") {
    Array<int> emptyArr(0);
    REQUIRE(emptyArr.isEmpty());
    REQUIRE_EQ(emptyArr.length(), static_cast<size_t>(0));
    REQUIRE(emptyArr.capacity() >= static_cast<size_t>(1));
    REQUIRE(!emptyArr.popBack());
    REQUIRE(!emptyArr.erase(0));
    REQUIRE(!emptyArr.set(0, 10));
    REQUIRE(!emptyArr.insert(1, 5));

    int dummy = 0;
    REQUIRE(!emptyArr.tryGet(0, dummy));
    REQUIRE_THROWS(emptyArr.get(0));
    REQUIRE_THROWS(emptyArr.at(0));

    emptyArr.reserve(1);
    emptyArr.reserve(8);
    REQUIRE_EQ(emptyArr.capacity(), static_cast<size_t>(8));

    emptyArr.pushBack(10);
    emptyArr.pushBack(20);
    emptyArr.pushBack(30);
    REQUIRE(emptyArr.insert(1, 15));
    REQUIRE(emptyArr.set(2, 25));
    REQUIRE_EQ(emptyArr.get(0), 10);
    REQUIRE_EQ(emptyArr.get(1), 15);
    REQUIRE_EQ(emptyArr.get(2), 25);
    REQUIRE_EQ(emptyArr.at(3), 30);
    const Array<int>& constRef = emptyArr;
    REQUIRE_EQ(constRef.at(1), 15);
    REQUIRE(emptyArr.tryGet(1, dummy));
    REQUIRE_EQ(dummy, 15);

    ostringstream oss;
    emptyArr.print(oss);
    REQUIRE_EQ(oss.str(), string("10 15 25 30\n"));

    Array<int> copied(emptyArr);
    Array<int>& selfRef = copied;
    copied = selfRef;
    Array<int> assigned;
    assigned = copied;
    REQUIRE_EQ(assigned.toVector(), vector<int>({10, 15, 25, 30}));

    Array<int> moved(move(copied));
    REQUIRE(moved.erase(1));
    REQUIRE(moved.popBack());
    REQUIRE_EQ(moved.toVector(), vector<int>({10, 25}));

    Array<int> moveAssigned;
    Array<int>& moveSelf = moved;
    moved = move(moveSelf);
    moveAssigned = move(moved);
    REQUIRE_EQ(moveAssigned.length(), static_cast<size_t>(2));
    moveAssigned.pushBack(99);
    moveAssigned.clear();
    REQUIRE(moveAssigned.isEmpty());
}

TEST_CASE("OneLinkedList", "Insertions_Removals_Print_And_RuleOfFive") {
    OneLinkedList<int> list;
    REQUIRE(list.isEmpty());
    REQUIRE(!list.popFront());
    REQUIRE(!list.popBack());
    int out = 0;
    REQUIRE(!list.getAt(0, out));
    REQUIRE(!list.insertBefore(1, 2));
    REQUIRE(!list.insertAfter(1, 2));
    REQUIRE(!list.removeBefore(1));
    REQUIRE(!list.removeAfter(1));
    REQUIRE_EQ(list.searchByValue(42), -1);

    list.pushBack(10);
    REQUIRE(list.popBack());
    REQUIRE(list.isEmpty());

    list.pushBack(20);
    list.pushFront(10);
    list.pushBack(30);
    REQUIRE(list.insertBefore(10, 5));
    REQUIRE(list.insertBefore(20, 15));
    REQUIRE(!list.insertBefore(999, 1));
    REQUIRE(list.insertAfter(30, 35));
    REQUIRE(list.insertAfter(20, 25));
    REQUIRE(!list.insertAfter(999, 1));

    REQUIRE_EQ(list.toVector(), vector<int>({5, 10, 15, 20, 25, 30, 35}));
    REQUIRE(list.getAt(3, out));
    REQUIRE_EQ(out, 20);
    REQUIRE_EQ(list.searchByValue(25), 4);

    REQUIRE(!list.removeBefore(5));
    REQUIRE(list.removeBefore(10));
    REQUIRE(list.removeBefore(25));
    REQUIRE(!list.removeBefore(999));
    REQUIRE(list.removeAfter(30));
    REQUIRE(list.removeAfter(15));
    REQUIRE(!list.removeAfter(30));
    REQUIRE(!list.removeAfter(999));

    list.pushBack(15);
    list.pushFront(15);
    REQUIRE_EQ(list.removeByValue(15), static_cast<size_t>(3));
    REQUIRE(list.removeByValue(999) == 0);

    ostringstream p1;
    ostringstream p2;
    ostringstream p3;
    ostringstream p4;
    list.print(p1);
    list.printReverse(p2);
    list.printAscending(p3);
    list.printDescending(p4);
    REQUIRE(!p1.str().empty());
    REQUIRE(!p2.str().empty());
    REQUIRE(!p3.str().empty());
    REQUIRE(!p4.str().empty());

    OneLinkedList<int> copied(list);
    OneLinkedList<int>& selfRef = copied;
    copied = selfRef;
    OneLinkedList<int> assigned;
    assigned = copied;
    REQUIRE_EQ(assigned.length(), list.length());
    OneLinkedList<int> moved(move(copied));
    OneLinkedList<int>& moveSelf = moved;
    moved = move(moveSelf);
    assigned = move(moved);
    REQUIRE(assigned.popFront());
    assigned.clear();
    REQUIRE(assigned.isEmpty());
}

TEST_CASE("DoublyLinkedList", "Bidirectional_Operations_And_RuleOfFive") {
    DoublyLinkedList<int> list;
    REQUIRE(list.isEmpty());
    REQUIRE(!list.popFront());
    REQUIRE(!list.popBack());
    int out = 0;
    REQUIRE(!list.getAt(0, out));
    REQUIRE(!list.insertBefore(1, 2));
    REQUIRE(!list.insertAfter(1, 2));
    REQUIRE(!list.removeBefore(1));
    REQUIRE(!list.removeAfter(1));

    list.pushFront(10);
    REQUIRE(list.popFront());
    REQUIRE(list.isEmpty());

    list.pushBack(20);
    list.pushFront(10);
    list.pushBack(30);
    REQUIRE(list.insertBefore(10, 5));
    REQUIRE(list.insertBefore(20, 15));
    REQUIRE(list.insertAfter(30, 35));
    REQUIRE(list.insertAfter(20, 25));
    REQUIRE_EQ(list.toVector(), vector<int>({5, 10, 15, 20, 25, 30, 35}));

    REQUIRE(list.getAt(4, out));
    REQUIRE_EQ(out, 25);
    REQUIRE_EQ(list.searchByValue(15), 2);
    REQUIRE_EQ(list.searchByValue(777), -1);

    REQUIRE(!list.removeBefore(5));
    REQUIRE(list.removeBefore(10));
    REQUIRE(list.removeBefore(25));
    REQUIRE(list.removeAfter(30));
    REQUIRE(list.removeAfter(15));
    REQUIRE(!list.removeAfter(30));

    list.pushFront(30);
    list.pushBack(30);
    REQUIRE_EQ(list.removeByValue(30), static_cast<size_t>(3));
    REQUIRE(list.popBack());

    list.pushBack(40);
    list.pushBack(5);
    ostringstream p1;
    ostringstream p2;
    ostringstream p3;
    ostringstream p4;
    list.print(p1);
    list.printReverse(p2);
    list.printAscending(p3);
    list.printDescending(p4);
    REQUIRE(!p1.str().empty());
    REQUIRE(!p2.str().empty());
    REQUIRE(!p3.str().empty());
    REQUIRE(!p4.str().empty());

    DoublyLinkedList<int> copied(list);
    DoublyLinkedList<int>& selfRef = copied;
    copied = selfRef;
    DoublyLinkedList<int> assigned;
    assigned = copied;
    DoublyLinkedList<int> moved(move(copied));
    DoublyLinkedList<int>& moveSelf = moved;
    moved = move(moveSelf);
    assigned = move(moved);
    REQUIRE_EQ(assigned.length(), list.length());
    assigned.clear();
    REQUIRE(assigned.isEmpty());
}

TEST_CASE("Stack_And_Queue", "LIFO_FIFO_Exceptions_And_RuleOfFive") {
    Stack<int> st;
    int val = 0;
    REQUIRE(st.isEmpty());
    REQUIRE(!st.pop());
    REQUIRE(!st.pop(val));
    REQUIRE(!st.top(val));
    REQUIRE_THROWS(st.peek());

    ostringstream stEmptyOut;
    st.print(stEmptyOut);
    REQUIRE_EQ(stEmptyOut.str(), string("Stack is empty\n"));

    st.push(1);
    st.push(2);
    st.push(3);
    REQUIRE_EQ(st.size(), static_cast<size_t>(3));
    REQUIRE_EQ(st.peek(), 3);
    REQUIRE(st.top(val));
    REQUIRE_EQ(val, 3);
    REQUIRE_EQ(st.toVectorBottomToTop(), vector<int>({1, 2, 3}));

    ostringstream stOut;
    st.print(stOut);
    REQUIRE(!stOut.str().empty());

    Stack<int> stCopy(st);
    Stack<int>& stSelf = stCopy;
    stCopy = stSelf;
    Stack<int> stAssign;
    stAssign = stCopy;
    Stack<int> stMoved(move(stCopy));
    Stack<int>& stMoveSelf = stMoved;
    stMoved = move(stMoveSelf);
    stAssign = move(stMoved);
    REQUIRE(stAssign.pop(val));
    REQUIRE_EQ(val, 3);
    stAssign.clear();
    REQUIRE(stAssign.isEmpty());

    Queue<string> q;
    string qVal;
    REQUIRE(q.isEmpty());
    REQUIRE(!q.pop());
    REQUIRE(!q.pop(qVal));
    REQUIRE(!q.front(qVal));
    REQUIRE_THROWS(q.peek());

    ostringstream qEmptyOut;
    q.print(qEmptyOut);
    REQUIRE_EQ(qEmptyOut.str(), string("Queue is empty\n"));

    q.push("a");
    q.push("b");
    q.push("c");
    REQUIRE_EQ(q.size(), static_cast<size_t>(3));
    REQUIRE_EQ(q.peek(), string("a"));
    REQUIRE(q.front(qVal));
    REQUIRE_EQ(qVal, string("a"));
    REQUIRE_EQ(q.toVector(), vector<string>({"a", "b", "c"}));

    ostringstream qOut;
    q.print(qOut);
    REQUIRE(!qOut.str().empty());

    Queue<string> qCopy(q);
    Queue<string>& qSelf = qCopy;
    qCopy = qSelf;
    Queue<string> qAssign;
    qAssign = qCopy;
    Queue<string> qMoved(move(qCopy));
    Queue<string>& qMoveSelf = qMoved;
    qMoved = move(qMoveSelf);
    qAssign = move(qMoved);
    REQUIRE(qAssign.pop(qVal));
    REQUIRE_EQ(qVal, string("a"));
    qAssign.clear();
    REQUIRE(qAssign.isEmpty());
}

TEST_CASE("HashTable", "LinearProbing_DoubleHashing_Tombstones_And_Rehash") {
    HashTable<int, int> lp(5, CollisionMode::LinearProbing, false);
    REQUIRE(lp.isEmpty());
    REQUIRE(!lp.remove(1));
    REQUIRE(!lp.contains(1));
    REQUIRE_EQ(lp.collisionMode(), CollisionMode::LinearProbing);
    REQUIRE(!lp.autoRehashEnabled());

    ostringstream htEmpty;
    lp.print(htEmpty);
    REQUIRE_EQ(htEmpty.str(), string("{}\n"));

    REQUIRE(lp.insert(1, 100));
    REQUIRE(lp.insert(6, 600));
    REQUIRE(lp.insert(11, 1100));
    REQUIRE(lp.insert(6, 650)); // overwrite existing key
    int v = 0;
    REQUIRE(lp.find(6, v));
    REQUIRE_EQ(v, 650);
    REQUIRE(lp.remove(6));
    REQUIRE(!lp.remove(6));
    REQUIRE(!lp.find(6, v));
    REQUIRE(lp.insert(16, 1600)); // reuse deleted tombstone
    REQUIRE(lp.contains(16));
    REQUIRE(lp.loadFactor() > 0.0);
    REQUIRE(lp.totalInsertProbes() > 0);
    REQUIRE(lp.totalFindProbes() > 0);
    lp.resetProbeStats();
    REQUIRE_EQ(lp.totalInsertProbes(), static_cast<size_t>(0));

    HashTable<string, int> dh(5, CollisionMode::DoubleHashing, true);
    for (int i = 0; i < 40; ++i) {
        REQUIRE(dh.insert("k_" + to_string(i), i * 3));
    }
    REQUIRE_EQ(dh.size(), static_cast<size_t>(40));
    REQUIRE(dh.capacity() >= static_cast<size_t>(40));
    REQUIRE(dh.find("k_27", v));
    REQUIRE_EQ(v, 81);

    for (int i = 0; i < 20; ++i) {
        REQUIRE(dh.remove("k_" + to_string(i)));
    }
    for (int i = 40; i < 65; ++i) {
        REQUIRE(dh.insert("k_" + to_string(i), i * 3));
    }
    ostringstream htOut;
    dh.print(htOut);
    REQUIRE(!htOut.str().empty());

    dh.clear();
    REQUIRE(dh.isEmpty());

    // HashTable with char keys
    HashTable<char, int> charHt(11, CollisionMode::DoubleHashing);
    REQUIRE(charHt.insert('a', 1));
    REQUIRE(charHt.insert('z', 26));
    REQUIRE(charHt.find('z', v) && v == 26);
}

TEST_CASE("CompleteBinaryTree", "Insert_Search_IsComplete_Remove_And_RuleOfFive") {
    CompleteBinaryTree emptyTree;
    REQUIRE(emptyTree.isEmpty());
    REQUIRE(emptyTree.isComplete());
    REQUIRE(!emptyTree.search(10.0));
    REQUIRE(!emptyTree.remove(10.0));
    double tmp = 0.0;
    REQUIRE(!emptyTree.findSuccessor(10.0, tmp));
    REQUIRE(!emptyTree.findPredecessor(10.0, tmp));

    ostringstream emptyPrint;
    emptyTree.printTree(emptyPrint);
    emptyTree.printInOrder(emptyPrint);
    REQUIRE(!emptyPrint.str().empty());

    CompleteBinaryTree single;
    single.insert(42.0);
    REQUIRE(!single.remove(99.0));
    REQUIRE(single.remove(42.0));
    REQUIRE(single.isEmpty());

    CompleteBinaryTree tree;
    for (int i = 1; i <= 7; ++i) {
        tree.insert(static_cast<double>(i * 10));
    }
    REQUIRE_EQ(tree.size(), static_cast<size_t>(7));
    REQUIRE(tree.isComplete());
    REQUIRE(tree.search(50.0));
    REQUIRE(!tree.search(999.0));

    REQUIRE_EQ(tree.toBfsVector(), vector<double>({10, 20, 30, 40, 50, 60, 70}));
    REQUIRE_EQ(tree.toPreOrderVector(), vector<double>({10, 20, 40, 50, 30, 60, 70}));
    REQUIRE_EQ(tree.toInOrderVector(), vector<double>({40, 20, 50, 10, 60, 30, 70}));
    REQUIRE_EQ(tree.toPostOrderVector(), vector<double>({40, 50, 20, 60, 70, 30, 10}));

    REQUIRE(tree.findSuccessor(20.0, tmp));
    REQUIRE_NEAR(tmp, 50.0, 1e-9);
    REQUIRE(!tree.findSuccessor(70.0, tmp));
    REQUIRE(tree.findPredecessor(50.0, tmp));
    REQUIRE_NEAR(tmp, 20.0, 1e-9);
    REQUIRE(!tree.findPredecessor(40.0, tmp));

    REQUIRE(tree.remove(20.0));
    REQUIRE(!tree.search(20.0));
    REQUIRE(tree.isComplete());
    REQUIRE(tree.remove(60.0));
    REQUIRE(tree.isComplete());
    REQUIRE(!tree.remove(12345.0));

    ostringstream tOut;
    tree.printPreOrder(tOut);
    tree.printInOrder(tOut);
    tree.printPostOrder(tOut);
    tree.printBFS(tOut);
    tree.printTree(tOut);
    REQUIRE(!tOut.str().empty());

    CompleteBinaryTree copy(tree);
    CompleteBinaryTree& selfRef = copy;
    copy = selfRef;
    CompleteBinaryTree assign;
    assign = copy;
    CompleteBinaryTree moved(move(copy));
    CompleteBinaryTree& moveSelf = moved;
    moved = move(moveSelf);
    assign = move(moved);
    REQUIRE_EQ(assign.size(), tree.size());
    assign.clear();
    REQUIRE(assign.isEmpty());
}

TEST_CASE("Value_And_Database", "Parsing_All_Queries_And_FilePersistence") {
    Value n1 = Value::parse("42.5");
    Value n2 = Value::parse("42.5");
    Value s1 = Value::parse("hello");
    Value s2 = Value::parse("world");
    REQUIRE(n1.isNumber());
    REQUIRE(!s1.isNumber());
    REQUIRE(n1 == n2);
    REQUIRE(n1 != s1);
    REQUIRE(n1 < s1);
    REQUIRE(s1 <= s2);
    REQUIRE(s2 > s1);
    REQUIRE(s2 >= n1);
    REQUIRE_EQ(Value::formatToken("hello world"), string("\"hello world\""));
    REQUIRE_EQ(Value::tokenize("HSET h 'my key' \"a\\\"b\"").size(), static_cast<size_t>(4));
    REQUIRE(hash<Value>{}(n1) != 0 || hash<Value>{}(s1) != 0);

    double d = 0.0;
    size_t idx = 0;
    REQUIRE(!Value::parseDoubleStrict("0x10", d));
    REQUIRE(!Value::parseDoubleStrict("", d));
    REQUIRE(!Value::parseIndexStrict("-1", idx));
    REQUIRE(!Value::parseIndexStrict("abc", idx));

    Database db;
    bool mod = false;
    const vector<string> cmds = {
        "MPUSH_BACK arr 10", "MINSERT arr 0 5", "MGET arr 1", "MSET arr 1 15",
        "MLEN arr", "MPRINT arr", "MDEL arr 0",
        "FPUSH_BACK fl 10", "FPUSH_FRONT fl 5", "FINSERT_BEFORE fl 10 7",
        "FINSERT_AFTER fl 10 20", "FGET fl 1", "FSEARCH fl 7", "FLEN fl",
        "FPRINT fl", "FPRINT_REV fl", "FPRINT_ASC fl", "FPRINT_DESC fl",
        "FDEL_BEFORE fl 10", "FDEL_AFTER fl 10", "FDEL fl 5", "FPOP_FRONT fl", "FPOP_BACK fl",
        "LPUSH_BACK dl 10", "LPUSH_FRONT dl 5", "LINSERT_BEFORE dl 10 7",
        "LINSERT_AFTER dl 10 20", "LGET dl 1", "LSEARCH dl 7", "LLEN dl",
        "LPRINT dl", "LPRINT_REV dl", "LPRINT_ASC dl", "LPRINT_DESC dl",
        "LDEL_BEFORE dl 10", "LDEL_AFTER dl 10", "LDEL dl 5", "LPOP_FRONT dl", "LPOP_BACK dl",
        "SPUSH st 1", "SPUSH st 2", "STOP st", "SSIZE st", "SPRINT st", "SPOP st",
        "QPUSH q 1", "QPUSH q 2", "QFRONT q", "QSIZE q", "QPRINT q", "QPOP q",
        "HSET ht k1 v1", "HSET ht k2 99", "HGET ht k1", "HCONTAINS ht k1", "HSIZE ht", "HPRINT ht", "HDEL ht k2",
        "TINSERT tr 10", "TINSERT tr 20", "TINSERT tr 30", "ISMEMBER tr 20",
        "TISCOMPLETE tr", "TSIZE tr", "TGET tr INORDER", "TGET tr PREORDER",
        "TGET tr POSTORDER", "TGET tr BFS", "TSUCC tr 20", "TPRED tr 10",
        "TPRINT tr", "TDEL tr", "TDEL tr 20",
        "PRINT arr", "PRINT fl", "PRINT dl", "PRINT st", "PRINT q", "PRINT ht", "PRINT tr"
    };
    for (const string& c : cmds) {
        REQUIRE(db.executeQuery(c, mod));
    }

    // Error / negative query branches
    REQUIRE(!db.executeQuery("UNKNOWN_CMD x", mod));
    REQUIRE(!db.executeQuery("PRINT missing_item", mod));
    REQUIRE(!db.executeQuery("MGET missing_arr 0", mod));
    REQUIRE(!db.executeQuery("MGET arr 999", mod));
    REQUIRE(!db.executeQuery("HGET ht missing_key", mod));
    REQUIRE(!db.executeQuery("TINSERT tr not_a_number", mod));

    const string path = "zd2_unit_tmp.data";
    REQUIRE(db.saveFile(path));
    Database reloaded;
    REQUIRE(reloaded.loadFile(path));
    REQUIRE_EQ(reloaded.arrays().at("arr").length(), static_cast<size_t>(1));
    REQUIRE(reloaded.hashTables().at("ht").contains("k1"));
    REQUIRE(reloaded.trees().at("tr").search(10.0));
    remove(path.c_str());
    REQUIRE(!reloaded.loadFile("non_existent_zd2_file_12345.data"));
}
