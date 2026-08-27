CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pthread

SRC_DIR = src
BIN_DIR = bin

TARGET = $(BIN_DIR)/drone_simulator

all: $(TARGET)

$(TARGET): $(SRC_DIR)/main.cpp
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -rf $(BIN_DIR)

.PHONY: all clean
