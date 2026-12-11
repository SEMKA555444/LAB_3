#!/bin/bash
set -e

rm -rf build_cov coverage_html *.gcda *.gcno *.gcov
mkdir -p build_cov coverage_html

SRCS="array.cpp linkedList.cpp doublyList.cpp stack.cpp Queue.cpp CompleteBinaryTree.cpp LinearTable.cpp DoubleHashTable.cpp"

for s in $SRCS; do
    g++ -std=c++17 -O0 -g -I. --coverage -c "$s" -o "build_cov/${s%.cpp}.o"
done

g++ -std=c++17 -O0 -g -I. -c tests/tests_main.cpp -o build_cov/tests_main.o
g++ -std=c++17 --coverage build_cov/*.o -lgtest -lgtest_main -pthread -o build_cov/tests_main

./build_cov/tests_main
mv -f ./*.gcda build_cov/ 2>/dev/null || true

gcov -o build_cov $SRCS >/dev/null
for s in $SRCS; do
    if [ -f "${s}.gcov" ]; then
        mv -f "${s}.gcov" build_cov/
    fi
done
rm -f ./*.gcov

g++ -std=c++17 tools/gcov_html.cpp -o build_cov/gcov_html
./build_cov/gcov_html build_cov coverage_html $SRCS