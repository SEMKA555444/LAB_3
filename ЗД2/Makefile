CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -I.
LINT_FLAGS = -Wall -Wextra -Wpedantic -Wshadow -Wformat=2 -Wcast-align -Wconversion -Wsign-conversion -Wnull-dereference -Wold-style-cast -Werror
COV_FLAGS = -std=c++17 -O0 -g --coverage -I.

SRCS = main.cpp unit_tests.cpp benchmarks.cpp database.cpp value.cpp data_structures/CompleteBinaryTree.cpp
COV_SRCS = unit_tests.cpp database.cpp value.cpp data_structures/CompleteBinaryTree.cpp
TARGET = task2
COV_TARGET = task2_cov

.PHONY: all rust test bench coverage lint clean

all: $(TARGET) rust

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(LINT_FLAGS) $(SRCS) -o $(TARGET)

rust:
	cd rust && cargo build

test: $(TARGET) rust
	./$(TARGET) --test
	cd rust && cargo test

bench: $(TARGET) rust
	./$(TARGET) --bench
	cd rust && cargo run --release -- --bench

coverage: $(SRCS) tools/gcov_html.cpp
	rm -rf cov_out coverage_html *.gcda *.gcno *.gcov
	mkdir -p cov_out
	$(CXX) $(COV_FLAGS) $(SRCS) -o $(COV_TARGET)
	GCOV_PREFIX=cov_out GCOV_PREFIX_STRIP=99 ./$(COV_TARGET) --test
	cp *.gcno cov_out/
	gcov -o cov_out cov_out/*.gcda >/dev/null
	$(CXX) -std=c++17 -O2 -Wall -Wextra -Werror tools/gcov_html.cpp -o gcov_html
	./gcov_html . coverage_html

lint:
	$(CXX) -std=c++17 -fsyntax-only -I. $(LINT_FLAGS) $(SRCS)
	cd rust && cargo clippy --all-targets -- -D warnings && cargo fmt --check

clean:
	rm -rf $(TARGET) $(TARGET).exe $(COV_TARGET) $(COV_TARGET).exe gcov_html gcov_html.exe cov_out coverage_html *.gcda *.gcno *.gcov *.o *.data
	cd rust && cargo clean
