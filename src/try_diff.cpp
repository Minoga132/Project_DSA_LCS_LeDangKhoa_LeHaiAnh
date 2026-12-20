#include <iostream>
#include "diff.h"

int main() {
    std::vector<uint32_t> a = {1, 2, 3, 4};
    std::vector<uint32_t> b = {1, 3, 4, 5};
    for (const DiffLine &d : diff_hashes(a, b)) {
        if (d.op == DiffOp::KEEP) std::cout << "  " << a[d.idxA] << "\n";
        else if (d.op == DiffOp::DEL) std::cout << "- " << a[d.idxA] << "\n";
        else std::cout << "+ " << b[d.idxB] << "\n";
    }
}
