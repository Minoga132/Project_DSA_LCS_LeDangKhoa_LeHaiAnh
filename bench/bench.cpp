#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <new>
#include <random>
#include <string>
#include <vector>
#include "diff.h"
#include "edit_distance.h"
#include "fileio.h"
#include "lcs.h"

static const std::size_t HEADER = 16;
static std::size_t mem_now = 0, mem_peak = 0;

// Thay new để đếm số byte đang cấp phát và mức cao nhất
void *operator new(std::size_t size) {
    char *p = static_cast<char *>(std::malloc(size + HEADER));
    if (!p) throw std::bad_alloc();
    *reinterpret_cast<std::size_t *>(p) = size;
    mem_now += size;
    mem_peak = std::max(mem_peak, mem_now);
    return p + HEADER;
}

// Thay delete tương ứng, trừ đi số byte vừa trả lại
void operator delete(void *ptr) noexcept {
    if (!ptr) return;
    char *p = static_cast<char *>(ptr) - HEADER;
    mem_now -= *reinterpret_cast<std::size_t *>(p);
    std::free(p);
}

// Bản delete có kích thước, gọi lại bản trên
void operator delete(void *ptr, std::size_t) noexcept {
    operator delete(ptr);
}

// Tạo chuỗi ngẫu nhiên độ dài n từ 4 ký tự ACGT
static std::string random_string(int n, unsigned seed) {
    std::mt19937 rng(seed);
    std::string s(n, ' ');
    for (char &c : s) c = "ACGT"[rng() % 4];
    return s;
}

// Chạy 3 lần, in một dòng CSV gồm thời gian trung vị và bộ nhớ đỉnh, trả về kết quả
static int measure(int n, const std::string &name, const std::function<int()> &run) {
    std::vector<double> times;
    int result = -1;
    std::size_t base = mem_now;
    mem_peak = mem_now;
    try {
        for (int r = 0; r < 3; ++r) {
            auto t0 = std::chrono::steady_clock::now();
            result = run();
            auto t1 = std::chrono::steady_clock::now();
            times.push_back(std::chrono::duration<double, std::milli>(t1 - t0).count());
        }
    } catch (const std::bad_alloc &) {
        std::cout << n << "," << name << ",NA,NA,NA" << std::endl;
        return -1;
    }
    std::size_t peak = mem_peak - base;
    std::sort(times.begin(), times.end());
    std::cout << n << "," << name << "," << times[1] << ","
              << peak / (1024.0 * 1024.0) << "," << result << std::endl;
    return result;
}

// Đếm số dòng giữ nguyên trong kết quả diff
static int count_keep(const std::vector<DiffLine> &ops) {
    int keep = 0;
    for (const DiffLine &d : ops) keep += d.op == DiffOp::KEEP;
    return keep;
}

// Đọc cặp file n dòng, đo 5 hàm với kích thước n
int main(int argc, char *argv[]) {
    if (argc != 3) {
        std::cerr << "Cach dung: " << argv[0] << " fileA fileB\n";
        return 2;
    }
    FileLines fa, fb;
    if (!read_lines(argv[1], fa) || !read_lines(argv[2], fb)) {
        std::cerr << "Loi: khong mo duoc file\n";
        return 2;
    }
    int n = static_cast<int>(fa.lines.size());
    std::string a = random_string(n, 1), b = random_string(n, 2);
    std::cerr << "Dang do n = " << n << "...\n";

    int lcs1 = measure(n, "lcs_full", [&] { return lcs_length(a, b); });
    int lcs2 = measure(n, "lcs_lowmem", [&] { return lcs_length_lowmem(a, b); });
    int ed1 = measure(n, "ed_full", [&] { return ed_distance(a, b); });
    int ed2 = measure(n, "ed_lowmem", [&] { return ed_distance_lowmem(a, b); });
    measure(n, "diff_lines", [&] { return count_keep(diff_hashes(fa.hashes, fb.hashes)); });

    if ((lcs1 != -1 && lcs1 != lcs2) || (ed1 != -1 && ed1 != ed2)) {
        std::cerr << "Loi: ban full va lowmem ra ket qua khac nhau\n";
        return 1;
    }
    return 0;
}