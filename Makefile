CXX ?= g++
CPPFLAGS += -Isrc/inventory -Isrc/accounts -Isrc/purchases -Isrc/returns -Isrc/delivery-and-reports
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic
SOURCES := $(wildcard src/*.cpp src/*/*.cpp)
HEADERS := $(wildcard src/*/*.h)

.PHONY: all clean
all: build/furniture-store

build:
	mkdir -p $@

build/furniture-store: $(SOURCES) $(HEADERS) | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SOURCES) $(LDFLAGS) $(LDLIBS) -o $@

clean:
	rm -rf build
