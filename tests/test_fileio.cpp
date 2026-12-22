#include <cstdio>
#include <fstream>
#include <string>
#include "fileio.h"
#include "test_util.h"

static const char *TMP = "test_fileio.tmp";

// Ghi nội dung ra file tạm (binary để giữ nguyên \r\n) rồi đọc lại bằng read_lines
static FileLines read_content(const std::string &content) {
    {
        std::ofstream f(TMP, std::ios::binary);
        f << content;
    }
    FileLines out;
    ASSERT_EQ_INT(1, read_lines(TMP, out));
    ASSERT_EQ_INT((int)out.lines.size(), (int)out.hashes.size());
    std::remove(TMP);
    return out;
}

// Nối các dòng lại bằng dấu | để dễ so sánh
static std::string join(const FileLines &f) {
    std::string s;
    for (const std::string &line : f.lines) s += line + "|";
    return s;
}

// So sánh các dòng đọc được với kết quả mong đợi
static void check_lines(const char *expected, const FileLines &f) {
    std::string got = join(f);
    ASSERT_EQ_STR(expected, got.c_str());
}

// Kiểm tra hàm băm với các giá trị djb2 đã biết
static void test_hash() {
    ASSERT_EQ_INT(1, hash_djb2("") == 5381u);
    ASSERT_EQ_INT(1, hash_djb2("a") == 177670u);
    ASSERT_EQ_INT(1, hash_djb2("ab") != hash_djb2("ba"));
}

// File rỗng: mở được nhưng có 0 dòng
static void test_empty() {
    ASSERT_EQ_INT(0, (int)read_content("").lines.size());
}

// File 1 dòng, có và không có \n ở cuối
static void test_one_line() {
    check_lines("hello|", read_content("hello\n"));
    check_lines("hello|", read_content("hello"));
}

// File CRLF phải cho kết quả giống hệt file LF
static void test_crlf() {
    FileLines lf = read_content("apple\nbanana\ncherry\n");
    FileLines crlf = read_content("apple\r\nbanana\r\ncherry\r\n");
    check_lines("apple|banana|cherry|", crlf);
    ASSERT_EQ_INT(1, lf.hashes == crlf.hashes);
}

// Dòng trống ở giữa và cuối file vẫn được tính
static void test_blank_lines() {
    check_lines("a||b||", read_content("a\n\nb\n\n"));
    check_lines("a||b|", read_content("a\r\n\r\nb"));
}

// File không tồn tại: trả về false và xoá dữ liệu cũ trong out
static void test_missing_file() {
    FileLines out = read_content("du lieu cu\n");
    ASSERT_EQ_INT(0, read_lines("khong_ton_tai.txt", out));
    ASSERT_EQ_INT(0, (int)out.lines.size());
    ASSERT_EQ_INT(0, (int)out.hashes.size());
}

// Đọc các file mẫu trong tests/data
static void test_sample_files() {
    FileLines out;
    ASSERT_EQ_INT(1, read_lines("tests/data/a1.txt", out));
    check_lines("apple|banana|cherry|date|elderberry|", out);
    ASSERT_EQ_INT(1, read_lines("tests/data/empty.txt", out));
    ASSERT_EQ_INT(0, (int)out.lines.size());
    ASSERT_EQ_INT(1, read_lines("tests/data/nonl_a.txt", out));
    check_lines("alpha|beta|gamma|", out);
}

// Chạy toàn bộ test
int main() {
    test_hash();
    test_empty();
    test_one_line();
    test_crlf();
    test_blank_lines();
    test_missing_file();
    test_sample_files();
    return TEST_SUMMARY();
}