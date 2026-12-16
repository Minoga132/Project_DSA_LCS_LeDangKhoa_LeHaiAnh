#include <iostream>
#include "lcs.h"

// In bảng DP, LCS và hai chuỗi căn hàng cho một cặp chuỗi
static void demo(const std::string &a, const std::string &b) {
    Table dp = lcs_build_table(a, b);
    std::cout << a << " / " << b << "\n";
    print_table(dp, a, b);
    std::cout << "LCS = \"" << lcs_traceback(dp, a, b) << "\", do dai "
              << lcs_length(a, b) << " (lowmem: " << lcs_length_lowmem(a, b) << ")\n";
    lcs_print_aligned(dp, a, b);
    std::cout << "\n";
}

// Chạy demo traceback LCS cho các cặp ví dụ
int main() {
    demo("ABCBDAB", "BDCABA");
    demo("AGGTAB", "GXTXAYB");
    return 0;
}