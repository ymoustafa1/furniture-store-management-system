CXX ?= g++
CPPFLAGS += -Iinclude
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic
SOURCES := $(wildcard src/*/*.cpp)
HEADERS := $(wildcard include/store/*.hpp)

.PHONY: all clean
all: build/furniture-store

build:
	mkdir -p $@

build/furniture-store: $(SOURCES) $(HEADERS) | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SOURCES) $(LDFLAGS) $(LDLIBS) -o $@

clean:
	rm -rf build
