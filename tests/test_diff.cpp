#include <cstdlib>
#include <sstream>
#include <string>
#include <vector>
#include "diff.h"
#include "test_util.h"

static std::string ops_to_string(const std::vector<DiffLine> &ops) {
    std::string s;
    for (const DiffLine &d : ops) {
        if (d.op == DiffOp::KEEP) s += 'K';
        else if (d.op == DiffOp::DEL) s += 'D';
        else s += 'A';
    }
    return s;
}

static void test_example() {
    std::vector<uint32_t> a = {1, 2, 3, 4}, b = {1, 3, 4, 5};
    std::string got = ops_to_string(diff_hashes(a, b));
    ASSERT_EQ_STR("KDKKA", got.c_str());
}

static void test_identical() {
    std::vector<uint32_t> a = {7, 8, 9};
    std::string got = ops_to_string(diff_hashes(a, a));
    ASSERT_EQ_STR("KKK", got.c_str());
}

static void test_print() {
    std::vector<std::string> A = {"mot", "hai", "ba", "bon"};
    std::vector<std::string> B = {"mot", "ba", "bon", "nam"};
    std::ostringstream out;
    print_diff(diff_hashes({1, 2, 3, 4}, {1, 3, 4, 5}), A, B, out);
    std::string got = out.str();
    ASSERT_EQ_STR("  mot\n- hai\n  ba\n  bon\n+ nam\n", got.c_str());
}

static void test_empty_a() {
    std::vector<uint32_t> a = {};
    std::vector<uint32_t> b = {7, 8};
    std::string got = ops_to_string(diff_hashes(a, b));
    ASSERT_EQ_STR("AA", got.c_str());
}

static void test_empty_b() {
    std::vector<uint32_t> a = {7, 8};
    std::vector<uint32_t> b = {};
    std::string got = ops_to_string(diff_hashes(a, b));
    ASSERT_EQ_STR("DD", got.c_str());
}

static void test_completely_different() {
    std::vector<uint32_t> a = {1, 2};
    std::vector<uint32_t> b = {3, 4};
    std::string got = ops_to_string(diff_hashes(a, b));
    ASSERT_EQ_STR("DDAA", got.c_str());
}

static void test_both_empty() {
    std::vector<uint32_t> a = {};
    std::vector<uint32_t> b = {};
    std::string got = ops_to_string(diff_hashes(a, b));
    ASSERT_EQ_STR("", got.c_str());
}

static int count_keep_if_valid(const std::vector<DiffLine> &ops, const std::vector<uint32_t> &a, const std::vector<uint32_t> &b) {
    int i = 0, j = 0, keep = 0;
    const int n = static_cast<int>(a.size()), m = static_cast<int>(b.size());
    for (const DiffLine &d : ops) {
        if (d.op == DiffOp::KEEP) {
            if (i >= n || j >= m || d.idxA != i || d.idxB != j || a[i] != b[j]) return -1;
            ++i; ++j; ++keep;
        } else if (d.op == DiffOp::DEL) {
            if (i >= n || d.idxA != i) return -1;
            ++i;
        } else {
            if (j >= m || d.idxB != j) return -1;
            ++j;
        }
    }
    return (i == n && j == m) ? keep : -1;
}

static void check_lowmem(const std::vector<uint32_t> &a, const std::vector<uint32_t> &b) {
    int full = count_keep_if_valid(diff_hashes(a, b), a, b);
    int low = count_keep_if_valid(diff_hashes_lowmem(a, b), a, b);
    ASSERT_EQ_INT(full, low);
}

static void test_lowmem() {
    check_lowmem({}, {});
    check_lowmem({}, {1, 2});
    check_lowmem({1, 2}, {});
    check_lowmem({1}, {2, 1, 3});
    check_lowmem({1, 2, 3, 4}, {1, 3, 4, 5});
    check_lowmem({1, 1, 1, 1}, {1, 1});
    check_lowmem({1, 2, 3, 4}, {4, 3, 2, 1});

    std::srand(4);
    for (int t = 0; t < 1000; ++t) {
        std::vector<uint32_t> a(std::rand() % 40), b(std::rand() % 40);
        for (uint32_t &x : a) x = std::rand() % 4;
        for (uint32_t &x : b) x = std::rand() % 4;
        check_lowmem(a, b);
    }
}

int main() {
    test_example();
    test_identical();
    test_print();

    test_empty_a();
    test_empty_b();
    test_completely_different();
    test_both_empty();
    test_lowmem();

    return TEST_SUMMARY();
}