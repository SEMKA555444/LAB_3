#include "CompleteBinaryTree.h"
#include "DoubleHashTable.h"
#include "LinearTable.h"
#include "Queue.h"
#include "array.h"
#include "doublyList.h"
#include "linkedList.h"
#include "stack.h"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

template <typename Fn>
double measureMs(Fn fn) {
    auto start = chrono::high_resolution_clock::now();
    fn();
    auto finish = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> elapsed = finish - start;
    return elapsed.count();
}

static void runArrayBench(int n) {
    double ms = measureMs([n]() {
        MyArray arr;
        for (int i = 0; i < n; ++i) {
            arr.push_back("v" + to_string(i));
        }
        for (int i = 0; i < n; ++i) {
            volatile size_t len = arr.get(i).size();
            (void)len;
        }
    });
    cout << "MyArray         n=" << setw(5) << n << " : " << fixed
         << setprecision(3) << ms << " ms" << endl;
}

static void runForwardListBench(int n) {
    double ms = measureMs([n]() {
        ForwardList list;
        for (int i = 0; i < n; ++i) {
            list.push_front("v" + to_string(i));
        }
        for (int i = 0; i < n; ++i) {
            list.pop_front();
        }
    });
    cout << "ForwardList     n=" << setw(5) << n << " : " << fixed
         << setprecision(3) << ms << " ms" << endl;
}

static void runDoubleListBench(int n) {
    double ms = measureMs([n]() {
        DoubleList list;
        for (int i = 0; i < n; ++i) {
            list.push_back("v" + to_string(i));
        }
        for (int i = 0; i < n; ++i) {
            list.pop_back();
        }
    });
    cout << "DoubleList      n=" << setw(5) << n << " : " << fixed
         << setprecision(3) << ms << " ms" << endl;
}

static void runStackBench(int n) {
    double ms = measureMs([n]() {
        MyStack st;
        for (int i = 0; i < n; ++i) {
            st.push("v" + to_string(i));
        }
        while (!st.empty()) {
            st.pop();
        }
    });
    cout << "MyStack         n=" << setw(5) << n << " : " << fixed
         << setprecision(3) << ms << " ms" << endl;
}

static void runQueueBench(int n) {
    double ms = measureMs([n]() {
        MyQueue q;
        for (int i = 0; i < n; ++i) {
            q.push("v" + to_string(i));
        }
        while (!q.empty()) {
            q.pop();
        }
    });
    cout << "MyQueue         n=" << setw(5) << n << " : " << fixed
         << setprecision(3) << ms << " ms" << endl;
}

static void runTreeBench(int n) {
    double ms = measureMs([n]() {
        CompleteBinaryTree tree;
        for (int i = 0; i < n; ++i) {
            tree.insert("n" + to_string(i));
        }
        volatile bool ok = tree.find("n" + to_string(n / 2));
        (void)ok;
    });
    cout << "CompleteTree    n=" << setw(5) << n << " : " << fixed
         << setprecision(3) << ms << " ms" << endl;
}

static void runLinearHashBench(int n) {
    double ms = measureMs([n]() {
        LinearTable ht;
        for (int i = 0; i < n; ++i) {
            ht.insert("k" + to_string(i), "v" + to_string(i));
        }
        for (int i = 0; i < n; ++i) {
            volatile size_t len = ht.get("k" + to_string(i)).size();
            (void)len;
        }
    });
    cout << "LinearTable     n=" << setw(5) << n << " : " << fixed
         << setprecision(3) << ms << " ms" << endl;
}

static void runDoubleHashBench(int n) {
    double ms = measureMs([n]() {
        DoubleHashTable ht;
        for (int i = 0; i < n; ++i) {
            ht.insert("k" + to_string(i), "v" + to_string(i));
        }
        for (int i = 0; i < n; ++i) {
            volatile size_t len = ht.get("k" + to_string(i)).size();
            (void)len;
        }
    });
    cout << "DoubleHashTable n=" << setw(5) << n << " : " << fixed
         << setprecision(3) << ms << " ms" << endl;
}

int main() {
    cout << "=== C++ Benchmark (Variant 15) ===" << endl;
    const int linearSizes[] = {100, 1000, 10000};
    for (int n : linearSizes) {
        runArrayBench(n);
        runForwardListBench(n);
        runDoubleListBench(n);
        runStackBench(n);
        runQueueBench(n);
        runLinearHashBench(n);
        runDoubleHashBench(n);
    }

    const int treeSizes[] = {100, 500, 1000};
    for (int n : treeSizes) {
        runTreeBench(n);
    }
    return 0;
}
