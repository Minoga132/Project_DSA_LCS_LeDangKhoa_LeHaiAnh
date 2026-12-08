#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>

using Table = std::vector<std::vector<int>>;

// Tạo bảng (rows x cols), mọi ô = 0
Table make_table(int rows, int cols);

// In bảng DP, kèm 2 chuỗi làm tiêu đề hàng/cột
void print_table(const Table &t, const std::string &a, const std::string &b);

#endif