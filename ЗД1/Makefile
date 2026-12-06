CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -I.
LINT_FLAGS = -Wall -Wextra -Wpedantic -Wshadow -Wformat=2 -Wcast-align -Wconversion -Wsign-conversion -Wnull-dereference -Wold-style-cast -Werror

SRCS = main.cpp database.cpp interactive.cpp tests.cpp value.cpp data_structures/CompleteBinaryTree.cpp
HDRS = database.hpp interactive.hpp tests.hpp value.hpp \
       data_structures/Array.hpp data_structures/OneLinkedList.hpp \
       data_structures/DoublyLinkedList.hpp data_structures/Stack.hpp \
       data_structures/Queue.hpp data_structures/HashTable.hpp \
       data_structures/CompleteBinaryTree.hpp
TARGET = task1

.PHONY: all rust lint lint-cpp lint-rust test clean

all: $(TARGET) rust

$(TARGET): $(SRCS) $(HDRS)
	$(CXX) $(CXXFLAGS) $(LINT_FLAGS) $(SRCS) -o $(TARGET)

rust:
	cd rust && cargo build

lint: lint-cpp lint-rust

lint-cpp:
	$(CXX) -std=c++17 -fsyntax-only -I. $(LINT_FLAGS) $(SRCS)
	@if command -v clang-tidy >/dev/null 2>&1; then \
		clang-tidy $(SRCS) -- -std=c++17 -I.; \
	fi
	@if command -v cppcheck >/dev/null 2>&1; then \
		cppcheck --enable=all --std=c++17 --suppress=missingIncludeSystem -I. $(SRCS); \
	fi

lint-rust:
	cd rust && cargo clippy --all-targets -- -D warnings && cargo fmt --check

test: $(TARGET) rust
	./$(TARGET) --test
	cd rust && cargo run --quiet -- --test

clean:
	rm -f $(TARGET) $(TARGET).exe *.o *.data
	cd rust && cargo clean
