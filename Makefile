CC ?= cc
CXX ?= c++
FLAGS ?= -O2
WARN = -Wall -Wextra -Wpedantic -Wconversion -Werror
.PHONY: all test clean
all: build/synthetic-c build/synthetic-cpp
build:
	mkdir -p $@
build/synthetic-c: c/synthetic.h c/main.c driver.h | build
	$(CC) -std=c11 $(WARN) $(FLAGS) c/main.c -o $@
build/synthetic-cpp: cpp/synthetic.hpp cpp/main.cpp driver.h | build
	$(CXX) -std=c++17 $(WARN) $(FLAGS) cpp/main.cpp -o $@
test: all
	python3 tests/check.py
clean:
	$(RM) build/synthetic-c build/synthetic-cpp
