TASKS = ЗД1 ЗД2 ЗД3

.PHONY: all cpp rust test bench coverage lint clean zd1 zd2 zd3

all: cpp rust

cpp:
	@for dir in $(TASKS); do \
		echo "=== [C++] Building $$dir ==="; \
		$(MAKE) -C $$dir; \
	done

rust:
	@for dir in $(TASKS); do \
		echo "=== [Rust] Building $$dir ==="; \
		(cd $$dir/rust && cargo build); \
	done

zd1:
	$(MAKE) -C ЗД1

zd2:
	$(MAKE) -C ЗД2

zd3:
	$(MAKE) -C ЗД3

lint:
	@for dir in $(TASKS); do \
		echo "=== [Lint] $$dir ==="; \
		$(MAKE) -C $$dir lint; \
	done

test:
	@for dir in $(TASKS); do \
		echo "=== [Test] $$dir ==="; \
		$(MAKE) -C $$dir test; \
	done

bench:
	$(MAKE) -C ЗД2 bench

coverage:
	$(MAKE) -C ЗД2 coverage

clean:
	@for dir in $(TASKS); do \
		$(MAKE) -C $$dir clean; \
	done
