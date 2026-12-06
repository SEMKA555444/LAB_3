#include "tests.hpp"
#include "serializer.hpp"

#include <cassert>
#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

static Database buildSampleDatabase() {
    Database db;
    bool mod = false;

    db.executeQuery("MPUSH_BACK arr 10", mod);
    db.executeQuery("MPUSH_BACK arr 3.14159", mod);
    db.executeQuery("MPUSH_BACK arr 'hello world'", mod);
    db.getOrCreateArray("arr").pushBack(Value("42")); // text "42" vs number 42
    db.getOrCreateArray("arr").pushBack(Value("line1\nline2\t\"quoted\""));

    db.executeQuery("FPUSH_BACK slist alpha", mod);
    db.executeQuery("FPUSH_BACK slist 100", mod);

    db.executeQuery("LPUSH_BACK dlist 1", mod);
    db.executeQuery("LPUSH_BACK dlist two", mod);

    db.executeQuery("SPUSH st bottom", mod);
    db.executeQuery("SPUSH st top", mod);

    db.executeQuery("QPUSH q first", mod);
    db.executeQuery("QPUSH q second", mod);

    HashTable<string, Value>& ht = db.getOrCreateHashTable("ht", CollisionMode::LinearProbing);
    ht.insert("k 1", Value(777.0));
    ht.insert("empty_str", Value(""));

    db.executeQuery("TINSERT tree 10", mod);
    db.executeQuery("TINSERT tree 20", mod);
    db.executeQuery("TINSERT tree 30", mod);
    db.executeQuery("TINSERT tree 40", mod);
    return db;
}

static void assertDatabasesEqual(const Database& a, const Database& b) {
    assert(a.arrays().at("arr").toVector() == b.arrays().at("arr").toVector());
    assert(!b.arrays().at("arr").get(3).isNumber());
    assert(b.arrays().at("arr").get(3).asText() == "42");
    assert(b.arrays().at("arr").get(4).asText() == "line1\nline2\t\"quoted\"");

    assert(a.singleLists().at("slist").toVector() == b.singleLists().at("slist").toVector());
    assert(a.doubleLists().at("dlist").toVector() == b.doubleLists().at("dlist").toVector());
    assert(a.stacks().at("st").toVectorBottomToTop() == b.stacks().at("st").toVectorBottomToTop());
    assert(a.queues().at("q").toVector() == b.queues().at("q").toVector());

    const auto& hta = a.hashTables().at("ht");
    const auto& htb = b.hashTables().at("ht");
    assert(hta.size() == htb.size());
    assert(hta.collisionMode() == htb.collisionMode());
    Value v;
    assert(htb.find("k 1", v) && v == Value(777.0));
    assert(htb.find("empty_str", v) && !v.isNumber() && v.asText().empty());

    assert(a.trees().at("tree").toBfsVector() == b.trees().at("tree").toBfsVector());
    assert(b.trees().at("tree").isComplete());
}

int runTests() {
    cout << "============================================================\n";
    cout << " ЛР3. Задание 3: Сериализация и десериализация (C++)\n";
    cout << " Форматы: Бинарный (LR3B) и Текстовый (LR3_TEXT v1)\n";
    cout << "============================================================\n";

    const Database original = buildSampleDatabase();

    // 1. Binary Database round-trip
    const string binPath = "zd3_test_cpp.bin";
    assert(BinarySerializer::saveDatabase(original, binPath));
    Database fromBin;
    assert(BinarySerializer::loadDatabase(fromBin, binPath));
    assertDatabasesEqual(original, fromBin);
    remove(binPath.c_str());
    cout << "[OK] Бинарная сериализация/десериализация Database (LR3B)\n";

    // 2. Text Database round-trip
    const string txtPath = "zd3_test_cpp.txt";
    assert(TextSerializer::saveDatabase(original, txtPath));
    Database fromTxt;
    assert(TextSerializer::loadDatabase(fromTxt, txtPath));
    assertDatabasesEqual(original, fromTxt);
    remove(txtPath.c_str());
    cout << "[OK] Текстовая сериализация/десериализация Database (LR3_TEXT v1)\n";

    // 3. Individual structure stream round-trips
    {
        stringstream ss;
        Array<Value> a;
        a.pushBack(Value(1.5));
        a.pushBack(Value("text"));
        assert(BinarySerializer::serializeArray(ss, a));
        Array<Value> a2;
        assert(BinarySerializer::deserializeArray(ss, a2));
        assert(a.toVector() == a2.toVector());
    }
    {
        stringstream ss;
        CompleteBinaryTree t;
        t.insert(5.0);
        t.insert(10.0);
        t.insert(15.0);
        assert(BinarySerializer::serializeTree(ss, t));
        CompleteBinaryTree t2;
        assert(BinarySerializer::deserializeTree(ss, t2));
        assert(t.toBfsVector() == t2.toBfsVector());
    }
    cout << "[OK] Потоковая сериализация отдельных структур\n";

    cout << "Все тесты ЗД3 (C++) успешно пройдены!\n";
    return 0;
}
