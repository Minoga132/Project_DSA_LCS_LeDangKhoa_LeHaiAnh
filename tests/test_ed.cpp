#include <cstdlib>
#include <string>
#include "test_util.h"
#include "edit_distance.h"
 
static void check_script(const std::string& a, const std::string& b) {
    Table d = ed_build_table(a, b);
    int dist = d[a.size()][b.size()];
    std::size_t i = 0, j = 0;
    int cost = 0;
    bool ok = true;
    for (EditOp op : ed_traceback(d, a, b)) {
        if (op == EditOp::Keep) {
            if (i >= a.size() || j >= b.size() || a[i] != b[j]) { ok = false; break; }
            ++i; ++j;
        } else {
            ++cost;
            if (op == EditOp::Sub) { ++i; ++j; }
            else if (op == EditOp::Ins) ++j;
            else ++i;
        }
    }
    ASSERT_EQ_INT(1, ok);
    ASSERT_EQ_INT(1, i == a.size() && j == b.size());
    ASSERT_EQ_INT(dist, cost);
}
 
static void expect(const std::string& a, const std::string& b, int want) {
    ASSERT_EQ_INT(want, ed_distance(a, b));
    ASSERT_EQ_INT(want, ed_distance_lowmem(a, b));
    check_script(a, b);
}
static void test_week2() {
    expect("kitten", "sitting", 3);
    expect("intention", "execution", 5);
    expect("", "", 0);
    expect("", "abc", 3);
    expect("abc", "", 3);
    expect("a", "a", 0);
    expect("a", "b", 1);
    expect("abc", "abc", 0);
    expect("abc", "xyz", 3);
    expect("ab", std::string(1000, 'x'), 1000);
 
    // 1000 cặp ngẫu nhiên
    std::srand(1);
    for (int t = 0; t < 1000; t++) {
        std::string a, b;
        int n = std::rand() % 30, m = std::rand() % 30;
        for (int i = 0; i < n; i++) a += static_cast<char>('a' + std::rand() % 3);
        for (int i = 0; i < m; i++) b += static_cast<char>('a' + std::rand() % 3);
        ASSERT_EQ_INT(ed_distance(a, b), ed_distance_lowmem(a, b));
        check_script(a, b);
    }
}
 
int main() {
    // 1. ví dụ tính tay
    ASSERT_EQ_INT(3, ed_distance("kitten", "sitting"));
    // 2. ví dụ dài hơn
    ASSERT_EQ_INT(5, ed_distance("intention", "execution"));
    // 3. rỗng
    ASSERT_EQ_INT(3, ed_distance("", "abc"));
    ASSERT_EQ_INT(0, ed_distance("", ""));
    // 4. giống hệt
    ASSERT_EQ_INT(0, ed_distance("hello", "hello"));
    // 5. một ký tự
    ASSERT_EQ_INT(1, ed_distance("a", "b"));
    // 6. đối xứng
    ASSERT_EQ_INT(ed_distance("flaw", "lawn"), ed_distance("lawn", "flaw"));
    // 7. kiểm tra ô trong bảng (hàng/cột 0 và ô cuối)
    Table d = ed_build_table("kitten", "sitting");
    ASSERT_EQ_INT(6, d[6][0]);
    ASSERT_EQ_INT(7, d[0][7]);
    ASSERT_EQ_INT(3, d[6][7]);
 
    test_week2();
 
    return TEST_SUMMARY();
}