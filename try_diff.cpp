#include "diff.h"

int main() {
    std::vector<std::string> A = {"mot", "hai", "ba", "bon"};
    std::vector<std::string> B = {"mot", "ba", "bon", "nam"};
    std::vector<uint32_t> ha = {1, 2, 3, 4}, hb = {1, 3, 4, 5};
    print_diff(diff_hashes(ha, hb), A, B);
}
