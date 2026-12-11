#include <iostream>
#include "edit_distance.h"

static void demo(const std::string& a, const std::string& b) {
    Table d = ed_build_table(a, b);
    std::size_t i = 0, j = 0;
    std::cout << a << " -> " << b << "\n";
    for (EditOp op : ed_traceback(d, a, b)) {
        switch (op) {
        case EditOp::Keep: std::cout << "  KEEP " << a[i] << "\n"; ++i; ++j; break;
        case EditOp::Sub:  std::cout << "  SUB  " << a[i] << " -> " << b[j] << "\n"; ++i; ++j; break;
        case EditOp::Ins:  std::cout << "  INS  " << b[j] << "\n"; ++j; break;
        case EditOp::Del:  std::cout << "  DEL  " << a[i] << "\n"; ++i; break;
        }
    }
    std::cout << "  => khoang cach = " << d[a.size()][b.size()] << "\n";
}

int main() {
    demo("kitten", "sitting");
    demo("intention", "execution");

    std::string a = "kitten";
    std::string b = "sitting";
    std::cout << "\n    Compare Edit Distance    \n";
    std::cout << "Full Table: " << ed_distance(a, b) << "\n";
    std::cout << "Low Memory: " << ed_distance_lowmem(a, b) << "\n";


    std::cout << "\n    Edge Cases Testing    \n";
    std::string testA[] = {
        "abc",
        "",
        "abc",
        "abc",
        "a"
    };
    std::string testB[] = {
        "abc",
        "abc",
        "",
        "xyz",
        "b"
    };
    for (int i = 0; i < 5; i++) {
        int full = ed_distance(testA[i], testB[i]);
        int lowmem = ed_distance_lowmem(testA[i], testB[i]);
        std::cout << "Test " << i + 1
                  << ": Full = " << full
                  << ", Low Memory = " << lowmem;
        if (full == lowmem) {
            std::cout << " [PASS]\n";
        } else {
            std::cout << " [FAIL]\n";
        }
    }
}