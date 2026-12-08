#include <chrono>
#include <iostream>
#include <random>
#include "lcs.h"

static int passed = 0, failed = 0;

// Kiểm tra lcs_length(a, b) có bằng kết quả mong đợi không
void check(const std::string &name, const std::string &a, const std::string &b, int expected) {
    auto t0 = std::chrono::steady_clock::now();
    int got = lcs_length(a, b);
    auto t1 = std::chrono::steady_clock::now();
    double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();

    if (got == expected) { ++passed; std::cout << "[PASS] "; }
    else                 { ++failed; std::cout << "[FAIL] "; }
    std::cout << name << " -> " << got << " (mong doi " << expected << "), "
              << ms << " ms\n";
}

// Tạo chuỗi ngẫu nhiên độ dài n từ bảng chữ cái cho trước
std::string random_string(int n, const std::string &alphabet, unsigned seed) {
    std::mt19937 rng(seed);
    std::string s(n, ' ');
    for (char &c : s) c = alphabet[rng() % alphabet.size()];
    return s;
}

// Đo thời gian LCS trên 2 chuỗi ngẫu nhiên độ dài n
void bench(int n) {
    std::string a = random_string(n, "ACGT", 1);
    std::string b = random_string(n, "ACGT", 2);
    auto t0 = std::chrono::steady_clock::now();
    int len = lcs_length(a, b);
    auto t1 = std::chrono::steady_clock::now();
    std::cout << "[BENCH] n = m = " << n << " -> LCS = " << len << ", "
              << std::chrono::duration<double, std::milli>(t1 - t0).count() << " ms\n";
}

// Chạy toàn bộ test LCS
int main() {
    std::cout << "== Test thuong ==\n";
    check("vi du sach", "ABCBDAB", "BDCABA", 4);
    check("AGGTAB / GXTXAYB", "AGGTAB", "GXTXAYB", 4);
    check("lech do dai", "ABCDEFG", "ACEG", 4);

    std::cout << "\n== Test bien ==\n";
    check("ca hai rong", "", "", 0);
    check("mot chuoi rong", "", "ABC", 0);
    check("mot ky tu giong", "A", "A", 1);
    check("mot ky tu khac", "A", "B", 0);
    check("giong het", "ABCDE", "ABCDE", 5);
    check("khong ky tu chung", "ABC", "XYZ", 0);
    check("chuoi dao nguoc", "ABCDE", "EDCBA", 1);

    std::cout << "\n== Test lon ==\n";
    std::string big(3000, 'A');
    check("3000 ky tu giong het", big, big, 3000);
    check("3000 A vs 3000 B", big, std::string(3000, 'B'), 0);
    bench(1000);
    bench(3000);
    bench(5000);

    std::cout << "\nBang DP cho ABCBDAB / BDCABA:\n";
    print_table(lcs_build_table("ABCBDAB", "BDCABA"), "ABCBDAB", "BDCABA");

    std::cout << "\nKet qua: " << passed << " pass, " << failed << " fail\n";
    return failed == 0 ? 0 : 1;
}