CC ?= cc
CPPFLAGS += -D_POSIX_C_SOURCE=200809L -Iinclude
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2
LDLIBS += -lm

SOURCES := $(wildcard src/*.c)
OBJECTS := $(patsubst src/%.c,build/%.o,$(SOURCES))
CORE_OBJECTS := $(filter-out build/main.o,$(OBJECTS))
TESTS := $(patsubst tests/%.c,build/%,$(wildcard tests/test_*.c))

.PHONY: all run test clean
all: build/smart_power_monitor

build:
	mkdir -p build

build/%.o: src/%.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

build/smart_power_monitor: $(OBJECTS)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

build/test_%: tests/test_%.c $(CORE_OBJECTS) $(wildcard include/*.h) | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) $< $(CORE_OBJECTS) $(LDLIBS) -o $@

run: all
	./build/smart_power_monitor

test: all $(TESTS)
	@set -e; for test in $(TESTS); do ./$$test; done
	python3 tests/test_cli.py

clean:
	$(RM) $(OBJECTS) $(OBJECTS:.o=.d) build/smart_power_monitor $(TESTS)

-include $(OBJECTS:.o=.d)
