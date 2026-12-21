#include <algorithm>
#include "diff.h"
#include "utils.h"

std::vector<DiffLine> diff_hashes(const std::vector<uint32_t> &a, const std::vector<uint32_t> &b) {
    const int n = static_cast<int>(a.size());
    const int m = static_cast<int>(b.size());

    Table dp = make_table(n + 1, m + 1);
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (a[i - 1] == b[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = std::max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    std::vector<DiffLine> res;
    int i = n, j = m;
    while (i > 0 || j > 0) {
        if (i > 0 && j > 0 && a[i - 1] == b[j - 1]) {
            res.push_back({DiffOp::KEEP, i - 1, j - 1});
            --i;
            --j;
        } else if (j > 0 && (i == 0 || dp[i][j - 1] >= dp[i - 1][j])) {
            res.push_back({DiffOp::ADD, -1, j - 1});
            --j;
        } else {
            res.push_back({DiffOp::DEL, i - 1, -1});
            --i;
        }
    }
    std::reverse(res.begin(), res.end());
    return res;
}

void print_diff(const std::vector<DiffLine> &ops,
                const std::vector<std::string> &linesA,
                const std::vector<std::string> &linesB,
                std::ostream &out, bool show_keep) {
    for (const DiffLine &d : ops) {
        if (d.op == DiffOp::KEEP) {
            if (show_keep) out << "  " << linesA[d.idxA] << "\n";
        } else if (d.op == DiffOp::DEL) {
            out << "- " << linesA[d.idxA] << "\n";
        } else {
            out << "+ " << linesB[d.idxB] << "\n";
        }
    }
}