#include <cstdio>
#include <fstream>
#include <string>
#include <vector>
#include "diff.h"
#include "edit_distance.h"
#include "fileio.h"
#include "lcs.h"
#include "test_util.h"

// Kiểm tra LCS (bản đầy đủ, lowmem, traceback) có đúng độ dài mong đợi
static void check_lcs(const std::string &a, const std::string &b, int want) {
    Table dp = lcs_build_table(a, b);
    ASSERT_EQ_INT(want, dp[a.size()][b.size()]);
    ASSERT_EQ_INT(want, lcs_length_lowmem(a, b));
    ASSERT_EQ_INT(want, (int)lcs_traceback(dp, a, b).size());
}

// Kiểm tra Edit Distance (bản đầy đủ, lowmem, traceback) có đúng khoảng cách mong đợi
static void check_ed(const std::string &a, const std::string &b, int want) {
    Table d = ed_build_table(a, b);
    int cost = 0;
    for (EditOp op : ed_traceback(d, a, b)) {
        if (op != EditOp::Keep) ++cost;
    }
    ASSERT_EQ_INT(want, d[a.size()][b.size()]);
    ASSERT_EQ_INT(want, ed_distance_lowmem(a, b));
    ASSERT_EQ_INT(want, cost);
}

// Kiểm tra số dòng giữ / xóa / thêm của diff
static void check_diff(const FileLines &a, const FileLines &b, int keep, int del, int add) {
    int k = 0, x = 0, t = 0;
    for (const DiffLine &d : diff_hashes(a.hashes, b.hashes)) {
        if (d.op == DiffOp::KEEP) ++k;
        else if (d.op == DiffOp::DEL) ++x;
        else ++t;
    }
    ASSERT_EQ_INT(keep, k);
    ASSERT_EQ_INT(del, x);
    ASSERT_EQ_INT(add, t);
}

// Ghi file tạm gồm n dòng giống nhau rồi đọc lại bằng read_lines
static FileLines same_lines(int n, const std::string &line) {
    const char *path = "test_worst.tmp";
    {
        std::ofstream f(path, std::ios::binary);
        for (int i = 0; i < n; ++i) f << line << "\n";
    }
    FileLines out;
    ASSERT_EQ_INT(1, read_lines(path, out));
    ASSERT_EQ_INT(n, (int)out.lines.size());
    std::remove(path);
    return out;
}

// Hai chuỗi dài không có ký tự chung: LCS = 0, phải thay toàn bộ
static void test_no_common() {
    std::string a(2000, 'a'), b(2000, 'b'), c(500, 'c');
    check_lcs(a, b, 0);
    check_ed(a, b, 2000);
    check_lcs(a, c, 0);
    check_ed(a, c, 2000);
}

// Chuỗi chỉ gồm một ký tự lặp lại: LCS = độ dài ngắn hơn, ED = phần chênh lệch
static void test_all_same() {
    std::string a(2000, 'a'), b(1500, 'a');
    check_lcs(a, a, 2000);
    check_ed(a, a, 0);
    check_lcs(a, b, 1500);
    check_ed(a, b, 500);
}

// Chuỗi rất dài so với chuỗi 1 ký tự hoặc chuỗi rỗng
static void test_very_uneven() {
    std::string a = std::string(5000, 'a') + "b";
    check_lcs(a, "b", 1);
    check_ed(a, "b", 5000);
    check_lcs("", a, 0);
    check_ed("", a, 5001);
}

// Hai chuỗi xen kẽ lệch nhau 1 ký tự: bỏ 1 ký tự đầu, thêm 1 ký tự cuối
static void test_shifted() {
    std::string a, b;
    for (int i = 0; i < 1000; ++i) {
        a += "ab";
        b += "ba";
    }
    check_lcs(a, b, 1999);
    check_ed(a, b, 2);
}

// File hàng nghìn dòng giống nhau hoặc khác nhau hoàn toàn
static void test_big_files() {
    FileLines a = same_lines(3000, "xin chao");
    FileLines b = same_lines(2000, "xin chao");
    FileLines c = same_lines(2000, "tam biet");
    FileLines blank = same_lines(2000, "");
    FileLines empty = same_lines(0, "");
    check_diff(a, a, 3000, 0, 0);
    check_diff(a, b, 2000, 1000, 0);
    check_diff(b, a, 2000, 0, 1000);
    check_diff(a, c, 0, 3000, 2000);
    check_diff(a, blank, 0, 3000, 2000);
    check_diff(a, empty, 0, 3000, 0);
}

// Chạy tất cả test trường hợp xấu
int main() {
    test_no_common();
    test_all_same();
    test_very_uneven();
    test_shifted();
    test_big_files();
    return TEST_SUMMARY();
}
