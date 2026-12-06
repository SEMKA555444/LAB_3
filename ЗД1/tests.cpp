#include "tests.hpp"
#include "database.hpp"

#include <cassert>
#include <cstdio>
#include <iostream>
#include <string>

using namespace std;

int runTests() {
    cout << "============================================================\n";
    cout << " Лабораторная работа 3. Задание 1 (Классы АСД - C++)\n";
    cout << "============================================================\n";

    // 1. Array
    Array<int> arr;
    arr.pushBack(10);
    arr.pushBack(30);
    assert(arr.insert(1, 20));
    assert(arr.length() == 3);
    assert(arr.get(1) == 20);
    assert(arr.set(2, 42));
    assert(arr.erase(0));
    assert(arr.length() == 2 && arr.get(0) == 20 && arr.get(1) == 42);
    Array<int> arrCopy(arr);
    assert(arrCopy.length() == 2 && arrCopy.get(1) == 42);
    cout << "[OK] Array<T> (ООП, Rule of Five, базовые операции)\n";

    // 2. OneLinkedList
    OneLinkedList<string> slist;
    slist.pushBack("b");
    slist.pushFront("a");
    slist.insertAfter("b", "c");
    slist.insertBefore("b", "ab");
    assert(slist.length() == 4);
    assert(slist.searchByValue("ab") == 1);
    assert(slist.removeBefore("b"));
    assert(slist.removeAfter("b"));
    assert(slist.length() == 2);
    cout << "[OK] OneLinkedList<T> (ООП, 4 способа вставки/удаления)\n";

    // 3. DoublyLinkedList
    DoublyLinkedList<int> dlist;
    dlist.pushBack(10);
    dlist.pushFront(5);
    dlist.insertBefore(10, 7);
    dlist.insertAfter(10, 15);
    assert(dlist.length() == 4);
    assert(dlist.removeByValue(7) == 1);
    assert(dlist.popFront() && dlist.popBack());
    assert(dlist.length() == 1);
    cout << "[OK] DoublyLinkedList<T> (ООП, двунаправленные операции)\n";

    // 4. Stack & Queue
    Stack<int> st;
    st.push(1);
    st.push(2);
    int topVal = 0;
    assert(st.top(topVal) && topVal == 2);
    assert(st.pop(topVal) && topVal == 2 && st.size() == 1);

    Queue<string> q;
    q.push("first");
    q.push("second");
    string qVal;
    assert(q.front(qVal) && qVal == "first");
    assert(q.pop(qVal) && qVal == "first" && q.size() == 1);
    cout << "[OK] Stack<T> и Queue<T>\n";

    // 5. HashTable (LP and DH)
    HashTable<string, int> ht(7, CollisionMode::DoubleHashing);
    for (int i = 0; i < 20; ++i) {
        assert(ht.insert("key_" + to_string(i), i * 10));
    }
    int foundVal = 0;
    assert(ht.size() == 20);
    assert(ht.find("key_15", foundVal) && foundVal == 150);
    assert(ht.remove("key_15") && !ht.contains("key_15"));
    cout << "[OK] HashTable<K, V> (DoubleHashing, Auto-Rehash, Delete)\n";

    // 6. CompleteBinaryTree (Вариант 15)
    CompleteBinaryTree tree;
    tree.insert(10);
    tree.insert(20);
    tree.insert(30);
    tree.insert(40);
    assert(tree.size() == 4);
    assert(tree.isComplete());
    assert(tree.search(30));
    double succ = 0.0;
    assert(tree.findSuccessor(20, succ));
    assert(tree.remove(20) && !tree.search(20) && tree.isComplete());
    CompleteBinaryTree treeCopy = tree;
    assert(treeCopy.size() == 3 && treeCopy.search(40));
    cout << "[OK] CompleteBinaryTree (Вариант 15, глубокое копирование, удаление)\n";

    // 7. Database CLI query execution + persistence
    const string tmpFile = "zd1_test_tmp.data";
    Database db;
    bool modified = false;
    assert(db.executeQuery("MPUSH_BACK myarr 10", modified) && modified);
    assert(db.executeQuery("HSET myhash lang cpp", modified));
    assert(db.executeQuery("TINSERT mytree 42", modified));
    assert(db.saveFile(tmpFile));

    Database reloaded;
    assert(reloaded.loadFile(tmpFile));
    assert(reloaded.arrays().at("myarr").length() == 1);
    Value hashOut;
    assert(reloaded.hashTables().at("myhash").find("lang", hashOut) && hashOut.asText() == "cpp");
    assert(reloaded.trees().at("mytree").search(42.0));
    remove(tmpFile.c_str());
    cout << "[OK] Database (многоструктурная БД и файловое сохранение)\n";

    cout << "Все проверки ЗД1 (C++) успешно пройдены!\n";
    return 0;
}
