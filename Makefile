CXX ?= c++
CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -Wconversion -pthread -Iinclude
BUILD_DIR := build

.PHONY: all test benchmark clean

all: $(BUILD_DIR)/ledgerkv

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/ledgerkv: src/store.cpp src/main.cpp include/ledgerkv/store.hpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) src/store.cpp src/main.cpp -o $@

$(BUILD_DIR)/ledgerkv_tests: src/store.cpp tests/store_tests.cpp include/ledgerkv/store.hpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) src/store.cpp tests/store_tests.cpp -o $@

$(BUILD_DIR)/ledgerkv_benchmark: src/store.cpp benchmarks/write_benchmark.cpp include/ledgerkv/store.hpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) src/store.cpp benchmarks/write_benchmark.cpp -o $@

test: $(BUILD_DIR)/ledgerkv_tests
	./$(BUILD_DIR)/ledgerkv_tests

benchmark: $(BUILD_DIR)/ledgerkv_benchmark
	./$(BUILD_DIR)/ledgerkv_benchmark

clean:
	rm -rf $(BUILD_DIR)
