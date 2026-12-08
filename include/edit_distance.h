#ifndef EDIT_DISTANCE_H
#define EDIT_DISTANCE_H

#include <string>
#include <vector>

// Bảng DP: d[i][j] = khoảng cách giữa i ký tự đầu của a và j ký tự đầu của b
using Table = std::vector<std::vector<int>>;

Table ed_build_table(const std::string& a, const std::string& b);
int ed_distance(const std::string& a, const std::string& b);

#endif