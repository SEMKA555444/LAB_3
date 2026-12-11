CXX      ?= g++
GCOV     ?= gcov
CARGO    ?= cargo

WARN_FLAGS := -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Werror
CXXFLAGS   ?= -std=c++17 $(WARN_FLAGS) -I.
GTEST_LIBS := -lgtest -lgtest_main -pthread

BUILD_DIR    := build
COV_DIR      := $(BUILD_DIR)/cov
HTML_DIR     := coverage_html
RUST_COV_DIR := rust_coverage_html
SERIAL_DIR   := $(BUILD_DIR)/serial_check

SRCS := array.cpp linkedList.cpp doublyList.cpp stack.cpp Queue.cpp \
        CompleteBinaryTree.cpp LinearTable.cpp DoubleHashTable.cpp
HDRS := array.h linkedList.h doublyList.h stack.h Queue.h \
        CompleteBinaryTree.h LinearTable.h DoubleHashTable.h
OBJS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(SRCS))

LAB_BIN   := $(BUILD_DIR)/lab3
TEST_BIN  := $(BUILD_DIR)/tests_main
BENCH_BIN := $(BUILD_DIR)/benchmark
GCOV_HTML := $(BUILD_DIR)/gcov_html
COV_BIN   := $(COV_DIR)/tests_main_cov

.PHONY: all clean clean-all test bench coverage coverage-gcovr rust-coverage \
        coverage-all lint check-std serial-cpp serial-rust serial-all \
        rust rust-lint rust-test rust-bench report-all test-all help

all: $(LAB_BIN) $(TEST_BIN) $(BENCH_BIN) $(GCOV_HTML) rust

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(COV_DIR):
	mkdir -p $(COV_DIR)

$(HTML_DIR):
	mkdir -p $(HTML_DIR)

$(RUST_COV_DIR):
	mkdir -p $(RUST_COV_DIR)

$(SERIAL_DIR):
	mkdir -p $(SERIAL_DIR)

