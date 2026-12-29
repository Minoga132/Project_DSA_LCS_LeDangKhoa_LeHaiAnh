CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -O2 -Iinclude
LIB = $(filter-out src/main_%.cpp src/demo_%.cpp, $(wildcard src/*.cpp))
APP = mydiff
DEMOS = main_demo demo_traceback demo_lcs
TESTS = test_lcs test_ed test_fileio test_diff test_worst
BENCH = gen_input run_bench
SIZES = 1000 2000 5000 10000 20000

all: $(APP) $(DEMOS)

$(APP): src/main_diff.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(DEMOS): %: src/%.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(TESTS): %: tests/%.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

gen_input: bench/gen_input.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

run_bench: bench/bench.cpp $(LIB)
	$(CXX) $(CXXFLAGS) $^ -o $@

test: $(TESTS)
	./test_lcs && ./test_ed && ./test_fileio && ./test_diff && ./test_worst

bench: $(BENCH)
	echo "n,thuat_toan,thoi_gian_ms,bo_nho_MB,ket_qua" > bench/result.csv
	for n in $(SIZES); do \
		./gen_input $$n 10 bench_a.tmp bench_b.tmp && \
		./run_bench bench_a.tmp bench_b.tmp >> bench/result.csv || exit 1; \
	done
	rm -f bench_a.tmp bench_b.tmp
	cat bench/result.csv

clean:
	rm -f $(APP) $(DEMOS) $(TESTS) $(BENCH) *.exe

.PHONY: all test bench clean