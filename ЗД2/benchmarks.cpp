#include "benchmarks.hpp"
#include "data_structures/Array.hpp"
#include "data_structures/CompleteBinaryTree.hpp"
#include "data_structures/DoublyLinkedList.hpp"
#include "data_structures/HashTable.hpp"
#include "data_structures/OneLinkedList.hpp"
#include "data_structures/Queue.hpp"
#include "data_structures/Stack.hpp"

#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

template <typename Fn>
static double measureMs(Fn fn) {
    const auto t0 = chrono::steady_clock::now();
    fn();
    const auto t1 = chrono::steady_clock::now();
    return chrono::duration<double, milli>(t1 - t0).count();
}

static void printBenchRow(const string& name, size_t ops, double ms) {
    const double nsPerOp = (ops > 0) ? (ms * 1e6 / static_cast<double>(ops)) : 0.0;
    cout << left << setw(38) << name
         << right << setw(12) << ops
         << setw(14) << fixed << setprecision(3) << ms
         << setw(16) << fixed << setprecision(1) << nsPerOp << '\n';
}

void runBenchmarks() {
    cout << "================================================================================\n";
    cout << " ЛР3. Задание 2 — Benchmark производительности структур данных (C++)\n";
    cout << "================================================================================\n";
    cout << left << setw(38) << "Operation"
         << right << setw(12) << "Ops"
         << setw(14) << "Time (ms)"
         << setw(16) << "ns / op" << '\n';
    cout << string(80, '-') << '\n';

    constexpr size_t N_FAST = 20000;
    constexpr size_t N_LIST = 3000;
    constexpr size_t N_TREE = 1500;

    // 1. Array
    {
        Array<int> arr;
        const double msPush = measureMs([&]() {
            for (size_t i = 0; i < N_FAST; ++i) {
                arr.pushBack(static_cast<int>(i));
            }
        });
        printBenchRow("Array::pushBack", N_FAST, msPush);

        volatile long long sink = 0;
        const double msGet = measureMs([&]() {
            long long acc = 0;
            for (size_t i = 0; i < N_FAST; ++i) {
                acc += arr.get((i * 7919) % N_FAST);
            }
            sink = acc;
        });
        (void)sink;
        printBenchRow("Array::get (random)", N_FAST, msGet);

        Array<int> frontArr;
        const double msIns = measureMs([&]() {
            for (size_t i = 0; i < N_LIST; ++i) {
                frontArr.insert(0, static_cast<int>(i));
            }
        });
        printBenchRow("Array::insert(0)", N_LIST, msIns);
    }

    // 2. OneLinkedList
    {
        OneLinkedList<int> list;
        const double msPushFront = measureMs([&]() {
            for (size_t i = 0; i < N_FAST; ++i) {
                list.pushFront(static_cast<int>(i));
            }
        });
        printBenchRow("OneLinkedList::pushFront", N_FAST, msPushFront);

        const double msPopFront = measureMs([&]() {
            while (!list.isEmpty()) {
                list.popFront();
            }
        });
        printBenchRow("OneLinkedList::popFront", N_FAST, msPopFront);
    }

    // 3. DoublyLinkedList
    {
        DoublyLinkedList<int> list;
        const double msPushBack = measureMs([&]() {
            for (size_t i = 0; i < N_FAST; ++i) {
                list.pushBack(static_cast<int>(i));
            }
        });
        printBenchRow("DoublyLinkedList::pushBack", N_FAST, msPushBack);

        const double msPopBack = measureMs([&]() {
            while (!list.isEmpty()) {
                list.popBack();
            }
        });
        printBenchRow("DoublyLinkedList::popBack", N_FAST, msPopBack);
    }

    // 4. Stack & Queue
    {
        Stack<int> st;
        const double msSt = measureMs([&]() {
            for (size_t i = 0; i < N_FAST; ++i) {
                st.push(static_cast<int>(i));
            }
            while (!st.isEmpty()) {
                st.pop();
            }
        });
        printBenchRow("Stack::push + pop", N_FAST * 2, msSt);

        Queue<int> q;
        const double msQ = measureMs([&]() {
            for (size_t i = 0; i < N_FAST; ++i) {
                q.push(static_cast<int>(i));
            }
            while (!q.isEmpty()) {
                q.pop();
            }
        });
        printBenchRow("Queue::push + pop", N_FAST * 2, msQ);
    }

    // 5. HashTable (LP vs DH)
    {
        constexpr size_t HT_CAP = 10007;
        constexpr size_t HT_N = 8000;
        HashTable<int, int> lp(HT_CAP, CollisionMode::LinearProbing, false);
        HashTable<int, int> dh(HT_CAP, CollisionMode::DoubleHashing, false);

        const double msLpIns = measureMs([&]() {
            for (size_t i = 0; i < HT_N; ++i) {
                lp.insert(static_cast<int>(i * 37 + 11), static_cast<int>(i));
            }
        });
        const double msDhIns = measureMs([&]() {
            for (size_t i = 0; i < HT_N; ++i) {
                dh.insert(static_cast<int>(i * 37 + 11), static_cast<int>(i));
            }
        });
        printBenchRow("HashTable(LP)::insert (alpha~0.8)", HT_N, msLpIns);
        printBenchRow("HashTable(DH)::insert (alpha~0.8)", HT_N, msDhIns);

        int tmp = 0;
        const double msLpFind = measureMs([&]() {
            for (size_t i = 0; i < HT_N; ++i) {
                lp.find(static_cast<int>(i * 37 + 11), tmp);
            }
        });
        const double msDhFind = measureMs([&]() {
            for (size_t i = 0; i < HT_N; ++i) {
                dh.find(static_cast<int>(i * 37 + 11), tmp);
            }
        });
        printBenchRow("HashTable(LP)::find (alpha~0.8)", HT_N, msLpFind);
        printBenchRow("HashTable(DH)::find (alpha~0.8)", HT_N, msDhFind);
    }

    // 6. CompleteBinaryTree
    {
        CompleteBinaryTree tree;
        const double msIns = measureMs([&]() {
            for (size_t i = 0; i < N_TREE; ++i) {
                tree.insert(static_cast<double>(i));
            }
        });
        printBenchRow("CompleteBinaryTree::insert", N_TREE, msIns);

        const double msSearch = measureMs([&]() {
            for (size_t i = 0; i < N_TREE; ++i) {
                tree.search(static_cast<double>(i));
            }
        });
        printBenchRow("CompleteBinaryTree::search", N_TREE, msSearch);

        const double msCheck = measureMs([&]() {
            for (size_t i = 0; i < 200; ++i) {
                tree.isComplete();
            }
        });
        printBenchRow("CompleteBinaryTree::isComplete", 200, msCheck);
    }

    cout << "==================================================================================\n";
}