$(BUILD_DIR)/%.o: %.cpp $(HDRS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -O2 -c $< -o $@

$(LAB_BIN): $(BUILD_DIR)/main.o $(OBJS)
	$(CXX) $(CXXFLAGS) -O2 $^ -o $@

$(BUILD_DIR)/tests_main.o: tests/tests_main.cpp $(HDRS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -O0 -g -c $< -o $@

$(TEST_BIN): $(BUILD_DIR)/tests_main.o $(OBJS)
	$(CXX) $(CXXFLAGS) $^ $(GTEST_LIBS) -o $@

$(BENCH_BIN): benchmark.cpp $(SRCS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -O3 $^ -o $@

$(GCOV_HTML): tools/gcov_html.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -O2 $< -o $@

test: $(TEST_BIN)
	./$(TEST_BIN)

bench: $(BENCH_BIN)
	./$(BENCH_BIN)

coverage: $(GCOV_HTML) | $(COV_DIR) $(HTML_DIR)
	rm -f $(COV_DIR)/*.gcno $(COV_DIR)/*.gcda $(COV_DIR)/*.gcov *.gcda *.gcno *.gcov
	for f in $(SRCS); do \
		$(CXX) $(CXXFLAGS) -O0 -g --coverage -c $$f -o $(COV_DIR)/$${f%.cpp}.o || exit 1; \
	done
	$(CXX) $(CXXFLAGS) -O0 -g -c tests/tests_main.cpp -o $(COV_DIR)/tests_main.o
	$(CXX) --coverage $(patsubst %.cpp,$(COV_DIR)/%.o,$(SRCS)) $(COV_DIR)/tests_main.o $(GTEST_LIBS) -o $(COV_BIN)
	./$(COV_BIN)
	mv -f ./*.gcda $(COV_DIR)/ 2>/dev/null || true
	$(GCOV) -o $(COV_DIR) $(SRCS) >/dev/null
	for f in $(SRCS); do \
		if [ -f "$${f}.gcov" ]; then mv -f "$${f}.gcov" $(COV_DIR)/; fi; \
	done
	rm -f ./*.gcov
	./$(GCOV_HTML) $(COV_DIR) $(HTML_DIR) $(SRCS)

coverage-gcovr: coverage
	@if command -v gcovr >/dev/null 2>&1; then \
		gcovr -r . --filter '^(array|linkedList|doublyList|stack|Queue|CompleteBinaryTree|LinearTable|DoubleHashTable)\.cpp$$' \
			--html --html-details -o $(HTML_DIR)/gcovr_report.html --fail-under-line 85; \
	else \
		echo "gcovr не найден; использован встроенный отчет $(HTML_DIR)/index.html"; \
	fi

rust-coverage: | $(RUST_COV_DIR)
	@if cargo llvm-cov --version >/dev/null 2>&1; then \
		cd rust && $(CARGO) llvm-cov --html --output-dir ../$(RUST_COV_DIR) --fail-under-lines 85; \
	elif cargo tarpaulin --version >/dev/null 2>&1; then \
		cd rust && $(CARGO) tarpaulin --out Html --output-dir ../$(RUST_COV_DIR) --fail-under 85; \
	else \
		echo "Установи cargo-llvm-cov (cargo install cargo-llvm-cov) для HTML-отчета Rust"; \
		exit 1; \
	fi

coverage-all: coverage rust-coverage
	@echo "HTML-отчет C++  : $(HTML_DIR)/index.html"
	@echo "HTML-отчет Rust : $(RUST_COV_DIR)/html/index.html"

serial-cpp: $(LAB_BIN) | $(SERIAL_DIR)
	rm -f $(SERIAL_DIR)/cpp_*
	./$(LAB_BIN) --file $(SERIAL_DIR)/cpp_txt --format text --query "FPUSH_BACK fl item1"
	./$(LAB_BIN) --file $(SERIAL_DIR)/cpp_txt --format text --query "FPUSH_BACK fl item2"
	./$(LAB_BIN) --file $(SERIAL_DIR)/cpp_txt --format text --query "PRINT fl"
	./$(LAB_BIN) --file $(SERIAL_DIR)/cpp_bin --format binary --query "LPUSH_BACK dl val1"
	./$(LAB_BIN) --file $(SERIAL_DIR)/cpp_bin --format binary --query "LPUSH_BACK dl val2"
	./$(LAB_BIN) --file $(SERIAL_DIR)/cpp_bin --format binary --query "PRINT dl"

serial-rust: rust | $(SERIAL_DIR)
	rm -f $(SERIAL_DIR)/rust_*
	cd rust && $(CARGO) run --quiet -- --file ../$(SERIAL_DIR)/rust_txt --format text --query "FPUSH_BACK fl item1"
	cd rust && $(CARGO) run --quiet -- --file ../$(SERIAL_DIR)/rust_txt --format text --query "FPUSH_BACK fl item2"
	cd rust && $(CARGO) run --quiet -- --file ../$(SERIAL_DIR)/rust_txt --format text --query "PRINT fl"
	cd rust && $(CARGO) run --quiet -- --file ../$(SERIAL_DIR)/rust_bin --format binary --query "LPUSH_BACK dl val1"
	cd rust && $(CARGO) run --quiet -- --file ../$(SERIAL_DIR)/rust_bin --format binary --query "LPUSH_BACK dl val2"
	cd rust && $(CARGO) run --quiet -- --file ../$(SERIAL_DIR)/rust_bin --format binary --query "PRINT dl"

serial-all: serial-cpp serial-rust

check-std:
	@if grep -rn "std::" *.h *.cpp tests/*.cpp tools/*.cpp; then \
		echo "ERROR: найдено использование std::"; \
		exit 1; \
	else \
		echo "Check zero std:: -> OK"; \
	fi

lint: check-std $(LAB_BIN) $(TEST_BIN) $(BENCH_BIN) $(GCOV_HTML)
	@if command -v cppcheck >/dev/null 2>&1; then \
		cppcheck --enable=warning,style,performance,portability --std=c++17 \
			--suppress=missingIncludeSystem --error-exitcode=1 \
			$(SRCS) main.cpp benchmark.cpp tests/tests_main.cpp tools/gcov_html.cpp; \
	else \
		echo "cppcheck не установлен — использована строгая проверка компилятора (-Werror)"; \
	fi
	@if command -v clang-tidy >/dev/null 2>&1; then \
		clang-tidy $(SRCS) main.cpp tests/tests_main.cpp -- $(CXXFLAGS); \
	else \
		echo "clang-tidy не установлен — пропущен"; \
	fi

rust:
	cd rust && $(CARGO) build --release

rust-lint:
	cd rust && $(CARGO) fmt --check
	cd rust && $(CARGO) clippy --all-targets -- -D warnings

rust-test:
	cd rust && $(CARGO) test -- --nocapture
	cd rust && $(CARGO) run --quiet -- --test

rust-bench:
	cd rust && $(CARGO) bench

report-all: coverage-all bench rust-bench serial-all
	@echo "=== Готово ==="

test-all: lint test coverage-all rust-lint rust-test serial-all

clean:
	rm -rf $(BUILD_DIR) $(HTML_DIR) $(RUST_COV_DIR) *.gcov *.gcda *.gcno

clean-all: clean
	cd rust && $(CARGO) clean

help:
	@echo "Цели Makefile (Linux, вариант 15):"
	@echo "  make all           - собрать C++ и Rust"
	@echo "  make test          - запустить C++ Google Test"
	@echo "  make bench         - запустить C++ бенчмарки"
	@echo "  make coverage      - HTML-отчет покрытия C++ (>= 85%) в $(HTML_DIR)/index.html"
	@echo "  make rust-coverage - HTML-отчет покрытия Rust (>= 85%) в $(RUST_COV_DIR)/"
	@echo "  make coverage-all  - собрать оба HTML-отчета покрытия (>= 85%)"
	@echo "  make serial-all    - проверить текстовую и бинарную сериализацию для C++ и Rust"
	@echo "  make report-all    - оба HTML-отчета, бенчмарки и сериализация"
	@echo "  make test-all      - полная проверка (линтеры, тесты, покрытие >= 85%, сериализация)"
	@echo "  make clean         - удалить артефакты сборки и HTML-отчеты"
```[cite: 29, 30]

