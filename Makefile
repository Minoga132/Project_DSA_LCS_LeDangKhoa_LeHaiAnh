CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -O2 -Iinclude
LIB = $(filter-out src/main_demo.cpp src/demo_%.cpp, $(wildcard src/*.cpp))
DEMOS = main_demo demo_traceback demo_lcs
TESTS = test_lcs test_ed

all: $(DEMOS)

$(DEMOS): %: src/%.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(TESTS): %: tests/%.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

test: $(TESTS)
	./test_lcs && ./test_ed

clean:
	rm -f $(DEMOS) $(TESTS) *.exe

.PHONY: all test clean