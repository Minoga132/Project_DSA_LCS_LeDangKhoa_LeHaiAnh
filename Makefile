CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -O2 -Iinclude
LIB = $(filter-out src/main_%.cpp src/demo_%.cpp, $(wildcard src/*.cpp))
APP = mydiff
DEMOS = main_demo demo_traceback demo_lcs
TESTS = test_lcs test_ed test_fileio test_diff

all: $(APP) $(DEMOS)

$(APP): src/main_diff.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(DEMOS): %: src/%.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(TESTS): %: tests/%.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

test: $(TESTS)
	./test_lcs && ./test_ed && ./test_fileio && ./test_diff

clean:
	rm -f $(APP) $(DEMOS) $(TESTS) *.exe

.PHONY: all test clean