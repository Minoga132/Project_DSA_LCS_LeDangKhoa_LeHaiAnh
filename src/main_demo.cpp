#include <iostream>
#include <string>
#include "utils.h"
#include "edit_distance.h"
int main() {
    std::string a, b;
    std::cout << "Nhap chuoi a: ";
    std::getline(std::cin, a);
    std::cout << "Nhap chuoi b: ";
    std::getline(std::cin, b);

    Table d = ed_build_table(a, b);

    std::cout << "\n";
    print_table(d, a, b);

    std::cout << "\nEdit distance = " << d[a.size()][b.size()] << "\n";
    return 0;
}