CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -O2 -Iinclude
SRC = $(wildcard src/*.cpp)
BIN = textdiff

all: $(BIN)

$(BIN): $(SRC)
	$(CXX) $(CXXFLAGS) -o $@ $^

clean:
	rm -f $(BIN) $(BIN).exe
	
test: tests/test_lcs.cpp src/lcs.cpp src/utils.cpp
	$(CXX) $(CXXFLAGS) $^ -o test_lcs && ./test_lcs