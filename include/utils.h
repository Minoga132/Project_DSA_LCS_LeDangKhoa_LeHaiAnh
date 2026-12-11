#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>

using Table = std::vector<std::vector<int>>;


Table make_table(int rows, int cols);


void print_table(const Table &t, const std::string &a, const std::string &b);

#endif