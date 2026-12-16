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

// Kiểm tra t có phải chuỗi con (không cần liên tiếp) của s không
bool is_subsequence(const std::string &t, const std::string &s) {
    size_t k = 0;
    for (char c : s) if (k < t.size() && t[k] == c) ++k;
    return k == t.size();
}

// Kiểm tra traceback: đúng độ dài, là chuỗi con của cả hai, khớp bản lowmem
void check_trace(const std::string &a, const std::string &b, bool verbose) {
    Table dp = lcs_build_table(a, b);
    std::string s = lcs_traceback(dp, a, b);
    int len = dp[a.size()][b.size()];
    bool ok = (int)s.size() == len && is_subsequence(s, a) && is_subsequence(s, b)
              && lcs_length_lowmem(a, b) == len;
    if (ok) ++passed; else ++failed;
    if (verbose || !ok) {
        std::cout << (ok ? "[PASS] " : "[FAIL] ") << a << " / " << b
                  << " -> LCS = \"" << s << "\" (do dai " << len << ")\n";
        lcs_print_aligned(dp, a, b);
    }
}

// So sánh bản full và lowmem trên 1000 cặp chuỗi ngẫu nhiên
void random_test() {
    std::mt19937 rng(2026);
    int before = failed;
    for (int t = 0; t < 1000; ++t) {
        std::string a = random_string(rng() % 30, "ABC", rng());
        std::string b = random_string(rng() % 30, "ABC", rng());
        check_trace(a, b, false);
    }
    std::cout << "[RANDOM] 1000 cap: " << (failed == before ? "tat ca khop" : "CO LOI") << "\n";
}

// Đo thời gian bản lowmem trên 2 chuỗi ngẫu nhiên độ dài n
void bench_lowmem(int n) {
    std::string a = random_string(n, "ACGT", 1);
    std::string b = random_string(n, "ACGT", 2);
    auto t0 = std::chrono::steady_clock::now();
    int len = lcs_length_lowmem(a, b);
    auto t1 = std::chrono::steady_clock::now();
    std::cout << "[BENCH lowmem] n = m = " << n << " -> LCS = " << len << ", "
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

    std::cout << "\n== Tuan 2: traceback ==\n";
    check_trace("ABCBDAB", "BDCABA", true);
    check_trace("AGGTAB", "GXTXAYB", true);
    check_trace("", "ABC", true);
    check_trace("AAAA", "AA", true);
    check_trace("ABC", "XYZ", true);
    random_test();
    bench_lowmem(1000);
    bench_lowmem(5000);

    std::cout << "\nBang DP cho ABCBDAB / BDCABA:\n";
    print_table(lcs_build_table("ABCBDAB", "BDCABA"), "ABCBDAB", "BDCABA");

    std::cout << "\nKet qua: " << passed << " pass, " << failed << " fail\n";
    return failed == 0 ? 0 : 1;
}