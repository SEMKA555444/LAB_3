CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -I.
LINT_FLAGS = -Wall -Wextra -Wpedantic -Wshadow -Wformat=2 -Wcast-align -Wconversion -Wsign-conversion -Wnull-dereference -Wold-style-cast -Werror

SRCS = main.cpp serializer.cpp interactive.cpp tests.cpp database.cpp value.cpp data_structures/CompleteBinaryTree.cpp
TARGET = task3

.PHONY: all rust lint test clean

all: $(TARGET) rust

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(LINT_FLAGS) $(SRCS) -o $(TARGET)

rust:
	cd rust && cargo build

lint:
	$(CXX) -std=c++17 -fsyntax-only -I. $(LINT_FLAGS) $(SRCS)
	cd rust && cargo clippy --all-targets -- -D warnings && cargo fmt --check

test: $(TARGET) rust
	./$(TARGET) --test
	cd rust && cargo test && cargo run --quiet -- --test

clean:
	rm -f $(TARGET) $(TARGET).exe *.o *.bin *.txt *.data
	cd rust && cargo clean
