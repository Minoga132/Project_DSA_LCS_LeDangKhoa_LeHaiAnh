#include <string>
#include "test_util.h"
#include "edit_distance.h"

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

    return TEST_SUMMARY();
}
