# Simple Makefile for the Energy Consumption & Usage Analyzer

CC       = gcc
CXX      = g++
CFLAGS   = -std=c99 -Wall -Wextra -Wpedantic -Iinclude
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude
BUILD    = build

# Modules used by both the app and the tests
MODULES  = record validation report file_handler
MOD_OBJ  = $(addprefix $(BUILD)/, $(addsuffix .o, $(MODULES)))
APP_OBJ  = $(BUILD)/main.o $(BUILD)/ui.o $(MOD_OBJ)
TEST_SRC = $(wildcard tests/*.cpp)

all: $(BUILD)/energy_analyzer

$(BUILD)/energy_analyzer: $(APP_OBJ)
	$(CC) $(CFLAGS) -o $@ $^

# Compile each .c file separately; rebuild when any header changes
$(BUILD)/%.o: src/%.c $(wildcard include/*.h) | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD):
	mkdir -p $(BUILD)

run: all
	./$(BUILD)/energy_analyzer

$(BUILD)/run_tests: $(TEST_SRC) $(MOD_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ -lgtest -lgtest_main -pthread

test: $(BUILD)/run_tests
	./$(BUILD)/run_tests

clean:
	rm -rf $(BUILD)

.PHONY: all run test clean
