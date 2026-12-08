#!/bin/bash
set -e
mkdir -p build_cov coverage_html

SRCS="array.cpp linkedList.cpp doublyList.cpp stack.cpp Queue.cpp CompleteBinaryTree.cpp LinearTable.cpp DoubleHashTable.cpp"

for s in $SRCS; do
    g++ -std=c++17 -O0 -g --coverage -fprofile-dir=build_cov -c "$s" -o "build_cov/${s%.cpp}.o"
done

g++ -std=c++17 -O0 -g -I. -c tests/tests_main.cpp -o build_cov/tests_main.o
g++ -std=c++17 --coverage build_cov/*.o -o build_cov/tests_main

GCOV_PREFIX=build_cov GCOV_PREFIX_STRIP=99 ./build_cov/tests_main
gcov -o build_cov $SRCS
mv *.gcov build_cov/

g++ -std=c++17 tools/gcov_html.cpp -o build_cov/gcov_html
./build_cov/gcov_html build_cov coverage_html $SRCS
