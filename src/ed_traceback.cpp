#include <algorithm>
#include "edit_distance.h"

// Ưu tiên khi nhiều hướng hợp lệ: chéo > xóa > chèn.
std::vector<EditOp> ed_traceback(const Table& d, const std::string& a, const std::string& b) {
    std::vector<EditOp> ops;
    std::size_t i = a.size(), j = b.size();
    while (i > 0 || j > 0) {
        if (i > 0 && j > 0 && d[i][j] == d[i - 1][j - 1] + (a[i - 1] != b[j - 1])) {
            ops.push_back(a[i - 1] == b[j - 1] ? EditOp::Keep : EditOp::Sub);
            --i;
            --j;
        } else if (i > 0 && d[i][j] == d[i - 1][j] + 1) {
            ops.push_back(EditOp::Del);
            --i;
        } else {
            ops.push_back(EditOp::Ins);
            --j;
        }
    }
    std::reverse(ops.begin(), ops.end());
    return ops;
}