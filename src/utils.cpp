#include "utils.h"
#include <iomanip>
#include <iostream>

Table make_table(int rows, int cols) {
    return Table(rows, std::vector<int>(cols, 0));
}

void print_table(const Table &t, const std::string &a, const std::string &b) {
    std::cout << std::setw(6) << " ";
    for (char c : b) std::cout << std::setw(3) << c;
    std::cout << '\n';

    for (size_t i = 0; i < t.size(); ++i) {
        std::cout << std::setw(3) << (i == 0 ? ' ' : a[i - 1]);
        for (int v : t[i]) std::cout << std::setw(3) << v;
        std::cout << '\n';
    }
}